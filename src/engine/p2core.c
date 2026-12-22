/* p2core.c - the p2 renderer's state, VU program table, display and display lists.
 *
 * The renderer keeps one image of the GS drawing registers per render program and marks each
 * register it changes in p2GsDirtyRegisters; the next draw sends the marked ones. Program 0 draws
 * in GS context 1, every other program in context 2, and with multipass rendering context 2
 * follows what program 0 sets. A program's capability bits in p2ProgramFlags switch its features
 * (fog, lighting, vertex blending, fixed-point vertex data) on and off.
 *
 * The VU1 microcode is a table of named programs, loaded into VU memory on demand. Opening the
 * display sets up the GS, the VU program table and the pools; closing it takes them down again.
 * A display list records the VIF1 data of a run of draws into chained heap blocks, which a later
 * frame calls with a DMA call tag instead of building the data again. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dw4/support/eekernel.h"
#include "dw4/sony/libkernl.h"
#include "dw4/p2/p2dma.h"
#include "dw4/p2/p2core.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2draw.h"
#include "dw4/p2/p2gs.h"
#include "dw4/p2/p2lighting.h"
#include "dw4/p2/p2pool.h"
#include "dw4/p2/p2stateCache.h"
#include "dw4/p2/p2swap.h"
#include "dw4/p2/p2timer.h"
#include "dw4/p2/p2vif.h"
#include "dw4/p2/p2vu0.h"
#include "dw4/p2/p2vu1Symbols.h"
#include "dw4/p2/p2multipass.h"
#include "dw4/p2/p2watchdog.h"
#include "dw4/p2/p2viewport.h"
#include "dw4/core/igMemory.h"
#include "dw4/p2/p2texture.h"
#include "dw4/p2/p2viewport.h"
#include "dw4/sony/libgraph.h"

#pragma push
#pragma readonly_strings on

#define P2_CAPABILITY_COUNT 28
#define P2_COMPONENT_COUNT 5
#define P2_DISPLAY_LIST_BLOCK_SIZE 0x8000
#define P2_DISPLAY_LIST_RESERVE 0x1400
#define P2_VU_PROGRAM_LIST_LENGTH 11669

/* p2VuProgram.flags */
enum {
    P2_VU_PROGRAM_VU1 = 0x1,
    P2_VU_PROGRAM_ALIAS = 0x2,
    P2_VU_PROGRAM_RESIDENT = 0x4
};

/* p2VuProgram.state */
enum {
    P2_VU_PROGRAM_LOADED = 0x1
};

enum {
    P2_ZTST_ALWAYS = 1,
    P2_GS_REG_TEX0_2 = 0x07,
    P2_HEAP_VU = 6,
    P2_HEAP_DISPLAY_LIST = 0xB,
    P2_PSM_CT32 = 0,
    P2_PSM_CT24 = 1,
    P2_PSM_CT16 = 2,
    P2_PSM_CT16S = 10,
    P2_DISPLAY_LIST_PATCH_KEY = 0x1234
};

/* The INTC causes the display installs handlers on. */
enum {
    P2_INTC_GS = 0,
    P2_INTC_VBLANK_START = 2,
    P2_INTC_VIF1 = 5
};

/* A VIF code word. */
typedef union p2VifCode {
    struct {
        unsigned short immediate;
        unsigned char num;
        unsigned char command : 7;
        unsigned char interrupt : 1;
    } field;
    unsigned int word;
} p2VifCode;

/* A DMA tag that sends the quadwords after it, and the VIF codes it carries. */
typedef struct p2DmaTagWords {
    unsigned int word[4];
} p2DmaTagWords;

/* A DMA tag whose address field follows the next quadword. */
typedef union p2DmaChainTag {
    unsigned int word[4];
    struct {
        unsigned short qwc;
        unsigned short id;
        unsigned int addr : 31;
        unsigned int spr : 1;
    } field;
} p2DmaChainTag;

/* The fog constants' packet: tag, flush, then an UNPACK of three words to VU1. */
typedef struct p2FogUploadTemplate {
    p2DmaTagWords tag;
    unsigned int unpack;
    unsigned int f20;
    unsigned int flush;
} p2FogUploadTemplate;

/* The packets of the colour scaler and the component scales: tag, flush, UNPACK of a quadword. */
typedef struct p2VectorUploadTemplate {
    p2DmaTagWords tag;
    unsigned int flush;
    unsigned int f20;
    p2VifCode unpack;
} p2VectorUploadTemplate;

/* How one vertex component is stored: fixed point with this many integer and fraction bits,
 * or float when both are zero. */
typedef struct p2ComponentLayout {
    unsigned short isSigned : 1;
    unsigned short fractionBits : 15;
    unsigned short integerBits : 15;
    unsigned short : 1;
} p2ComponentLayout;

enum p2Component {
    P2_COMPONENT_POSITION,
    P2_COMPONENT_NORMAL,
    P2_COMPONENT_TEXCOORD,
    P2_COMPONENT_BLEND_WEIGHT,
    P2_COMPONENT_SPRITE_SIZE
};

/* An image the renderer created for the visual context: a texture node of the image pool. */
typedef struct p2Texture {
    char pad0[44];
    struct p2Image *owner;
} p2Texture;

typedef struct p2Image {
    int f0;
    struct p2Image *next;
    void *pixels;
    p2Texture *texture;
    signed char format : 2;
    signed char order : 4;
    short layout : 4;
} p2Image;

/* A palette the texture code binds with its texture. */
typedef struct p2ClutImage {
    char pad0[56];
    int address;
} p2ClutImage;

typedef struct p2Clut {
    char pad0[12];
    p2ClutImage *image;
    int : 2;
    int storageMode : 4;
    int format : 4;
} p2Clut;

/* Each program's texturing: its texture function, two bits a program, and whether it maps
 * textures, a bit a program. */
typedef struct p2ProgramTextureState {
    unsigned int functions;
    unsigned short enabled;
} p2ProgramTextureState;

/* A program's blend equation, kept as its ALPHA register packs it. */
typedef struct p2BlendEquation {
    unsigned short a : 2;
    unsigned short b : 2;
    unsigned short c : 2;
    unsigned short d : 2;
    unsigned short fix : 8;
} p2BlendEquation;

#include "dw4/p2/renderState.h"

void p2SetCapability(int capability, int on);
void p2UploadFog(void);
void p2SoftwareBlendOneWeight(int count, float *out);
void p2SoftwareBlendTwoWeights(int count, float *out);
void p2SoftwareBlendThreeWeights(int count, float *out);
void p2SoftwareBlendFourWeights(int count, float *out);
void p2SoftwareBlendWeights(int count, int weights, float *out);
void p2DrawClearSprites(int width, int height, unsigned int depth);
int p2LoadVuProgram(int program);
void p2ParseVuProgramList(const char *list);
p2DisplayList *p2AllocDisplayList(void);
void p2FreeDisplayListBlock(p2DisplayList *list);

extern char p2DepthTestEnabled[P2_PROGRAM_COUNT];
extern char p2DepthFunction[P2_PROGRAM_COUNT];
extern char p2DepthWriteDisabled[P2_PROGRAM_COUNT];
extern p2BlendEquation p2BlendEquations[P2_PROGRAM_COUNT];
extern p2ProgramTextureState p2ProgramTexture;
extern float p2FogScale;
extern float p2FogOffset;
extern float p2FogEnable;
extern p2FogUploadTemplate p2FogUpload;
extern unsigned int p2FogUploadNop;
extern p2VectorUploadTemplate p2ColorScalerUpload;
extern unsigned int p2ColorScalerUploadNop;
extern p2VectorUploadTemplate p2ComponentScaleUpload;
extern unsigned int p2ComponentScaleUploadNop;

extern const float *p2BlendPositions;
extern const float *p2BlendMatrices;
extern const void *p2BlendWeights;
extern const unsigned char *p2BlendIndices;
extern int p2BlendIndexStride;
extern int p2BlendWeightLimit;
extern int p2BlendMatrixBase;
extern int p2BlendMatrixCount;
extern const void *p2BlendIndexArray;
extern const void *p2BlendWeightArray;

extern int p2ClearWidth;
extern int p2ClearPass;
extern int p2ClearRegisters[8];
extern int p2ClearDrawBufferRegisters[10];
extern int p2ClearSpriteRegisters[2];

extern int p2ImagePoolSize;
extern int p2VuMemoryUsed[2];
extern int p2VuMemorySize[2];
extern int p2VuProgramLast;
extern char p2VuProgramList[];
extern int p2VuMicrocode;
extern p2ComponentLayout p2ComponentLayouts[P2_COMPONENT_COUNT];

/* What DISPLAY1 and DISPLAY2 were given; nothing reads it back. */
typedef struct p2ReadCircuitRect {
    int dx;
    int dy;
    int dw;
    int dh;
    int magh;
    int magv;
} p2ReadCircuitRect;
extern p2ReadCircuitRect p2ReadCircuitRects[2];

extern int p2WatchdogEnabled;
extern int p2DisplayFrameCount;
extern int p2RequestedFrameMode;
extern int p2VblankStartIntcHandlerId;
extern int p2Vif1IntcHandlerId;

extern p2DmaPacket *p2SavedVif1Packet;
extern p2DmaPacket p2DisplayListPacket;
extern p2DisplayList *p2RecordingBlock;
extern p2DisplayList *p2RecordingList;
extern p2DmaChainTag p2DisplayListReturnTag;
extern p2DmaChainTag p2DisplayListNextTag;
extern unsigned int p2TexturePatchMarker;

/* Writing past the limit of the current VIF1 packet hands it over: while a display list is
 * recorded the list grows a block instead. */
static inline void p2EndVif1Write(void) {
    if (p2DmaCurrentPacket[P2_DMA_VIF1]->cursor >= p2DmaCurrentPacket[P2_DMA_VIF1]->limit) {
        if (p2DisplayListMode != 0) {
            p2GrowDisplayList();
        } else {
            p2SubmitDmaPacket(P2_DMA_VIF1);
        }
    }
}

/* Switches a capability of the current program on; the switch runs only on a change. */
void p2EnableCapability(int capability) {
    int bit = 1 << capability;
    unsigned int *flags = &p2ProgramFlags[p2CurrentProgram];
    if (!(bit & *flags)) {
        *flags |= bit;
        p2SetCapability(capability, 1);
    }
}

void p2DisableCapability(int capability) {
    int bit = 1 << capability;
    unsigned int *flags = &p2ProgramFlags[p2CurrentProgram];
    if (bit & *flags) {
        *flags &= ~bit;
        p2SetCapability(capability, 0);
    }
}

int p2IsCapabilityEnabled(int capability) {
    int program = p2CurrentProgram;
    int bit = 1 << capability;
    return (bit & p2ProgramFlags[program]) != 0;
}

/* Sends the depth test and depth write of the current program's context; with the test off the
 * GS still needs ZTE set, so it passes every pixel and writes nothing. */
static void p2UpdateDepthTest(void) {
    if (p2CurrentProgram == 0) {
        if (p2DepthTestEnabled[0] != 0) {
            p2CurrentGsRegisters->test[0].field.zte = 1;
            p2CurrentGsRegisters->test[0].field.ztst = p2DepthFunction[0];
            p2CurrentGsRegisters->zbuf[0].field.zmsk = p2DepthWriteDisabled[0];
        } else {
            p2CurrentGsRegisters->test[0].field.zte = 1;
            p2CurrentGsRegisters->test[0].field.ztst = P2_ZTST_ALWAYS;
            p2CurrentGsRegisters->zbuf[0].field.zmsk = 1;
        }
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEST_1) | P2_GS_BIT(P2_GS_ZBUF_1);
        if (p2ExtraPassCount != 0) {
            p2CurrentGsRegisters->test[1].field.zte = p2CurrentGsRegisters->test[0].field.zte;
            p2CurrentGsRegisters->test[1].field.ztst = p2CurrentGsRegisters->test[0].field.ztst;
            p2CurrentGsRegisters->zbuf[1].field.zmsk = p2CurrentGsRegisters->zbuf[0].field.zmsk;
            p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
            p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEST_2) | P2_GS_BIT(P2_GS_ZBUF_2);
        }
    } else {
        if (p2DepthTestEnabled[1] != 0) {
            p2CurrentGsRegisters->test[1].field.zte = 1;
            p2CurrentGsRegisters->test[1].field.ztst = p2DepthFunction[1];
            p2CurrentGsRegisters->zbuf[1].field.zmsk = p2DepthWriteDisabled[1];
        } else {
            p2CurrentGsRegisters->test[1].field.zte = 1;
            p2CurrentGsRegisters->test[1].field.ztst = P2_ZTST_ALWAYS;
            p2CurrentGsRegisters->zbuf[1].field.zmsk = 1;
        }
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEST_2) | P2_GS_BIT(P2_GS_ZBUF_2);
    }
}

/* Switches every capability of every program off. Program 0 and program 1 share register set
 * 0; program n above 1 uses set n - 1. */
void p2InitCapabilities(void) {
    int program;
    int capability;
    int set;

    for (program = 0; program < P2_PROGRAM_COUNT; program++) {
        set = 0;
        if (program > 1) {
            set = program - 1;
        }
        p2CurrentProgram = program;
        p2CurrentGsRegisters = &p2GsRegisterSets[set];
        for (capability = 0; capability < P2_CAPABILITY_COUNT; capability++) {
            p2SetCapability(capability, 0);
        }
        p2ProgramFlags[program] = 0;
    }
    p2CurrentProgram = 0;
    p2CurrentGsRegisters = &p2GsRegisterSets[0];
}

/* Switches a capability of the current program; the next draw sends what the switch marks. */
void p2SetCapability(int capability, int on) {
    int bit;

    p2StatCapabilityChanges++;
    switch (capability) {
    case 0:
        p2DepthTestEnabled[p2CurrentProgram] = on;
        p2UpdateDepthTest();
        break;
    case 1:
        if (p2CurrentProgram == 0) {
            p2CurrentGsRegisters->prmode.field.tme = on;
            p2DirtyFlags |= 0x51;
            p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_PRMODE);
        }
        bit = 1 << p2CurrentProgram;
        if (on) {
            p2ProgramTexture.enabled |= bit;
        } else {
            p2ProgramTexture.enabled &= ~bit;
        }
        break;
    case 2:
        p2CurrentGsRegisters->prmode.field.abe = on;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_PRMODE);
        if (p2CurrentProgram != 0) {
            p2DirtyFlags |= 0x111;
        }
        break;
    case 3:
        if (p2CurrentProgram == 0) {
            p2CurrentGsRegisters->test[0].field.ate = on;
            p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
            p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEST_1);
            if (p2ExtraPassCount != 0) {
                p2CurrentGsRegisters->test[1].field.ate = on;
                p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
                p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEST_2);
            }
        } else {
            p2CurrentGsRegisters->test[1].field.ate = on;
            p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
            p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEST_2);
        }
        break;
    case 4:
        if (p2CurrentProgram == 0) {
            p2CurrentGsRegisters->test[0].field.date = on;
            p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
            p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEST_1);
            if (p2ExtraPassCount != 0) {
                p2CurrentGsRegisters->test[1].field.date = on;
                p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
                p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEST_2);
            }
        } else {
            p2CurrentGsRegisters->test[1].field.date = on;
            p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
            p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEST_2);
        }
        break;
    case 5:
        p2CurrentGsRegisters->prmode.field.aa1 = on;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_PRMODE);
        break;
    case 7:
        p2CurrentGsRegisters->prmode.field.fge = on;
        p2DirtyFlags |= 0x51;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_PRMODE);
        if (on) {
            p2FogEnable = 1.0f;
        } else {
            p2FogEnable = 0.0f;
        }
        p2UploadFog();
        break;
    case 11:
        p2CurrentGsRegisters->dthe.field.on = on;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_DTHE);
        break;
    case 13:
        p2DirtyFlags |= 0x11;
        break;
    case 14:
        p2DirtyFlags |= 0x11;
        break;
    case 12:
        p2DirtyFlags |= 0x4;
        break;
    case 16:
        p2DirtyFlags |= 0x11;
        break;
    case 15:
        p2DirtyFlags |= 0x11;
        break;
    case 17:
        p2CurrentGsRegisters->prmode.field.iip = on;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_PRMODE);
        break;
    case 8:
        if (on) {
            p2EnableLighting();
        } else {
            p2DisableLighting();
        }
        if ((p2ProgramFlags[p2CurrentProgram] >> P2_CAP_VERTEX_BLEND) & 1) {
            p2DirtyFlags |= 0x20;
        }
        break;
    case 10:
        p2DirtyFlags |= 0x11;
        if (p2CurrentProgram != 0) {
            p2DirtyFlags |= 0x100;
        }
        break;
    case 6:
        p2DirtyFlags |= 0x11;
        break;
    case 18:
        p2DirtyFlags |= 0x11;
        break;
    case 19:
        p2DirtyFlags |= 0x11;
        break;
    case 20:
        p2DirtyFlags |= 0x4;
        break;
    case P2_CAP_VERTEX_BLEND:
        p2DirtyFlags |= 0x31;
        if (((p2ProgramFlags[p2CurrentProgram] >> P2_CAP_LIGHTING) & 1) && !on) {
            p2DirtyFlags |= 0x4;
        }
        break;
    case 25:
        p2DirtyFlags |= 0x11;
        break;
    case 22:
        p2DirtyFlags |= 0x91;
        if (!on) {
            unsigned int flags = p2ProgramFlags[p2CurrentProgram];
            if ((flags >> P2_CAP_LIGHTING) & 1) {
                p2DirtyFlags |= 0x4;
            }
            if ((flags >> P2_CAP_VERTEX_BLEND) & 1) {
                p2DirtyFlags |= 0x20;
            }
        }
        break;
    case 23:
        if (on) {
            p2CopyContext1ToContext2();
            p2DirtyFlags |= 0x100;
            p2CurrentGsRegisters->prmodecont.field.on = 1;
            p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
            p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_PRMODECONT);
        } else {
            p2CurrentGsRegisters->prmodecont.field.on = 0;
            p2SendGsRegister(P2_GS_PRMODECONT);
            p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
            p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_PRMODE);
        }
        p2DirtyFlags |= 0x91;
        break;
    case 26:
        p2DirtyFlags |= 0x1;
        break;
    case 27:
        p2DirtyFlags |= 0x11;
        break;
    }
}

void p2SetDepthFunction(int function, int writeDisabled) {
    int program = p2CurrentProgram;
    p2DepthFunction[program] = function;
    p2DepthWriteDisabled[program] = writeDisabled;
    p2UpdateDepthTest();
}

/* Sets the GS blend equation of the current program, (A - B) * C >> 7 + D, and keeps it packed
 * as the program's ALPHA image. */
void p2SetBlendEquation(int a, int b, int c, int d, int fix) {
    *(unsigned short *)&p2BlendEquations[p2CurrentProgram] = a | (b << 2) | (c << 4) | (d << 6) | (fix << 8);
    if (p2CurrentProgram == 0) {
        p2CurrentGsRegisters->alpha[0].field.a = a;
        p2CurrentGsRegisters->alpha[0].field.b = b;
        p2CurrentGsRegisters->alpha[0].field.c = c;
        p2CurrentGsRegisters->alpha[0].field.d = d;
        p2CurrentGsRegisters->alpha[0].field.fix = fix;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_ALPHA_1);
    } else {
        p2CurrentGsRegisters->alpha[1].field.a = a;
        p2CurrentGsRegisters->alpha[1].field.b = b;
        p2CurrentGsRegisters->alpha[1].field.c = c;
        p2CurrentGsRegisters->alpha[1].field.d = d;
        p2CurrentGsRegisters->alpha[1].field.fix = fix;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_ALPHA_2);
    }
}

void p2SetFrameBufferAlpha(unsigned char on) {
    int value;
    long long dirty;

    if (p2CurrentProgram == 0) {
        value = on;
        p2CurrentGsRegisters->fba[0].field.on = value;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_FBA_1);
        if (p2ExtraPassCount != 0) {
            p2CurrentGsRegisters->fba[1].field.on = value;
            p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
            dirty = p2GsDirtyRegisters | P2_GS_BIT(P2_GS_FBA_2);
            p2GsDirtyRegisters = dirty;
        }
    } else {
        p2CurrentGsRegisters->fba[1].field.on = on;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        dirty = p2GsDirtyRegisters | P2_GS_BIT(P2_GS_FBA_2);
        p2GsDirtyRegisters = dirty;
    }
}

void p2SetPixelAlphaBlend(unsigned char on) {
    p2CurrentGsRegisters->pabe.field.on = on;
    p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
    p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_PABE);
}

void p2SetAlphaTest(int method, int reference, int fail) {
    long long dirty;

    if (p2CurrentProgram == 0) {
        p2CurrentGsRegisters->test[0].field.atst = method;
        p2CurrentGsRegisters->test[0].field.aref = reference;
        p2CurrentGsRegisters->test[0].field.afail = fail;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEST_1);
        if (p2ExtraPassCount != 0) {
            p2CurrentGsRegisters->test[1].field.atst = method;
            p2CurrentGsRegisters->test[1].field.aref = reference;
            p2CurrentGsRegisters->test[1].field.afail = fail;
            p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
            dirty = p2GsDirtyRegisters | P2_GS_BIT(P2_GS_TEST_2);
            p2GsDirtyRegisters = dirty;
        }
    } else {
        p2CurrentGsRegisters->test[1].field.atst = method;
        p2CurrentGsRegisters->test[1].field.aref = reference;
        p2CurrentGsRegisters->test[1].field.afail = fail;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        dirty = p2GsDirtyRegisters | P2_GS_BIT(P2_GS_TEST_2);
        p2GsDirtyRegisters = dirty;
    }
}

void p2SetDestinationAlphaMode(int mode) {
    if (p2CurrentProgram == 0) {
        p2CurrentGsRegisters->test[0].field.datm = mode;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEST_1);
        if (p2ExtraPassCount != 0) {
            p2CurrentGsRegisters->test[1].field.datm = mode;
            p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
            p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEST_2);
        }
    } else {
        p2CurrentGsRegisters->test[1].field.datm = mode;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEST_2);
    }
}

void p2SetFogColour(float r, float g, float b) {
    p2CurrentGsRegisters->fogcol.field.fcr = (unsigned int)(255.0f * r);
    p2CurrentGsRegisters->fogcol.field.fcg = (unsigned int)(255.0f * g);
    p2CurrentGsRegisters->fogcol.field.fcb = (unsigned int)(255.0f * b);
    p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
    p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_FOGCOL);
}

/* Sends the fog scale, offset and enable to the VU1 constants the fog programs read. */
void p2UploadFog(void) {
    unsigned int *p = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;

    p[0] = p2FogUpload.tag.word[0];
    p[1] = p2FogUpload.tag.word[1];
    p[2] = p2FogUpload.tag.word[2];
    p[3] = p2FogUpload.tag.word[3];
    p[4] = p2FogUpload.flush;
    p[5] = p2FogUploadNop;
    p[6] = p2FogUploadNop;
    p[7] = p2FogUploadNop;
    p[8] = p2FogUpload.unpack;
    ((float *)p)[9] = p2FogScale;
    ((float *)p)[10] = p2FogOffset;
    ((float *)p)[11] = p2FogEnable;
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (unsigned int)(p + 12);
    p2EndVif1Write();
}

/* Linear fog (mode 0) runs from 255 at start to 0 at end; modes 1 and 2 take the density. */
void p2SetFog(int mode, int unused, float start, float end, float density, float unused0, float unused1,
              float unused2) {
    float scale;

    if (p2FogMode != mode) {
        p2FogMode = mode;
        p2DirtyFlags |= 1;
    }
    switch (mode) {
    case 0:
        scale = -255.0f / (end - start);
        p2FogScale = scale;
        p2FogOffset = 255.0f - (scale * start);
        break;
    case 1:
    case 2:
        p2FogScale = density;
        p2FogOffset = density;
        break;
    case 3:
        break;
    }
    p2UploadFog();
}

void p2SetDitherMatrix(long long matrix) {
    p2CurrentGsRegisters->dimx = matrix;
    p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
    p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_DIMX);
}

void p2SetColourClamp(int on) {
    p2CurrentGsRegisters->colclamp.field.on = on;
    p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
    p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_COLCLAMP);
}

/* Sends the colour scaler's four factors to VU1 when it is on, and records its state. */
int p2SetColorScaler(int state, const float *value) {
    unsigned int *p;

    if (state != 0) {
        p = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
        p[0] = p2ColorScalerUpload.tag.word[0];
        p[1] = p2ColorScalerUpload.tag.word[1];
        p[2] = p2ColorScalerUpload.tag.word[2];
        p[3] = p2ColorScalerUpload.tag.word[3];
        p[4] = p2ColorScalerUpload.flush;
        p[5] = p2ColorScalerUploadNop;
        p[6] = p2ColorScalerUploadNop;
        p[7] = p2ColorScalerUpload.unpack.word;
        ((float *)p)[8] = value[0];
        ((float *)p)[9] = value[1];
        ((float *)p)[10] = value[2];
        ((float *)p)[11] = value[3];
        p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (unsigned int)(p + 12);
        p2EndVif1Write();
    }
    p2ColorScalerState = state;
    p2DirtyFlags |= 0x11;
    return 1;
}

/* Sets the scissor rectangle in GL terms (origin at the bottom left) for the current program's
 * context, clamped to the buffer drawn into. In field rendering the buffer is half height. */
void p2SetScissor(int x, int y, int width, int height) {
    int top;
    int right;
    int bottom;
    int limit;
    int antialias;
    int bufferHeight;

    antialias = (p2GetDisplayFlags() & P2_DISPLAY_ANTIALIAS) != 0;
    if (p2Display.frameMode == 0 && p2Display.interlaced > 0 && p2Display.renderTarget == -1) {
        y = y / 2;
        height = height / 2;
    }
    if (p2Display.renderTarget < 0) {
        bufferHeight = antialias != 0 ? p2Display.antialiasHeight : p2Display.height;
    } else {
        bufferHeight = p2GetTextureHeight((P2Texture *)p2Display.renderTarget);
    }
    bottom = bufferHeight - y - 1;
    right = x + width - 1;
    top = bottom - height + 1;
    if (top < 0) top = 0;
    if (bottom < 0) bottom = 0;
    if (x < 0) x = 0;
    if (right < 0) right = 0;
    limit = antialias != 0 ? p2Display.antialiasWidth : p2Display.width;
    if (right >= limit) {
        limit = antialias != 0 ? p2Display.antialiasWidth : p2Display.width;
        right = limit - 1;
    }
    if (p2CurrentProgram == 0) {
        p2CurrentGsRegisters->scissor[0].field.scay1 = bottom;
        p2CurrentGsRegisters->scissor[0].field.scay0 = top;
        p2CurrentGsRegisters->scissor[0].field.scax1 = right;
        p2CurrentGsRegisters->scissor[0].field.scax0 = x;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_SCISSOR_1);
        if (p2ExtraPassCount != 0) {
            p2CurrentGsRegisters->scissor[1].field.scay1 = bottom;
            p2CurrentGsRegisters->scissor[1].field.scay0 = top;
            p2CurrentGsRegisters->scissor[1].field.scax1 = right;
            p2CurrentGsRegisters->scissor[1].field.scax0 = x;
            p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
            p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_SCISSOR_2);
        }
    } else {
        p2CurrentGsRegisters->scissor[1].field.scay1 = bottom;
        p2CurrentGsRegisters->scissor[1].field.scay0 = top;
        p2CurrentGsRegisters->scissor[1].field.scax1 = right;
        p2CurrentGsRegisters->scissor[1].field.scax0 = x;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_SCISSOR_2);
    }
}

/* The inputs of the CPU vertex blend, used when the VU1 cannot blend the array itself. */
void p2SetSoftwareBlendSource(const float *positions, const float *matrices, const void *weights,
                              const unsigned char *indices, int indexStride) {
    p2BlendPositions = positions;
    p2BlendMatrices = matrices;
    p2BlendWeights = weights;
    p2BlendIndices = indices;
    p2BlendIndexStride = indexStride;
}

/* Blends any number of weights per vertex, one indexed matrix per weight. */
void p2SoftwareBlendWeights(int count, int weightCount, float *out) {
    int i;
    int j;
    const float *position = p2BlendPositions;
    const float *weights = p2BlendWeights;
    const unsigned char *indices = p2BlendIndices;
    const float *matrices = p2BlendMatrices;
    int stride = p2BlendIndexStride;

    for (i = 0; i < count; i++) {
        asm volatile {
            vmulx.xyzw vf9, vf0, vf0x
            mtsab position, 0
            lq a2, 0(position)
            lq a3, 16(position)
            qfsrv a2, a3, a2
            qmtc2 a2, vf17
        }
        for (j = 0; j < weightCount; j++) {
            int index = indices[j];
            float weight = weights[j];
            const float *matrix = matrices + (index << 4);
            int weightBits;
            asm volatile {
                mfc1 weightBits, weight
                lqc2 vf1, 0(matrix)
                lqc2 vf2, 16(matrix)
                lqc2 vf3, 32(matrix)
                lqc2 vf4, 48(matrix)
                qmtc2 weightBits, vf8
                vmulax.xyzw ACC, vf1, vf17x
                vmadday.xyzw ACC, vf2, vf17y
                vmaddaz.xyzw ACC, vf3, vf17z
                vmaddw.xyzw vf25, vf4, vf0w
                vmulx.xyzw vf25, vf25, vf8x
                vadd.xyzw vf9, vf9, vf25
            }
        }
        asm volatile {
            qmfc2 a2, vf9
            sw a2, 0(out)
            prot3w a2, a2
            sw a2, 4(out)
            prot3w a2, a2
            sw a2, 8(out)
        }
        position += 3;
        out += 3;
        weights += stride;
        indices += stride;
    }
}

void p2SoftwareBlendFourWeights(int count, float *out) {
    int i;
    const float *position = p2BlendPositions;
    const unsigned char *indices = p2BlendIndices;
    const float *weights = p2BlendWeights;
    const float *matrices = p2BlendMatrices;
    int stride = p2BlendIndexStride;

    for (i = 0; i < count; i++) {
        const float *matrix0 = matrices + indices[0] * 16;
        const float *matrix1 = matrices + indices[1] * 16;
        const float *matrix2 = matrices + indices[2] * 16;
        const float *matrix3 = matrices + indices[3] * 16;
        asm {
            lqc2 vf1, 0(matrix0)
            lqc2 vf2, 16(matrix0)
            lqc2 vf3, 32(matrix0)
            lqc2 vf4, 48(matrix0)
            lqc2 vf5, 0(matrix1)
            lqc2 vf6, 16(matrix1)
            lqc2 vf7, 32(matrix1)
            lqc2 vf8, 48(matrix1)
            lqc2 vf9, 0(matrix2)
            lqc2 vf10, 16(matrix2)
            lqc2 vf11, 32(matrix2)
            lqc2 vf12, 48(matrix2)
            lqc2 vf13, 0(matrix3)
            lqc2 vf14, 16(matrix3)
            lqc2 vf15, 32(matrix3)
            lqc2 vf16, 48(matrix3)
            mtsab position, 0
            lq a2, 0(position)
            lq a3, 16(position)
            qfsrv a2, a3, a2
            qmtc2 a2, vf17
            mtsab weights, 0
            lq a2, 0(weights)
            lq a3, 16(weights)
            qfsrv a2, a3, a2
            qmtc2 a2, vf20
            vmulaw.xyzw ACC, vf4, vf0w
            vmaddax.xyzw ACC, vf1, vf17x
            vmadday.xyzw ACC, vf2, vf17y
            vmaddz.xyzw vf25, vf3, vf17z
            vmulaw.xyzw ACC, vf8, vf0w
            vmaddax.xyzw ACC, vf5, vf17x
            vmadday.xyzw ACC, vf6, vf17y
            vmaddz.xyzw vf26, vf7, vf17z
            vmulaw.xyzw ACC, vf12, vf0w
            vmaddax.xyzw ACC, vf9, vf17x
            vmadday.xyzw ACC, vf10, vf17y
            vmaddz.xyzw vf27, vf11, vf17z
            vmulaw.xyzw ACC, vf16, vf0w
            vmaddax.xyzw ACC, vf13, vf17x
            vmadday.xyzw ACC, vf14, vf17y
            vmaddz.xyzw vf28, vf15, vf17z
            vmulax.xyzw ACC, vf25, vf20x
            vmadday.xyzw ACC, vf26, vf20y
            vmaddaz.xyzw ACC, vf27, vf20z
            vmaddw.xyzw vf30, vf28, vf20w
            qmfc2 a2, vf30
            sw a2, 0(out)
            prot3w a2, a2
            sw a2, 4(out)
            prot3w a2, a2
            sw a2, 8(out)
        }
        position += 3;
        out += 3;
        weights += stride;
        indices += stride;
    }
}

void p2SoftwareBlendThreeWeights(int count, float *out) {
    int i;
    const float *position = p2BlendPositions;
    const unsigned char *indices = p2BlendIndices;
    const float *weights = p2BlendWeights;
    const float *matrices = p2BlendMatrices;
    int stride = p2BlendIndexStride;

    for (i = 0; i < count; i++) {
        const float *matrix0 = matrices + indices[0] * 16;
        const float *matrix1 = matrices + indices[1] * 16;
        const float *matrix2 = matrices + indices[2] * 16;
        asm {
            lqc2 vf1, 0(matrix0)
            lqc2 vf2, 16(matrix0)
            lqc2 vf3, 32(matrix0)
            lqc2 vf4, 48(matrix0)
            lqc2 vf5, 0(matrix1)
            lqc2 vf6, 16(matrix1)
            lqc2 vf7, 32(matrix1)
            lqc2 vf8, 48(matrix1)
            lqc2 vf9, 0(matrix2)
            lqc2 vf10, 16(matrix2)
            lqc2 vf11, 32(matrix2)
            lqc2 vf12, 48(matrix2)
            mtsab position, 0
            lq a2, 0(position)
            lq a3, 16(position)
            qfsrv a2, a3, a2
            qmtc2 a2, vf17
            mtsab weights, 0
            lq a2, 0(weights)
            lq a3, 16(weights)
            qfsrv a2, a3, a2
            qmtc2 a2, vf20
            vmulaw.xyzw ACC, vf4, vf0w
            vmaddax.xyzw ACC, vf1, vf17x
            vmadday.xyzw ACC, vf2, vf17y
            vmaddz.xyzw vf25, vf3, vf17z
            vmulaw.xyzw ACC, vf8, vf0w
            vmaddax.xyzw ACC, vf5, vf17x
            vmadday.xyzw ACC, vf6, vf17y
            vmaddz.xyzw vf26, vf7, vf17z
            vmulaw.xyzw ACC, vf12, vf0w
            vmaddax.xyzw ACC, vf9, vf17x
            vmadday.xyzw ACC, vf10, vf17y
            vmaddz.xyzw vf27, vf11, vf17z
            vmulax.xyzw ACC, vf25, vf20x
            vmadday.xyzw ACC, vf26, vf20y
            vmaddz.xyzw vf30, vf27, vf20z
            qmfc2 a2, vf30
            sw a2, 0(out)
            prot3w a2, a2
            sw a2, 4(out)
            prot3w a2, a2
            sw a2, 8(out)
        }
        position += 3;
        out += 3;
        weights += stride;
        indices += stride;
    }
}

void p2SoftwareBlendTwoWeights(int count, float *out) {
    int i;
    const float *position = p2BlendPositions;
    const unsigned char *indices = p2BlendIndices;
    const float *weights = p2BlendWeights;
    const float *matrices = p2BlendMatrices;
    int stride = p2BlendIndexStride;

    for (i = 0; i < count; i++) {
        const float *matrix0 = matrices + indices[0] * 16;
        const float *matrix1 = matrices + indices[1] * 16;
        asm {
            lqc2 vf1, 0(matrix0)
            lqc2 vf2, 16(matrix0)
            lqc2 vf3, 32(matrix0)
            lqc2 vf4, 48(matrix0)
            lqc2 vf5, 0(matrix1)
            lqc2 vf6, 16(matrix1)
            lqc2 vf7, 32(matrix1)
            lqc2 vf8, 48(matrix1)
            mtsab position, 0
            lq a2, 0(position)
            lq a3, 16(position)
            qfsrv a2, a3, a2
            qmtc2 a2, vf17
            mtsab weights, 0
            lq a2, 0(weights)
            lq a3, 16(weights)
            qfsrv a2, a3, a2
            qmtc2 a2, vf20
            vmulaw.xyzw ACC, vf4, vf0w
            vmaddax.xyzw ACC, vf1, vf17x
            vmadday.xyzw ACC, vf2, vf17y
            vmaddz.xyzw vf25, vf3, vf17z
            vmulaw.xyzw ACC, vf8, vf0w
            vmaddax.xyzw ACC, vf5, vf17x
            vmadday.xyzw ACC, vf6, vf17y
            vmaddz.xyzw vf26, vf7, vf17z
            vmulax.xyzw ACC, vf25, vf20x
            vmaddy.xyzw vf30, vf26, vf20y
            qmfc2 a2, vf30
            sw a2, 0(out)
            prot3w a2, a2
            sw a2, 4(out)
            prot3w a2, a2
            sw a2, 8(out)
        }
        position += 3;
        out += 3;
        weights += stride;
        indices += stride;
    }
}

void p2SoftwareBlendOneWeight(int count, float *out) {
    int i;
    const float *position = p2BlendPositions;
    const unsigned char *indices = p2BlendIndices;
    const float *matrices = p2BlendMatrices;
    int stride = p2BlendIndexStride;

    for (i = 0; i < count; i++) {
        const float *matrix0 = matrices + indices[0] * 16;
        asm {
            lqc2 vf1, 0(matrix0)
            lqc2 vf2, 16(matrix0)
            lqc2 vf3, 32(matrix0)
            lqc2 vf4, 48(matrix0)
            mtsab position, 0
            lq a2, 0(position)
            lq a3, 16(position)
            qfsrv a2, a3, a2
            qmtc2 a2, vf17
            vmulaw.xyzw ACC, vf4, vf0w
            vmaddax.xyzw ACC, vf1, vf17x
            vmadday.xyzw ACC, vf2, vf17y
            vmaddz.xyzw vf30, vf3, vf17z
            qmfc2 a2, vf30
            sw a2, 0(out)
            prot3w a2, a2
            sw a2, 4(out)
            prot3w a2, a2
            sw a2, 8(out)
        }
        position += 3;
        out += 3;
        indices += stride;
    }
}

int p2SoftwareBlend(int count, int weights, float *out, int matrixCount) {
    if (weights == 4) {
        p2StatFourWeightBlendVertices += count;
    }
    switch (weights) {
    case 1:
        p2SoftwareBlendOneWeight(count, out);
        break;
    case 2:
        p2SoftwareBlendTwoWeights(count, out);
        break;
    case 3:
        p2SoftwareBlendThreeWeights(count, out);
        break;
    case 4:
        p2SoftwareBlendFourWeights(count, out);
        break;
    default:
        p2SoftwareBlendWeights(count, weights, out);
        break;
    }
    return count;
}

void p2SetBlendWeightCount(int count, int limit) {
    if (p2BlendWeightCount != count || p2BlendWeightLimit != limit) {
        p2DirtyFlags |= 0x81;
    }
    p2BlendWeightCount = count;
    p2BlendWeightLimit = limit;
}

void p2SetBlendWeightArray(const void *weights) {
    p2BlendWeightArray = weights;
}

void p2SetBlendIndexArray(const void *indices) {
    p2BlendIndexArray = indices;
}

void p2SetBlendMatrices(int base, int count) {
    p2BlendMatrixBase = base;
    p2BlendMatrixCount = count;
    p2DirtyFlags |= 0xA0;
}

/* The blend matrices' packet: a DMA tag over every batch, then per batch of up to 64 matrices
 * a STCYCL, two NOPs and an UNPACK V4-32 of the batch into VU1 data memory. */
typedef struct p2BlendMatrixUploadTemplate {
    p2DmaChainTag tag;
    p2VifCode unpack;
    unsigned int f20;
    unsigned int stcycl;
} p2BlendMatrixUploadTemplate;

extern p2BlendMatrixUploadTemplate p2BlendMatrixUpload;
extern unsigned int p2BlendMatrixUploadNop;
extern p2VuBufferLayout p2VuBuffers;

typedef struct p2BlendMatrix {
    unsigned __int128 row[4];
} p2BlendMatrix;

/* Sends the current blend matrices to VU1 when the program blends vertices and they changed. */
void p2UploadBlendMatrices(void) {
    unsigned int flags = p2ProgramFlags[p2CurrentProgram];
    unsigned int *tag;
    p2BlendMatrix *dest;
    unsigned int count;
    unsigned int batches;
    p2BlendMatrix *src;
    unsigned int i;
    int address;
    unsigned __int128 *matrices;
    unsigned int n;
    unsigned __int128 *p;
    unsigned int quadwords;

    if (!((flags >> P2_CAP_VERTEX_BLEND) & 1) || !(p2DirtyFlags & P2_DIRTY_BLEND_MATRICES) || ((flags >> 22) & 1) ||
        p2BlendMatrixBase == 0) {
        return;
    }
    p = (unsigned __int128 *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    if ((unsigned int)p + p2BlendMatrixCount * 64 + 48 > p2DmaCurrentPacket[P2_DMA_VIF1]->end) {
        p2FlushVif1Packet();
        p = (unsigned __int128 *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    }
    count = p2BlendMatrixCount;
    batches = (count - 1) / 64 + 1;
    p2BlendMatrixUpload.tag.field.qwc = batches + count * 4;
    tag = (unsigned int *)p++;
    tag[0] = p2BlendMatrixUpload.tag.word[0];
    tag[1] = p2BlendMatrixUpload.tag.word[1];
    tag[2] = p2BlendMatrixUpload.tag.word[2];
    tag[3] = p2BlendMatrixUpload.tag.word[3];
    address = p2VuBuffers.address8;
    matrices = (unsigned __int128 *)p2BlendMatrixBase;
    while (batches != 0) {
        n = count < 64 ? count : 64;
        quadwords = n * 4;
        p2BlendMatrixUpload.unpack.field.immediate = address;
        p2BlendMatrixUpload.unpack.field.num = quadwords;
        ((unsigned int *)p)[0] = p2BlendMatrixUpload.stcycl;
        ((unsigned int *)p)[1] = p2BlendMatrixUploadNop;
        ((unsigned int *)p)[2] = p2BlendMatrixUploadNop;
        ((unsigned int *)p)[3] = p2BlendMatrixUpload.unpack.word;
        p++;
        src = (p2BlendMatrix *)matrices;
        dest = (p2BlendMatrix *)p;
        for (i = 0; i < n; i++) {
            unsigned __int128 row0 = src->row[0];
            unsigned __int128 row1 = src->row[1];
            unsigned __int128 row2 = src->row[2];
            unsigned __int128 row3 = src->row[3];
            dest->row[0] = row0;
            dest->row[1] = row1;
            dest->row[2] = row2;
            dest->row[3] = row3;
            src++;
            dest++;
        }
        p = (unsigned __int128 *)dest;
        count -= n;
        batches--;
        address += quadwords;
        matrices += quadwords;
    }
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (unsigned int)p;
    p2EndVif1Write();
}

void p2SetClearWidth(int width) {
    p2ClearWidth = width;
    p2BuildDisplayPacket();
}

void p2SetClearPasses(int on) {
    p2ClearPasses = on ? 2 : 0;
}

/* Clears the colour (mask bit 0) and depth (mask bit 1) of the buffer drawn into by drawing
 * sprites over it in context 1, then restores the registers it borrowed. */
void p2Clear(int mask, unsigned int colour, int depth) {
    long long prmode;
    long long zbuf;
    int antialias;
    int height;
    long long test;
    long long frame;
    long long scissor;

    antialias = (p2GetDisplayFlags() & P2_DISPLAY_ANTIALIAS) != 0;
    if (mask != 0) {
        if (p2Display.renderTarget < 0) {
            height = antialias != 0 ? p2Display.antialiasHeight : p2Display.height;
        } else {
            height = p2GetTextureHeight((P2Texture *)p2Display.renderTarget);
        }
        prmode = p2CurrentGsRegisters->prmode.word;
        test = p2CurrentGsRegisters->test[0].word;
        zbuf = p2CurrentGsRegisters->zbuf[0].word;
        frame = p2CurrentGsRegisters->frame[0].word;
        scissor = p2CurrentGsRegisters->scissor[0].word;
        if (!(mask & 1)) p2CurrentGsRegisters->frame[0].field.fbmsk = -1;
        p2CurrentGsRegisters->scissor[0].field.scax0 = 0;
        p2CurrentGsRegisters->scissor[0].field.scay0 = 0;
        p2CurrentGsRegisters->scissor[0].field.scax1 = (antialias != 0 ? p2Display.antialiasWidth : p2Display.width) - 1;
        p2CurrentGsRegisters->scissor[0].field.scay1 = (antialias != 0 ? p2Display.antialiasHeight : p2Display.height) - 1;
        {
            p2GsRegisterSet *gs = p2CurrentGsRegisters;
            gs->prmode.word = 0;
            gs->prim.field.type = P2_PRIM_SPRITE;
        }
        {
            p2GsRegisterSet *gs = p2CurrentGsRegisters;
            gs->test[0].word = 0;
            gs->test[0].field.zte = 1;
        }
        p2CurrentGsRegisters->test[0].field.ztst = P2_ZTST_ALWAYS;
        p2CurrentGsRegisters->zbuf[0].field.zmsk = ((mask & 2) != 0) ^ 1;
        p2ClearPass = 0;
        while (p2ClearPass < p2ClearPasses + 1) {
            if (p2ClearPasses != 0) {
                p2CurrentGsRegisters->rgbaq.field.r = p2ClearPass << 5;
            } else {
                p2CurrentGsRegisters->rgbaq.field.r = colour & 0xff;
            }
            p2CurrentGsRegisters->rgbaq.field.g = (colour >> 8) & 0xff;
            p2CurrentGsRegisters->rgbaq.field.b = (colour >> 16) & 0xff;
            p2CurrentGsRegisters->rgbaq.field.a = (colour >> 24) & 0xff;
            p2UploadGsRegisters(8, p2ClearRegisters);
            if (p2ClearWidth != 0) {
                p2DrawClearSprites(p2ClearWidth, height, depth);
            } else {
                p2DrawClearSprites((short)(antialias != 0 ? p2Display.antialiasWidth : p2Display.width), height, depth);
            }
            p2ClearPass += 1;
        }
        {
            p2GsRegisterSet *gs = p2CurrentGsRegisters;
            gs->prmode.word = prmode;
            gs->test[0].word = test;
            gs->zbuf[0].word = zbuf;
            gs->frame[0].word = frame;
            gs->scissor[0].word = scissor;
        }
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_PRMODE) | P2_GS_BIT(P2_GS_SCISSOR_1) | P2_GS_BIT(P2_GS_TEST_1)
            | P2_GS_BIT(P2_GS_FRAME_1) | P2_GS_BIT(P2_GS_ZBUF_1);
    }
}

/* Whether drawing goes to the antialiasing buffer: the display has one and the frame is at
 * its base page. */
static inline unsigned char p2DrawingToAntialiasBuffer(void) {
    return (p2GetDisplayFlags() & P2_DISPLAY_ANTIALIAS) && p2CurrentGsRegisters->frame[0].field.fbp == 0;
}

/* Whether each field is drawn on its own at half the height. */
static inline unsigned char p2FieldRendering(void) {
    return !p2RequestedFrameMode;
}

/* Opens the display: resets the GS for the video mode (NTSC 0-4, PAL 5-9 and 25-29, VESA 10-17,
 * HD 23), lays out the frame, depth and texture memory, brings up DMA, VU programs, pools and the
 * renderer state, and clears the buffers. colourBits and depthBits are 16, 24 or 32; with an
 * antialias size the drawing goes to a buffer of that size. */
void p2OpenDisplay(int mode, int colourBits, int depthBits, const char *programList,
                   const char *symbolTable, int antialiasWidth, int antialiasHeight) {
    int width;
    int height;
    int interlaced;
    int offsetX = 636;
    int offsetY = 50;
    int antialias = 0;
    int framePsm;
    int pageWidth;
    int pageHeight;
    int depthPageWidth;
    int depthPageHeight;
    char name[16];
    p2GsRegisterSet *gs;

    p2Display.renderTarget = -1;
    p2DepthTarget = -1;
    if (p2FirstOpen == 0 && p2DisplayClosing == 0) {
        printf("XXX\n");
        printf("FATAL : error trying to reopen the VC. display was not closed\n");
        exit(-1);
    }
    EnableCache(3);
    sceGsSyncV(0);
    switch (mode) {
    case 0:
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, p2FieldRendering() ? SCE_GS_FRAME : SCE_GS_FIELD);
        width = 256;
        interlaced = 1;
        height = p2RequestedFrameMode ? 448 : 224;
        strcpy(name, "NTSC");
        break;
    case 1:
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, p2FieldRendering() ? SCE_GS_FRAME : SCE_GS_FIELD);
        width = 320;
        interlaced = 1;
        height = p2RequestedFrameMode ? 448 : 224;
        strcpy(name, "NTSC");
        break;
    case 2:
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, p2FieldRendering() ? SCE_GS_FRAME : SCE_GS_FIELD);
        width = 384;
        interlaced = 1;
        height = p2RequestedFrameMode ? 448 : 224;
        strcpy(name, "NTSC");
        break;
    case 3:
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, p2FieldRendering() ? SCE_GS_FRAME : SCE_GS_FIELD);
        width = 512;
        interlaced = 1;
        height = p2RequestedFrameMode ? 448 : 224;
        strcpy(name, "NTSC");
        break;
    case 4:
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, p2FieldRendering() ? SCE_GS_FRAME : SCE_GS_FIELD);
        width = 640;
        interlaced = 1;
        height = p2RequestedFrameMode ? 448 : 224;
        strcpy(name, "NTSC");
        break;
    case 10:
        sceGsResetGraph(0, SCE_GS_NOINTERLACE, SCE_GS_VESA1A, SCE_GS_FRAME);
        width = 640;
        height = 480;
        interlaced = 0;
        strcpy(name, "VESA");
        break;
    case 11:
        sceGsResetGraph(0, SCE_GS_NOINTERLACE, SCE_GS_VESA1B, SCE_GS_FRAME);
        width = 640;
        height = 480;
        interlaced = 0;
        strcpy(name, "VESA");
        break;
    case 12:
        sceGsResetGraph(0, SCE_GS_NOINTERLACE, SCE_GS_VESA1C, SCE_GS_FRAME);
        width = 640;
        height = 480;
        interlaced = 0;
        strcpy(name, "VESA");
        break;
    case 14:
        sceGsResetGraph(0, SCE_GS_NOINTERLACE, SCE_GS_VESA2A, SCE_GS_FRAME);
        width = 800;
        height = 600;
        interlaced = 0;
        strcpy(name, "VESA");
        break;
    case 17:
        sceGsResetGraph(0, SCE_GS_NOINTERLACE, SCE_GS_VESA3C, SCE_GS_FRAME);
        width = 1024;
        height = 768;
        interlaced = 0;
        strcpy(name, "VESA");
        break;
    case 23:
        sceGsResetGraph(0, SCE_GS_NOINTERLACE, 0x53, SCE_GS_FRAME);
        width = 1920;
        height = 1080;
        interlaced = 0;
        strcpy(name, "HD");
        break;
    case 5:
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_PAL, p2FieldRendering() ? SCE_GS_FRAME : SCE_GS_FIELD);
        width = 256;
        interlaced = 1;
        height = p2RequestedFrameMode ? 576 : 288;
        strcpy(name, "PAL");
        break;
    case 6:
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_PAL, p2FieldRendering() ? SCE_GS_FRAME : SCE_GS_FIELD);
        width = 320;
        interlaced = 1;
        height = p2RequestedFrameMode ? 576 : 288;
        strcpy(name, "PAL");
        break;
    case 7:
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_PAL, p2FieldRendering() ? SCE_GS_FRAME : SCE_GS_FIELD);
        width = 384;
        interlaced = 1;
        height = p2RequestedFrameMode ? 576 : 288;
        strcpy(name, "PAL");
        break;
    case 8:
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_PAL, p2FieldRendering() ? SCE_GS_FRAME : SCE_GS_FIELD);
        width = 512;
        interlaced = 1;
        height = p2RequestedFrameMode ? 576 : 288;
        strcpy(name, "PAL");
        break;
    case 9:
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_PAL, p2FieldRendering() ? SCE_GS_FRAME : SCE_GS_FIELD);
        width = 640;
        interlaced = 1;
        height = p2RequestedFrameMode ? 576 : 288;
        strcpy(name, "PAL");
        break;
    case 25:
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_PAL, p2FieldRendering() ? SCE_GS_FRAME : SCE_GS_FIELD);
        width = 256;
        interlaced = 1;
        offsetX = 656;
        offsetY = 72;
        height = p2RequestedFrameMode ? 512 : 256;
        strcpy(name, "PAL");
        break;
    case 26:
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_PAL, p2FieldRendering() ? SCE_GS_FRAME : SCE_GS_FIELD);
        width = 320;
        interlaced = 1;
        offsetX = 656;
        offsetY = 72;
        height = p2RequestedFrameMode ? 512 : 256;
        strcpy(name, "PAL");
        break;
    case 27:
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_PAL, p2FieldRendering() ? SCE_GS_FRAME : SCE_GS_FIELD);
        width = 384;
        interlaced = 1;
        offsetX = 656;
        offsetY = 72;
        height = p2RequestedFrameMode ? 512 : 256;
        strcpy(name, "PAL");
        break;
    case 28:
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_PAL, p2FieldRendering() ? SCE_GS_FRAME : SCE_GS_FIELD);
        width = 512;
        interlaced = 1;
        offsetX = 656;
        offsetY = 72;
        height = p2RequestedFrameMode ? 512 : 256;
        strcpy(name, "PAL");
        break;
    case 29:
        sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_PAL, p2FieldRendering() ? SCE_GS_FRAME : SCE_GS_FIELD);
        width = 640;
        interlaced = 1;
        offsetX = 656;
        offsetY = 72;
        height = p2RequestedFrameMode ? 512 : 256;
        strcpy(name, "PAL");
        break;
    default:
        interlaced = 0;
        height = 0;
        width = 0;
        strcpy(name, "INVALID");
        break;
    }
    if (interlaced == 0) {
        p2RequestedFrameMode = 0;
    }
    p2SetDisplayFlag(P2_DISPLAY_ANTIALIAS, 0);
    if (antialiasWidth != -1 && antialiasHeight != -1 && (width != antialiasWidth || height != antialiasHeight)) {
        p2SetDisplayFlag(P2_DISPLAY_ANTIALIAS, 1);
        antialias = 1;
    }
    if (p2GetDisplayFlags() == P2_DISPLAY_32_BACK_16_FRONT) {
        printf("Alchemy display %dx%d %s (color 32 back / 16 front, depth %d)\n", width, height, name, depthBits);
    } else if (p2GetDisplayFlags() == P2_DISPLAY_ANTIALIAS) {
        printf("Alchemy display %dx%d %s (fullscreen AA (%d,%d), depth %d)\n", width, height, name,
               antialiasWidth, antialiasHeight, depthBits);
    } else if (p2GetDisplayFlags() == (P2_DISPLAY_32_BACK_16_FRONT | P2_DISPLAY_ANTIALIAS)) {
        printf("Alchemy display %dx%d %s (fullscreen AA (%d,%d) color 32 back / 16 front, depth %d)\n", width,
               height, name, antialiasWidth, antialiasHeight, depthBits);
    } else {
        printf("Alchemy display %dx%d %s (color %d, depth %d)\n", width, height, name, colourBits, depthBits);
    }
    p2Display.mode = mode;
    p2Display.interlaced = interlaced;
    p2Display.offsetX = offsetX;
    p2Display.offsetY = offsetY;
    p2CurrentGsRegisters = &p2GsRegisterSets[0];
    p2Display.width = width;
    p2Display.height = height;
    p2Display.antialiasWidth = antialiasWidth;
    p2Display.antialiasHeight = antialiasHeight;
    p2Display.depthBits = depthBits;
    p2Display.colourBits = colourBits;
    p2CurrentProgram = 0;
    p2Display.frameMode = p2RequestedFrameMode;
    p2Display.frameCount = p2DisplayFrameCount;
    p2CurrentGsRegisters->frame[0].field.fbw = (antialias ? antialiasWidth : width) / 64;
    pageHeight = 0;
    depthPageWidth = 0;
    depthPageHeight = 0;
    p2CurrentGsRegisters->frame[0].field.fbmsk = 0;
    pageWidth = 0;
    switch (colourBits) {
    case 16:
        framePsm = depthBits == 16 ? P2_PSM_CT16 : P2_PSM_CT16S;
        pageHeight = 0x40;
        pageWidth = 0x40;
        break;
    case 24:
        pageHeight = 0x20;
        framePsm = P2_PSM_CT24;
        pageWidth = 0x40;
        break;
    case 32:
        pageHeight = 0x20;
        framePsm = P2_PSM_CT32;
        pageWidth = 0x40;
        break;
    default:
        printf("Error: Invalid Bit size to screen...\n");
        framePsm = P2_PSM_CT32;
        break;
    }
    p2CurrentGsRegisters->frame[0].field.psm = framePsm;
    p2CurrentGsRegisters->xyoffset[0].field.ofx = (0x800 - ((antialias ? antialiasWidth : width) >> 1)) * 16;
    p2CurrentGsRegisters->xyoffset[0].field.ofy = (0x800 - ((antialias ? antialiasHeight : height) >> 1)) * 16;
    /* ZBUF takes the low four bits of the PSMZ format, which equal the PSMCT one's */
    switch (depthBits) {
    case 32:
        p2CurrentGsRegisters->zbuf[0].field.psm = P2_PSM_CT32;
        depthPageHeight = 0x20;
        depthPageWidth = 0x40;
        break;
    case 24:
        p2CurrentGsRegisters->zbuf[0].field.psm = P2_PSM_CT24;
        depthPageWidth = 0x40;
        depthPageHeight = 0x20;
        break;
    case 16:
        if (colourBits == 16) {
            p2CurrentGsRegisters->zbuf[0].field.psm = P2_PSM_CT16;
        } else {
            p2CurrentGsRegisters->zbuf[0].field.psm = P2_PSM_CT16S;
        }
        depthPageWidth = 0x40;
        depthPageHeight = 0x40;
        break;
    }
    p2Display.secondBufferPage = ((pageWidth - 1 + (antialias ? antialiasWidth : width)) / pageWidth)
        * ((pageHeight - 1 + (antialias ? antialiasHeight : height)) / pageHeight);
    if (p2GetDisplayFlags() & P2_DISPLAY_32_BACK_16_FRONT) {
        p2CurrentGsRegisters->zbuf[0].field.zbp = p2Display.secondBufferPage + ((width + 63) / 64) * ((height + 63) / 64);
    } else {
        p2CurrentGsRegisters->zbuf[0].field.zbp = p2Display.secondBufferPage
            + ((width + (pageWidth - 1)) / pageWidth) * ((height + (pageHeight - 1)) / pageHeight);
    }
    p2Display.textureBase = (p2CurrentGsRegisters->zbuf[0].field.zbp << 11) / 64
        + ((((depthPageWidth + (antialias ? antialiasWidth : width)) - 1) / depthPageWidth)
           * (((depthPageHeight + (antialias ? antialiasHeight : height)) - 1) / depthPageHeight) << 11) / 64;
    if (p2FirstOpen != 0) {
        printf("Base texture address = 0x%x\n", p2Display.textureBase);
    }
    if (p2Display.frameMode != 0 || p2Display.singleBuffered != 0) {
        p2CurrentGsRegisters->frame[0].field.fbp = 0;
    } else {
        p2CurrentGsRegisters->frame[0].field.fbp = p2Display.drawBuffer ? p2Display.secondBufferPage : 0;
    }
    p2CurrentGsRegisters->zbuf[0].field.zmsk = 0;
    if (p2FirstOpen != 0) {
        p2InitGsRegisterAddresses();
    }
    p2InitDmaChannels();
    {
        int registers[8] = {
            P2_GS_FRAME_1, P2_GS_FRAME_2, P2_GS_XYOFFSET_1, P2_GS_ZBUF_1, P2_GS_ZBUF_2,
            P2_GS_PRMODECONT, P2_GS_PRMODE, P2_GS_SCANMSK
        };
        p2CurrentGsRegisters->prmodecont.field.on = 0;
        p2CurrentGsRegisters->prmode.field.ctxt = 0;
        p2CurrentGsRegisters->scanmsk.field.msk = 0;
        p2UploadGsRegistersGif(8, registers, 0);
    }
    p2CurrentGsRegisters->frame[0].field.fbp = p2Display.secondBufferPage;
    if (p2GetDisplayFlags() & P2_DISPLAY_32_BACK_16_FRONT) {
        p2CurrentGsRegisters->frame[0].field.psm = P2_PSM_CT16S;
    }
    p2ClearDrawBuffer(0, 0);
    p2CurrentGsRegisters->frame[0].field.fbp = 0;
    p2CurrentGsRegisters->frame[0].field.psm = framePsm;
    p2ClearDrawBuffer(0, 0);
    P2_COPY_TO_CONTEXT_2(frame);
    gs = p2CurrentGsRegisters;
    gs->xyoffset[1].field.ofx = gs->xyoffset[0].field.ofx;
    gs->xyoffset[1].field.f2 = gs->xyoffset[0].field.f2;
    gs->xyoffset[1].field.ofy = gs->xyoffset[0].field.ofy;
    gs->xyoffset[1].field.f6 = gs->xyoffset[0].field.f6;
    P2_COPY_TO_CONTEXT_2(zbuf);
    sceGsResetPath();
    p2InitTimer();
    p2InitVu0();
    p2InitVifRegisters();
    FUN_001f7330();
    if (programList == 0 || symbolTable == 0) {
        p2InitVuPrograms("host:vu1.ini", "host:sym.ini");
    } else if (*programList == 0 || *symbolTable == 0) {
        p2InitVuPrograms("host:vu1.ini", "host:sym.ini");
    } else {
        p2InitVuPrograms(programList, symbolTable);
    }
    p2InitGsInterrupt();
    p2InitTextures();
    p2InitImagePool();
    p2InitLighting();
    p2InitSwap();
    {
        int registers[5] = { P2_GS_FRAME_1, P2_GS_FRAME_2, P2_GS_XYOFFSET_1, P2_GS_ZBUF_1, P2_GS_ZBUF_2 };
        p2UploadGsRegisters(5, registers);
    }
    p2GsBusdir = 0;
    p2writeGSPrivRegister(GSPRIV_BUSDIR);
    p2InitStateCache();
    p2InitCapabilities();
    p2SetDepthFunction(3, 1);
    p2SetBlendEquation(0, 0, 0, 0, 0);
    p2SetDitherMatrix(0);
    p2SetFrameBufferAlpha(0);
    p2SetFogColour(255.0f, 255.0f, 255.0f);
    p2DisableCapability(26);
    p2SetPixelAlphaBlend(0);
    p2SetColourClamp(1);
    {
        float scale[4] = { 0.50196078f, 0.50196078f, 0.50196078f, 1.0f };
        p2SetColorScaler(1, scale);
    }
    p2CurrentGsRegisters->scanmsk.field.msk = 0;
    if (p2Display.singleBuffered == 0 && p2Display.interlaced != 0 && p2Display.frameMode != 0
        && p2Display.frameCount == 1) {
        if (p2Display.drawBuffer == 0) {
            p2CurrentGsRegisters->scanmsk.field.msk = 3;
        } else {
            p2CurrentGsRegisters->scanmsk.field.msk = 2;
        }
    }
    p2CurrentGsRegisters->label.field.id = 0xBABE;
    p2CurrentGsRegisters->label.field.mask = 0xFFFF;
    p2SendGsRegister(P2_GS_LABEL);
    p2PalettedStages.word = 0;
    p2FlushVif1Packet();
    FUN_001f8320();
    p2CurrentGsRegisters->prmodecont.field.on = 0;
    p2CurrentGsRegisters->prmode.field.ctxt = 0;
    p2CurrentPrimitive = 0;
    p2CurrentGsRegisters->prim.field.type = 0;
    {
        int registers[4] = { P2_GS_PRMODECONT, P2_GS_PRMODE, P2_GS_PRIM, P2_GS_SCANMSK };
        p2UploadGsRegisters(4, registers);
    }
    p2SetScissor(0, 0, antialias ? antialiasWidth : width, antialias ? antialiasHeight : height);
    p2SetViewportScale((float)(0x1000 / (antialias ? (antialiasHeight < antialiasWidth ? antialiasWidth : antialiasHeight)
                                                   : (height < width ? width : height))));
    p2SetViewport(0, 0, antialias ? antialiasWidth : width, antialias ? antialiasHeight : height,
                  1.0f, 0.0f);
    p2SetTextureLod(0, 0, 0xFB0);
    if (p2WatchdogEnabled != 0) {
        p2StartWatchdog();
    }
    if (p2GetDisplayFlags() & P2_DISPLAY_32_BACK_16_FRONT) {
        p2InitReadCircuits(width, height, P2_PSM_CT16S);
    } else {
        p2InitReadCircuits(width, height, framePsm);
    }
    p2InitDisplayListPool();
    p2FirstOpen = 0;
    p2DisplayClosing = 0;
}

/* Sets the GS display registers for a width x height display of the given pixel format. With
 * frame mode and two frames both read circuits show the buffer, a line apart, and are blended. A
 * screen line is 2560 clocks, which magh spreads the width over. */
void p2InitReadCircuits(int width, int height, int psm) {
    p2GsBgcolor.field.r = 0;
    p2GsBgcolor.field.g = 0;
    p2GsBgcolor.field.b = 0;
    p2GsPmode.field.en2 = 1;
    p2GsPmode.field.crtmd = 1;
    p2GsPmode.field.mmod = 1;
    p2GsPmode.field.amod = 1;
    p2GsPmode.field.slbg = 0;
    if (p2Display.frameMode == 1 && p2Display.frameCount == 2) {
        printf("Two read circuit enabled\n");
        p2GsPmode.field.en1 = 1;
        p2GsPmode.field.alp = 0x80;
    } else {
        p2GsPmode.field.alp = 0;
        p2GsPmode.field.en1 = 0;
    }
    p2GsSmode2.field.interlaced = p2Display.interlaced;
    p2GsSmode2.field.ffmd = !p2Display.frameMode;
    p2GsSmode2.field.dpms = 0;
    if (p2Display.singleBuffered || (p2Display.frameMode && p2Display.frameCount == 1)) {
        p2GsDispfb1.field.fbp = 0;
    } else {
        p2GsDispfb1.field.fbp = p2Display.displayBuffer ? p2Display.secondBufferPage : 0;
    }
    p2GsDispfb1.field.fbw = width / 64;
    p2GsDispfb1.field.psm = psm;
    p2GsDispfb1.field.dbx = 0;
    p2GsDispfb1.field.dby = 0;
    if (p2Display.singleBuffered || (p2Display.frameMode && p2Display.frameCount == 1)) {
        p2GsDispfb2.field.fbp = 0;
    } else {
        p2GsDispfb2.field.fbp = p2Display.displayBuffer ? p2Display.secondBufferPage : 0;
    }
    p2GsDispfb2.field.fbw = width / 64;
    p2GsDispfb2.field.psm = psm;
    p2GsDispfb2.field.dbx = 0;
    if (p2Display.frameMode == 1 && p2Display.frameCount == 2) {
        p2GsDispfb2.field.dby = 1;
    } else {
        p2GsDispfb2.field.dby = 0;
    }
    if (p2Display.frameMode == 1 && p2Display.frameCount == 2) {
        p2GsDisplay1.field.dh = height - 1;
        p2GsDisplay1.field.dw = 2559;
        p2GsDisplay1.field.magh = (width + 2559) / width - 1;
        p2GsDisplay1.field.magv = 0;
        p2GsDisplay1.field.dx = p2Display.offsetX;
        p2GsDisplay1.field.dy = p2Display.offsetY;
        p2GsDisplay2.field.dh = height - 2;
        p2GsDisplay2.field.dw = 2559;
        p2GsDisplay2.field.magh = (width + 2559) / width - 1;
        p2GsDisplay2.field.magv = 0;
        p2GsDisplay2.field.dx = p2Display.offsetX;
        p2GsDisplay2.field.dy = p2Display.offsetY;
    } else {
        p2GsDisplay1.field.dh = height * 2;
        p2GsDisplay1.field.dw = width;
        p2GsDisplay1.field.magh = (width + 2559) / width - 1;
        p2GsDisplay1.field.magv = 0;
        p2GsDisplay1.field.dy = 0;
        p2GsDisplay1.field.dx = 0;
        p2GsDisplay2.field.dh = height * 2 - 1;
        p2GsDisplay2.field.dw = 2560;
        p2GsDisplay2.field.magh = (width + 2559) / width - 1;
        p2GsDisplay2.field.magv = 0;
        p2GsDisplay2.field.dy = 43;
        p2GsDisplay2.field.dx = 624;
    }
    p2GsCsr.word = 0;
    p2ReadCircuitRects[0].dx = p2GsDisplay1.field.dx;
    p2ReadCircuitRects[0].dy = p2GsDisplay1.field.dy;
    p2ReadCircuitRects[0].dw = p2GsDisplay1.field.dw;
    p2ReadCircuitRects[0].dh = p2GsDisplay1.field.dh;
    p2ReadCircuitRects[0].magh = p2GsDisplay1.field.magh;
    p2ReadCircuitRects[0].magv = p2GsDisplay1.field.magv;
    p2ReadCircuitRects[1].dx = p2GsDisplay2.field.dx;
    p2ReadCircuitRects[1].dy = p2GsDisplay2.field.dy;
    p2ReadCircuitRects[1].dw = p2GsDisplay2.field.dw;
    p2ReadCircuitRects[1].dh = p2GsDisplay2.field.dh;
    p2ReadCircuitRects[1].magh = p2GsDisplay2.field.magh;
    p2ReadCircuitRects[1].magv = p2GsDisplay2.field.magv;
    p2GsCsr.field.vsint = 1;
    p2GsCsr.field.hsint = 0;
    p2GsCsr.field.finish = 1;
    p2GsCsr.field.signal = 1;
    p2GsImr.word = -1;
    p2GsImr.field.sigmsk = 0;
    p2GsImr.field.finishmsk = 0;
    p2GsImr.field.vsmsk = 0;
    sceGsSyncV(0);
    p2writeGSPrivRegister(GSPRIV_BGCOLOR);
    p2writeGSPrivRegister(GSPRIV_PMODE);
    p2writeGSPrivRegister(GSPRIV_SMODE2);
    p2writeGSPrivRegister(GSPRIV_DISPFB1);
    p2writeGSPrivRegister(GSPRIV_DISPFB2);
    p2writeGSPrivRegister(GSPRIV_DISPLAY2);
    p2writeGSPrivRegister(GSPRIV_DISPLAY1);
    p2writeGSPrivRegister(GSPRIV_CSR);
    p2writeGSPrivRegister(GSPRIV_IMR);
}

/* The size of the buffer drawn into. */
static inline short p2DrawWidth(unsigned char antialias) {
    return antialias ? p2Display.antialiasWidth : p2Display.width;
}

static inline short p2DrawHeight(unsigned char antialias) {
    return antialias ? p2Display.antialiasHeight : p2Display.height;
}

/* Clears the buffer drawn into with one sprite sent straight through the GIF, centred in the GS
 * drawing space, then restores the registers it borrowed. */
void p2ClearDrawBuffer(int colour, int depth) {
    unsigned char antialias = p2DrawingToAntialiasBuffer();
    int offset[2] = {
        (2048 - (p2DrawWidth(antialias) >> 1)) << 4,
        (2048 - (p2DrawHeight(antialias) >> 1)) << 4
    };
    long long prmode;
    long long zbuf;
    long long test;

    prmode = p2CurrentGsRegisters->prmode.word;
    test = p2CurrentGsRegisters->test[0].word;
    zbuf = p2CurrentGsRegisters->zbuf[0].word;
    p2CurrentGsRegisters->scissor[0].field.scax0 = 0;
    p2CurrentGsRegisters->scissor[0].field.scay0 = 0;
    p2CurrentGsRegisters->scissor[0].field.scax1 = p2DrawWidth(antialias) - 1;
    p2CurrentGsRegisters->scissor[0].field.scay1 = p2DrawHeight(antialias) - 1;
    p2CurrentGsRegisters->xyoffset[0].field.ofx = offset[0];
    p2CurrentGsRegisters->xyoffset[0].field.ofy = offset[1];
    p2CurrentGsRegisters->frame[0].field.fbmsk = 0;
    p2CurrentGsRegisters->frame[0].field.fbw = p2DrawWidth(antialias) / 64;
    p2CurrentGsRegisters->zbuf[0].field.zmsk = 0;
    p2CurrentGsRegisters->prmode.word = 0;
    p2CurrentGsRegisters->prim.field.type = P2_PRIM_SPRITE;
    p2CurrentGsRegisters->test[0].word = 0;
    p2CurrentGsRegisters->test[0].field.zte = 1;
    p2CurrentGsRegisters->test[0].field.ztst = P2_ZTST_ALWAYS;
    p2CurrentGsRegisters->rgbaq.field.r = colour;
    p2CurrentGsRegisters->rgbaq.field.g = colour >> 8;
    p2CurrentGsRegisters->rgbaq.field.b = colour >> 16;
    p2CurrentGsRegisters->rgbaq.field.a = colour >> 24;
    p2CurrentGsRegisters->xyz3.field.x = offset[0];
    p2CurrentGsRegisters->xyz3.field.y = offset[1] + (p2DrawHeight(antialias) << 4);
    p2CurrentGsRegisters->xyz3.field.z = depth;
    p2CurrentGsRegisters->xyz2.field.x = offset[0] + (p2DrawWidth(antialias) << 4);
    p2CurrentGsRegisters->xyz2.field.y = offset[1];
    p2CurrentGsRegisters->xyz2.field.z = depth;
    p2UploadGsRegistersGif(10, p2ClearDrawBufferRegisters, 0);
    p2SubmitDmaPacket(P2_DMA_GIF);
    p2CurrentGsRegisters->prmode.word = prmode;
    p2CurrentGsRegisters->test[0].word = test;
    p2CurrentGsRegisters->zbuf[0].word = zbuf;
}

/* Draws the clearing sprite over the viewport, in strips of the given width when the viewport
 * divides into them; the clear passes cover fixed rectangles of the antialiasing buffer instead. */
void p2DrawClearSprites(int width, int height, unsigned int depth) {
    int i;
    int count;
    int x = p2Viewport.x;
    int y = p2Viewport.y;
    int h = p2Viewport.height;
    int w = p2Viewport.width;

    if (p2ClearPasses != 0) {
        if (p2ClearPass == 0) {
            x = 0;
            y = 0;
            w = 640;
            h = 448;
        } else if (p2ClearPass == 1) {
            x = 160;
            y = 112;
            w = 320;
            h = 224;
        } else {
            x = 286;
            y = 198;
            w = 53;
            h = 37;
        }
    }
    if (width < w && x == 0 && y == 0 && w % width == 0) {
        count = w / width;
        for (i = 0; i < count; i++) {
            p2CurrentGsRegisters->xyz3.field.x = p2CurrentGsRegisters->xyoffset[0].field.ofx + ((width * i) << 4);
            p2CurrentGsRegisters->xyz3.field.y = p2CurrentGsRegisters->xyoffset[0].field.ofy + ((height - y) << 4);
            p2CurrentGsRegisters->xyz3.field.z = depth;
            p2CurrentGsRegisters->xyz2.field.x = p2CurrentGsRegisters->xyoffset[0].field.ofx + ((width + width * i) << 4);
            p2CurrentGsRegisters->xyz2.field.y = p2CurrentGsRegisters->xyoffset[0].field.ofy + ((height - y - h) << 4);
            p2CurrentGsRegisters->xyz2.field.z = depth;
            p2UploadGsRegisters(2, p2ClearSpriteRegisters);
        }
    } else {
        p2CurrentGsRegisters->xyz3.field.x = (x << 4) + p2CurrentGsRegisters->xyoffset[0].field.ofx;
        p2CurrentGsRegisters->xyz3.field.y = p2CurrentGsRegisters->xyoffset[0].field.ofy + ((height - y) << 4);
        p2CurrentGsRegisters->xyz3.field.z = depth;
        p2CurrentGsRegisters->xyz2.field.x = p2CurrentGsRegisters->xyoffset[0].field.ofx + ((x + w) << 4);
        p2CurrentGsRegisters->xyz2.field.y = p2CurrentGsRegisters->xyoffset[0].field.ofy + ((height - y - h) << 4);
        p2CurrentGsRegisters->xyz2.field.z = depth;
        p2UploadGsRegisters(2, p2ClearSpriteRegisters);
    }
}

void p2InitImagePool(void) {
    p2ImagePool = 0;
    p2ImagePoolSize = 0x400000;
    p2GrowPool(P2_POOL_IMAGE, &p2ImagePool);
}

p2Texture *p2GetImageTexture(p2Image *image) {
    return image->texture;
}

/* Creates a small lookup image (an 8x2 32-bit or a 16x16 16-bit one) over caller memory. */
p2Image *p2CreateImage(int format, int order, int layout, void *pixels) {
    /* matching construct: declaration-order permutation sweep (24 variants) */
    int psm;
    int width;
    int height;
    p2Image *image;

    switch (layout) {
    case 0:
    case 2:
    case 10:
        break;
    default:
        return 0;
    }
    switch (format) {
    case 0:
        width = 8;
        height = 2;
        psm = 13;
        break;
    case 1:
        width = 16;
        psm = 14;
        height = width;
        break;
    default:
        return 0;
    }
    if (p2ImagePool == 0) p2GrowPool(P2_POOL_IMAGE, &p2ImagePool);
    image = p2ImagePool;
    p2ImagePool = image->next;
    image->pixels = 0;
    image->pixels = pixels;
    image->format = format;
    image->order = order;
    image->layout = layout;
    image->texture = (struct p2Texture *)p2LoadTexture(image->pixels, width, height, psm, 0);
    if (image->texture != 0) image->texture->owner = image;
    return image;
}

/* Binds a palette for the current program's texture context. */
/* matching construct: a small sweep of spellings */
void p2SetClut(p2Clut *clut) {
    if (clut->image == 0) return;
    if (p2CurrentProgram == 0) {
        p2CurrentGsRegisters->tex0[0].field.cbp = clut->image->address;
        p2CurrentGsRegisters->tex0[0].field.cpsm = clut->format;
        p2CurrentGsRegisters->tex0[0].field.csm = clut->storageMode;
        p2CurrentGsRegisters->tex0[0].field.csa = 0;
        p2CurrentGsRegisters->tex0[0].field.cld = 2;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEXTURE_30) | P2_GS_BIT(P2_GS_TEXCLUT) | P2_GS_BIT(P2_GS_TEX0_1);
    } else {
        p2CurrentGsRegisters->tex0[1].field.cbp = clut->image->address;
        p2CurrentGsRegisters->tex0[1].field.cpsm = clut->format;
        p2CurrentGsRegisters->tex0[1].field.csm = clut->storageMode;
        p2CurrentGsRegisters->tex0[1].field.csa = 0;
        p2CurrentGsRegisters->tex0[1].field.cld = 2;
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_TEXTURE_30) | P2_GS_BIT(P2_GS_TEXCLUT) | P2_GS_BIT(P2_GS_TEX0_2);
        if (p2CurrentProgram == 1) p2UploadTex0Context2();
    }
    p2CurrentGsRegisters->texclut.field.cbw = 1;
    p2CurrentGsRegisters->texclut.field.cou = 0;
    p2CurrentGsRegisters->texclut.field.cov = 0;
}

void p2FreeImage(p2Image *image) {
    image->next = p2ImagePool;
    image->texture = 0;
    p2ImagePool = image;
    image->pixels = 0;
}

/* Empties the VU program table and, given a program list, reads it and the symbol table. The
 * built-in list separates its lines with '.', which become newlines first. */
void p2InitVuPrograms(const char *programList, const char *symbolTable) {
    int i;
    int length;

    p2VuMemoryUsed[0] = 0;
    p2VuMemoryUsed[1] = 0;
    p2VuMemorySize[0] = 0x200;
    p2VuMemorySize[1] = 0x800;
    for (i = 0; i < P2_VU_PROGRAM_COUNT; i++) {
        p2VuPrograms[i].size = -1;
    }
    p2VuProgramLast = -1;
    length = strlen(p2VuProgramList);
    for (i = 0; i < length; i++) {
        if (p2VuProgramList[i] == '.') {
            p2VuProgramList[i] = '\n';
        }
    }
    if (programList != 0 && p2OpenVu1Symbols(symbolTable, (int)&p2VuMicrocode) != 0) {
        p2ParseVuProgramList(programList);
        p2CloseVu1Symbols();
        p2SetupProgramVariants();
    }
}

/* Unloads every program of one VU that is not resident, recounting the memory resident ones
 * keep. */
void p2UnloadVuPrograms(int vu) {
    int i;
    int last;
    int *used;
    p2VuProgram *program;

    used = &p2VuMemoryUsed[vu];
    *used = 0;
    last = p2VuProgramLast;
    for (i = 0; i <= last; i++) {
        program = &p2VuPrograms[i];
        if (vu == (program->flags & P2_VU_PROGRAM_VU1)) {
            if (!(program->flags & P2_VU_PROGRAM_RESIDENT)) {
                program->state = program->state & ~P2_VU_PROGRAM_LOADED;
            } else {
                *used += program->size;
            }
        }
    }
}

/* Loads the programs a draw needs. When one does not fit, VU1 is emptied once and every
 * program is loaded again; 0 then tells the caller its earlier uploads are gone, -1 that they
 * still do not fit. */
int p2LoadVuPrograms(int *programs, int *extraPrograms, int count, int extraCount) {
    int result;
    int i;

    result = 1;
    for (i = 0; i < count; i++) {
        if (p2LoadVuProgram(programs[i]) == 0) {
            break;
        }
    }
    if (i != count) {
        p2UnloadVuPrograms(1);
        p2InvalidateStateCache();
        result = 0;
        for (i = 0; i < count; i++) {
            if (p2LoadVuProgram(programs[i]) == 0) {
                return -1;
            }
        }
        for (i = 0; i < extraCount; i++) {
            if (p2LoadVuProgram(extraPrograms[i]) == 0) {
                return -1;
            }
        }
    }
    return result;
}

/* The packet that sends a program's microcode: a DMA cnt tag over the VIF codes, then per
 * 256-instruction piece an MPG and a DMA ref tag to the microcode in the symbol image. */
typedef struct p2VuProgramUploadTemplate {
    p2DmaTagWords cnt;
    p2DmaChainTag ref;
    unsigned int mark;
    unsigned int f36;
    p2VifCode mpg;
    unsigned int f44;
    unsigned int flush;
} p2VuProgramUploadTemplate;

extern p2VuProgramUploadTemplate p2VuProgramUpload;
extern unsigned int p2VuProgramUploadNop;

/* Puts a program into VU memory unless it is there: an alias takes its address from the
 * program it shares microcode with, loading that one when it is not loaded. Returns 0 when
 * the program does not fit. */
int p2LoadVuProgram(int index) {
    p2VuProgram *program = &p2VuPrograms[index];
    unsigned int *ref;
    unsigned int *p;
    int vu;
    int address;
    p2VuProgram *alias;
    int remaining;
    int channel;
    unsigned int code;
    int n;

    if (program->state & P2_VU_PROGRAM_LOADED) {
        return 1;
    }
    vu = (program->flags & P2_VU_PROGRAM_VU1) != 0;
    address = p2VuMemoryUsed[vu];
    if (program->flags & P2_VU_PROGRAM_ALIAS) {
        program->state |= P2_VU_PROGRAM_LOADED;
        alias = program->alias;
        if (!(alias->state & P2_VU_PROGRAM_LOADED)) {
            program->address = address + ((int)(program->code - alias->code) >> 3);
            program = program->alias;
        } else {
            program->address = alias->address + ((int)(program->code - alias->code) >> 3);
        }
    }
    if (!(program->state & P2_VU_PROGRAM_LOADED)) {
        remaining = program->size;
        p2VuMemoryUsed[vu] += remaining;
        if (p2VuMemoryUsed[vu] > p2VuMemorySize[vu]) {
            return 0;
        }
        channel = vu != 0;
        code = program->code;
        program->address = address;
        p = (unsigned int *)p2DmaCurrentPacket[channel]->cursor;
        while (remaining > 0) {
            n = remaining < 256 ? remaining : 256;
            p2VuProgramUpload.mpg.field.num = n;
            p2VuProgramUpload.ref.field.qwc = n >> 1;
            p2VuProgramUpload.mpg.field.immediate = address;
            p2VuProgramUpload.ref.field.addr = code;
            remaining -= n;
            address += n;
            p[0] = p2VuProgramUpload.cnt.word[0];
            p[1] = p2VuProgramUpload.cnt.word[1];
            p[2] = p2VuProgramUpload.cnt.word[2];
            p[3] = p2VuProgramUpload.cnt.word[3];
            p[4] = p2VuProgramUpload.flush;
            p[5] = p2VuProgramUpload.mark;
            p[6] = p2VuProgramUploadNop;
            p[7] = p2VuProgramUpload.mpg.word;
            ref = p += 8;
            p += 4;
            ref[0] = p2VuProgramUpload.ref.word[0];
            ref[1] = p2VuProgramUpload.ref.word[1];
            ref[2] = p2VuProgramUpload.ref.word[2];
            ref[3] = p2VuProgramUpload.ref.word[3];
            code += n * 8;
        }
        p2DmaCurrentPacket[channel]->cursor = (unsigned int)p;
        if (p2DmaCurrentPacket[channel]->cursor >= p2DmaCurrentPacket[channel]->limit) {
            if (p2DisplayListMode != 0) {
                p2GrowDisplayList();
            } else {
                p2SubmitDmaPacket(channel);
            }
        }
        program->state |= P2_VU_PROGRAM_LOADED;
    }
    return 1;
}

int p2GetVuProgramAddress(int program) {
    return p2VuPrograms[program].address;
}

void p2AliasVuProgram(int program, int target) {
    p2VuPrograms[program].alias = &p2VuPrograms[target];
    p2VuPrograms[program].reserved = 0;
    p2VuPrograms[program].flags = p2VuPrograms[program].flags | P2_VU_PROGRAM_ALIAS;
}

/* Adds a program whose microcode runs from start to end, as the next entry of the table. */
int p2AddVuProgram(unsigned int flags, unsigned int start, unsigned int end) {
    int result = -1;
    if (p2VuProgramLast + 1 < P2_VU_PROGRAM_COUNT) {
        result = ++p2VuProgramLast;
        p2VuPrograms[p2VuProgramLast].code = start;
        p2VuPrograms[p2VuProgramLast].size = (end - start) >> 3;
        p2VuPrograms[p2VuProgramLast].state = 0;
        p2VuPrograms[p2VuProgramLast].index = p2VuProgramLast;
        p2VuPrograms[p2VuProgramLast].address = 0;
        p2VuPrograms[p2VuProgramLast].alias = 0;
        p2VuPrograms[p2VuProgramLast].reserved = 0;
        p2VuPrograms[p2VuProgramLast].key = 0;
        p2VuPrograms[p2VuProgramLast].listValue = 0;
        p2VuPrograms[p2VuProgramLast].flags = flags;
        p2VuPrograms[p2VuProgramLast].reservedWords[0] = 0;
        p2VuPrograms[p2VuProgramLast].reservedWords[2] = 0;
        p2VuPrograms[p2VuProgramLast].reservedWords[1] = 0;
        p2VuPrograms[p2VuProgramLast].name = 0;
    }
    return result;
}

/* Reads the program list: one line a program, eight fields separated by ';' (name, key, list
 * value, flags, three unused, and the program whose microcode it shares). A program's microcode
 * runs from the symbol vu1_entry_<name> to vu1_end_<name> (vu0_ for VU0 programs). The list read is
 * the one built in, whatever file `list` names. */
void p2ParseVuProgramList(const char *list) {
    int offset;
    int length;
    int count;
    int i;
    int shared;
    int program;
    char *sharedName;
    char *baseName;
    char **sharedField;
    unsigned int entry;
    int listValue;
    unsigned int flags;
    long long key;
    char text[256];
    char *fields[8];
    char entryName[256];
    char endName[256];

    for (offset = 0; offset < P2_VU_PROGRAM_LIST_LENGTH; offset += length + 1) {
        if (sscanf(p2VuProgramList + offset, "%s", text) == 0) {
            break;
        }
        length = strlen(text);
        fields[0] = text;
        count = 1;
        for (i = 0; i <= length; i++) {
            if (text[i] == ';') {
                text[i] = 0;
                fields[count++] = &text[i + 1];
            }
        }
        if (count != 8) {
            break;
        }
        sscanf(fields[1], "%ld", &key);
        sscanf(fields[2], "%d", &listValue);
        sscanf(fields[3], "%d", &flags);
        shared = -1;
        sharedField = &fields[7];
        if (strlen(*sharedField) != 0) {
            sharedName = *sharedField;
            if ((shared = p2FindVuProgram(sharedName)) == -1) {
                if (flags & P2_VU_PROGRAM_VU1) {
                    strcpy(entryName, "vu1_entry_");
                    strcpy(endName, "vu1_end_");
                } else {
                    strcpy(entryName, "vu0_entry_");
                    strcpy(endName, "vu0_end_");
                }
                baseName = *sharedField;
                strcat(entryName, baseName);
                strcat(endName, baseName);
                entry = p2FindVu1Symbol(entryName);
                shared = p2AddVuProgram(flags & P2_VU_PROGRAM_VU1, entry, p2FindVu1Symbol(endName));
                p2SetVuProgramName(shared, sharedName);
            }
        }
        if (flags & P2_VU_PROGRAM_VU1) {
            strcpy(entryName, "vu1_entry_");
            strcpy(endName, "vu1_end_");
        } else {
            strcpy(entryName, "vu0_entry_");
            strcpy(endName, "vu0_end_");
        }
        strcat(entryName, fields[0]);
        strcat(endName, fields[0]);
        entry = p2FindVu1Symbol(entryName);
        program = p2AddVuProgram(flags & P2_VU_PROGRAM_VU1, entry, p2FindVu1Symbol(endName));
        p2SetVuProgramName(program, fields[0]);
        p2SetVuProgram(program, key, listValue, flags);
        if (shared >= 0) {
            p2AliasVuProgram(program, shared);
        }
        if (flags & P2_VU_PROGRAM_RESIDENT) {
            p2LoadVuProgram(program);
            strcmp(fields[0], "EXECUTE_PATH");      /* the result is not used */
        }
    }
}

void p2SetVuProgramName(int program, const char *name) {
    char *copy;

    p2VuPrograms[program].name = (char *)Memory_AllocateAligned16(strlen(name) + 1, P2_HEAP_VU);
    copy = p2VuPrograms[program].name;
    if (copy != 0) {
        strcpy(copy, name);
    }
}

char *p2GetVuProgramName(int program) {
    if (program != -1) return p2VuPrograms[program].name;
    return 0;
}

void p2SetVuProgram(int program, long long key, int listValue, unsigned int flags) {
    p2VuPrograms[program].key = key;
    p2VuPrograms[program].listValue = listValue;
    p2VuPrograms[program].flags = flags;
}

int p2IsVuProgramLoaded(int program) {
    return p2VuPrograms[program].state & P2_VU_PROGRAM_LOADED;
}

int p2FindVuProgram(const char *name) {
    int i;
    int found;

    found = -1;
    for (i = 0; p2VuProgramLast >= i; i++) {
        if (strcmp(p2VuPrograms[i].name, name) == 0) {
            found = i;
            break;
        }
    }
    return found;
}

/* Lists the variants of a program by their slot, returning how many there are. */
int p2FindVuProgramVariants(long long key, int *variants, int bit) {
    int i;
    int count = 0;

    for (i = 0; p2VuProgramLast >= i; i++) {
        p2VuProgram *program = &p2VuPrograms[i];
        if (key == program->key) {
            variants[(program->flags & 0xFFFF0000) >> 16] = i;
            count++;
        }
    }
    return count;
}

/* The first program from first on whose key has bitCount bits set in its low word. */
int p2FindVuProgramByBitCount(int bitCount, int first) {
    int bits;
    long long key;
    unsigned int bit;
    int found;

    found = 0;
    for (; first <= p2VuProgramLast; first++) {
        bits = 0;
        bit = 0;
        key = p2VuPrograms[first].key;
        do {
            if (key & 1) {
                bits += 1;
            }
            bit += 1;
            key = key >> 1;
        } while (bit < 32U);
        if (bits == bitCount) {
            found = first; break;
        }
    }
    return found;
}

void p2FreeVuProgramNames(void) {
    int i;
    char **name;

    for (i = 0; i <= p2VuProgramLast; i++) {
        name = &p2VuPrograms[i].name;
        if (*name != 0) {
            Memory_FreeToSelector(*name, P2_HEAP_VU);
            *name = 0;
        }
    }
}

void p2SetComponentLayout(int component, int isSigned, int integerBits, int fractionBits) {
    p2ComponentLayouts[component].isSigned = isSigned;
    p2ComponentLayouts[component].fractionBits = fractionBits;
    p2ComponentLayouts[component].integerBits = integerBits;
}

/* Whether a component is fixed point, and the float bits of 2^(23 - fractionBits). */
int p2GetComponentFixedScale(int component, int *scale) {
    p2ComponentLayout *layout;
    int fixed;

    layout = &p2ComponentLayouts[component];
    fixed = layout->isSigned + layout->integerBits;
    *scale = (0x96 - layout->fractionBits) << 0x17;
    return fixed != 0;
}

void p2GetComponentScale(int component, int *scale) {
    p2ComponentLayout *layout;
    int isSigned;
    int fractionBits;
    int integerBits;
    int bytes;
    int bias;
    layout = &p2ComponentLayouts[component];
    integerBits = layout->integerBits;
    isSigned = layout->isSigned;
    fractionBits = layout->fractionBits;
    bytes = (fractionBits + (isSigned + integerBits)) / 8;
    if (bytes != 0) {
        if (isSigned != 0) {
            bias = 1 << integerBits;
        } else {
            bias = 0;
        }
        *scale = (1 << (0x17 - fractionBits)) + bias;
        return;
    }
    *scale = 0;
}

/* The bytes one vertex's component takes in the vertex data. */
int p2GetComponentSize(int component) {
    p2ComponentLayout *layout = &p2ComponentLayouts[component];
    int bits = layout->fractionBits + (layout->isSigned + layout->integerBits);
    int bytes = bits / 8;
    switch (component) {
    case P2_COMPONENT_POSITION: case P2_COMPONENT_NORMAL:
        if (bytes == 0) return 12;
        return bytes * 3;
    case P2_COMPONENT_TEXCOORD:
        if (bytes == 0) return 8;
        return bytes * 2;
    case P2_COMPONENT_BLEND_WEIGHT:
        if (bytes == 0) return p2BlendWeightCount * 4;
        bytes = bytes * p2BlendWeightCount;
    case P2_COMPONENT_SPRITE_SIZE:
        break;
    }
    return bytes;
}

/* Sends the scales of the fixed-point components the current format uses to VU1. */
void p2UploadComponentScales(void) {
    int scale[P2_COMPONENT_COUNT];
    unsigned int *p = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2GetComponentScale(P2_COMPONENT_POSITION, &scale[0]);
    p2GetComponentScale(P2_COMPONENT_NORMAL, &scale[1]);
    p2GetComponentScale(P2_COMPONENT_TEXCOORD, &scale[2]);
    p2GetComponentScale(P2_COMPONENT_BLEND_WEIGHT, &scale[3]);
    p2GetComponentScale(P2_COMPONENT_SPRITE_SIZE, &scale[4]);
    if (!(p2VertexFormat & (P2_FORMAT_RECORDING | P2_FORMAT_NORMALS))) scale[1] = 0;
    if (!(p2VertexFormat & (P2_FORMAT_RECORDING | P2_FORMAT_TEXCOORDS))) scale[2] = 0;
    if (!(p2VertexFormat & (P2_FORMAT_RECORDING | P2_FORMAT_BLEND_WEIGHTS))) scale[3] = 0;
    if (!(p2VertexFormat & (P2_FORMAT_RECORDING | P2_FORMAT_SPRITE_SIZE))) scale[4] = 0;
    p[0] = p2ComponentScaleUpload.tag.word[0];
    p[1] = p2ComponentScaleUpload.tag.word[1];
    p[2] = p2ComponentScaleUpload.tag.word[2];
    p[3] = p2ComponentScaleUpload.tag.word[3];
    p2ComponentScaleUpload.unpack.field.immediate = 30;
    p2ComponentScaleUpload.unpack.field.num = 1;
    p2ComponentScaleUpload.unpack.field.command = 0x6C;
    p[4] = p2ComponentScaleUpload.flush;
    p[5] = p2ComponentScaleUploadNop;
    p[6] = p2ComponentScaleUploadNop;
    p[7] = p2ComponentScaleUpload.unpack.word;
    ((float *)p)[8] = (float)scale[0];
    if (p2ComponentLayouts[P2_COMPONENT_NORMAL].integerBits + p2ComponentLayouts[P2_COMPONENT_NORMAL].fractionBits != 0)
        ((float *)p)[9] = (float)scale[1];
    else
        ((float *)p)[9] = (float)scale[4];
    ((float *)p)[10] = (float)scale[2];
    ((float *)p)[11] = (float)scale[3];
    p2DmaCurrentPacket[P2_DMA_VIF1]->cursor = (unsigned int)(p + 12);
    p2EndVif1Write();
}

void p2ArmBreakpoint(void);

asm void p2DebugBreak(void) {
    .set noreorder
    addiu   sp, sp, -16
    sd      ra, 0(sp)
    sync.p
    mfbpc   a0
    bgez    a0, set_breakpoint
    nop
    nop
    ori     a1, zero, 0
    dsll    a1, a1, 16
    dsll    a1, a1, 16
    ori     a1, a1, 0x8000
    dsll    a1, a1, 16
    xor     a0, a1, a0
    mtbpc   a0
    sync.p
set_breakpoint:
    jal     p2ArmBreakpoint
    nop
}

asm void p2ArmBreakpoint(void) {
    .set noreorder
    addiu   a0, ra, 92
    mtiab   a0
    ori     a1, zero, 0
    dsll    a1, a1, 16
    dsll    a1, a1, 16
    ori     a1, a1, 0xffff
    dsll    a1, a1, 16
    ori     a1, a1, 0xfff0
    mtiabm  a1
    nop
    mfbpc   a0
    lui     at, 0xf87d
    ori     a1, at, 0xfffe
    and     a0, a0, a1
    ori     a2, zero, 0
    dsll    a2, a2, 16
    dsll    a2, a2, 16
    ori     a2, a2, 0x8412
    dsll    a2, a2, 16
    ori     a2, a2, 0x8000
    or      a1, a0, a2
    mtbpc   a1
    sync.p
    nop
    nop
    nop
    nop
    ld      ra, 0(sp)
    jr      ra
    addiu   sp, sp, 16
}

void p2SetFrameMode(int on) {
    int value;

    value = on != 0;
    p2RequestedFrameMode = value;
    p2Display.frameMode = value;
}

void p2SetDisplayFrameCount(int count) {
    int frames;
    switch (count) {
    case 1:
    case 2:
        p2DisplayFrameCount = count;
        break;
    default:
        printf("p2SetDisplayFrameCount: invalid frame count, %d\n", count);
        break;
    }
    frames = p2DisplayFrameCount;
    p2Display.frameCount = frames;
}

void p2SetDisplayFlag(int flag, int on) {
    if (flag == P2_DISPLAY_32_BACK_16_FRONT) { if (on != 0) { p2DisplayFlags |= P2_DISPLAY_32_BACK_16_FRONT; } else { p2DisplayFlags &= ~P2_DISPLAY_32_BACK_16_FRONT; } } else if (flag == P2_DISPLAY_ANTIALIAS) { if (on != 0) { p2DisplayFlags |= P2_DISPLAY_ANTIALIAS; } else { p2DisplayFlags &= ~P2_DISPLAY_ANTIALIAS; } }
}

int p2GetDisplayFlags(void) {
    return p2DisplayFlags;
}

/* The size of the buffer drawn into, and the pixel formats of the frame and depth buffers. */
void p2GetDisplaySize(int *width, int *height, int *framePsm, int *depthPsm) {
    short w;
    short h;
    int antialias;

    antialias = (p2GetDisplayFlags() & P2_DISPLAY_ANTIALIAS) != 0;
    if (antialias != 0) {
        w = p2Display.antialiasWidth;
    } else {
        w = p2Display.width;
    }
    *width = w;
    if (antialias != 0) {
        h = p2Display.antialiasHeight;
    } else {
        h = p2Display.height;
    }
    *height = h;
    if ((p2Display.frameMode == 0) && (p2Display.interlaced > 0)) {
        *height *= 2;
    }
    if (framePsm != 0) {
        *framePsm = p2CurrentGsRegisters->frame[0].field.psm;
    }
    if (depthPsm != 0) {
        *depthPsm = p2CurrentGsRegisters->zbuf[0].field.psm;
    }
}

void p2GetTextureBase(int *base) {
    *base = p2Display.textureBase;
}

/* Turns colour channels' writes off (a channel argument of 0 masks it) for the current
 * program's frame buffer. */
void p2SetColourMask(int r, int g, int b, int a) {
    int mask;
    long long dirty;
    p2GsRegisterSet *gs;
    int psm;

    if (p2CurrentProgram == 0) {
        psm = p2CurrentGsRegisters->frame[0].field.psm;
        switch (psm) {
        case P2_PSM_CT32:
        case P2_PSM_CT24:
            mask = ((!a) ? 0xFF000000 : 0) | (((!b) ? 0xFF0000 : 0) | (((!r) ? 0xFF : 0) | ((!g) ? 0xFF00 : 0)));
            p2CurrentGsRegisters->frame[0].field.fbmsk = mask;
            break;
        case P2_PSM_CT16S:
        case P2_PSM_CT16:
            mask = ((!a) ? 0x80000000 : 0) | (((!b) ? 0xF80000 : 0) | (((!r) ? 0xF8 : 0) | ((!g) ? 0xF800 : 0)));
            p2CurrentGsRegisters->frame[0].field.fbmsk = mask;
            break;
        }
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        p2GsDirtyRegisters |= P2_GS_BIT(P2_GS_FRAME_1);
        if (p2ExtraPassCount != 0) {
            p2CurrentGsRegisters->frame[1].field.fbmsk = p2CurrentGsRegisters->frame[0].field.fbmsk;
            p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
            dirty = p2GsDirtyRegisters | P2_GS_BIT(P2_GS_FRAME_2);
            p2GsDirtyRegisters = dirty;
        }
    } else {
        gs = p2CurrentGsRegisters;
        psm = gs->frame[1].field.psm;
        switch (psm) {
        case P2_PSM_CT32:
        case P2_PSM_CT24:
            mask = ((!a) ? 0xFF000000 : 0) | (((!b) ? 0xFF0000 : 0) | (((!r) ? 0xFF : 0) | ((!g) ? 0xFF00 : 0)));
            gs->frame[1].field.fbmsk = mask;
            break;
        case P2_PSM_CT16:
        case P2_PSM_CT16S:
            mask = ((!a) ? 0x80000000 : 0) | (((!b) ? 0xF80000 : 0) | (((!r) ? 0x1F : 0) | ((!g) ? 0xF800 : 0)));
            gs->frame[1].field.fbmsk = mask;
            break;
        }
        p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
        dirty = p2GsDirtyRegisters | P2_GS_BIT(P2_GS_FRAME_2);
        p2GsDirtyRegisters = dirty;
    }
}

void p2EnableWatchdog(int on) {
    p2WatchdogEnabled = on;
}

/* Takes down what opening the display set up: the handlers, the watchdog thread, the VU
 * program names, the DMA channels and the pools. */
void p2CloseDisplay(void) {
    p2WaitFinishSequence(p2NewFinishSequence(1));
    p2DirtyFlags = P2_DIRTY_ALL;
    p2UnloadVuPrograms(1);
    p2InvalidateStateCache();
    if (p2FirstOpen == 0) {
        printf("Alchemy display closed\n");
        p2DisplayClosing = 1;
        if (DisableDmac(P2_DMA_VIF1) == 0) {
            printf(" VIF1 already disabled\n");
        }
        if (DisableDmac(P2_DMA_VIF0) == 0) {
            printf(" VIF0 already disabled\n");
        }
        if (DisableDmac(P2_DMA_GIF) == 0) {
            printf(" GIF already disabled\n");
        }
        if (RemoveDmacHandler(P2_DMA_VIF1, p2DmaHandlerIds[P2_DMA_VIF1]) == -1) {
            printf("Error removing VIF1 dmac handler\n");
        }
        if ((p2DmaHandlerIds[P2_DMA_VIF0] != -1) && (RemoveDmacHandler(P2_DMA_VIF0, p2DmaHandlerIds[P2_DMA_VIF0]) == -1)) {
            printf("Error removing VIF0 dmac handler\n");
        }
        if (RemoveDmacHandler(P2_DMA_GIF, p2DmaHandlerIds[P2_DMA_GIF]) == -1) {
            printf("Error removing GIF dmac handler\n");
        }
        p2ShutdownTimer();
        DisableIntc(P2_INTC_GS);
        RemoveIntcHandler(P2_INTC_GS, p2GsIntcHandlerId);
        if (p2VblankStartIntcHandlerId != -1) {
            DisableIntc(P2_INTC_VBLANK_START);
            RemoveIntcHandler(P2_INTC_VBLANK_START, p2VblankStartIntcHandlerId);
        }
        if (p2Vif1IntcHandlerId != -1) {
            DisableIntc(P2_INTC_VIF1);
            RemoveIntcHandler(P2_INTC_VIF1, p2Vif1IntcHandlerId);
        }
        TerminateThread(p2WatchdogThread);
        DeleteThread(p2WatchdogThread);
        p2FreeVuProgramNames();
        p2FreeVariantTables();
        p2ShutdownDmaChannels();
        p2FreePool(P2_POOL_IMAGE, 0);
        p2FreePool(P2_POOL_FINISH, 0);
        p2FreePool(P2_POOL_TEXTURE, 0);
        p2FreePool(P2_POOL_DMA_PREDICATE, 0);
        p2FreePool(P2_POOL_DMA_COMPLETION, 0);
        p2FreePool(P2_POOL_STATE_CACHE, 0);
        p2FreePool(P2_POOL_DISPLAY_LIST, 0);
        p2FreePool(P2_POOL_DMA_BUFFER_VIF0, 0);
        p2FreePool(P2_POOL_DMA_BUFFER_VIF1, 0);
        p2FreePool(P2_POOL_DMA_BUFFER_GIF, 0);
        p2FreePool(P2_POOL_DMA_BUFFER_VIF0_SIZE, 0);
        p2FreePool(P2_POOL_DMA_BUFFER_VIF1_SIZE, 0);
        p2FreePool(P2_POOL_DMA_BUFFER_GIF_SIZE, 0);
    }
}

void p2FreeDisplayListBlock(p2DisplayList *list) {
    list->next = p2DisplayListPool;
    list->previous = 0;
    p2DisplayListPool = list;
}

p2DisplayList *p2AllocDisplayList(void) {
    p2DisplayList *list;
    if (p2DisplayListPool == 0) {
        p2GrowPool(P2_POOL_DISPLAY_LIST, &p2DisplayListPool);
    }
    list = p2DisplayListPool;
    p2DisplayListPool = list->next;
    list->sequence = 0;
    list->previous = 0;
    list->ownsData = 1;
    list->fixedPoint = 0;
    return list;
}

void p2InitDisplayListPool(void) {
    p2DisplayListPool = 0;
    p2GrowPool(P2_POOL_DISPLAY_LIST, &p2DisplayListPool);
}

/* Starts recording: the VIF1 data of the draws that follow goes into the list's blocks instead
 * of the current VIF1 packet. Returns -1 while a list is already being recorded. */
p2DisplayList *p2BeginDisplayList(int mode) {
    p2DisplayList *list;

    if (p2DisplayListMode != 0) {
        return (p2DisplayList *)-1;
    }
    if ((p2ProgramFlags[p2CurrentProgram] >> P2_CAP_VERTEX_BLEND) & 1) {
        p2VertexFormat = P2_FORMAT_RECORDING | P2_FORMAT_BLEND;
        if (1 < p2BlendWeightCount) {
            p2VertexFormat = p2VertexFormat | P2_FORMAT_BLEND_WEIGHTS;
        }
    } else {
        p2VertexFormat = P2_FORMAT_RECORDING;
    }
    p2DisplayListMode = mode;
    p2DrawPipeline = 2;
    list = p2AllocDisplayList();
    p2RecordingBlock = list;
    p2RecordingList = list;
    list->next = 0;
    list->vertexCount = p2VertexCount;
    list->primitiveCount = p2PrimitiveCount;
    memset(&p2DisplayListPacket, 0, sizeof(p2DmaPacket));
    p2DisplayListPacket.chain = (unsigned int)Memory_AllocateAligned16(P2_DISPLAY_LIST_BLOCK_SIZE, P2_HEAP_DISPLAY_LIST);
    p2DisplayListPacket.cursor = p2DisplayListPacket.chain;
    p2DisplayListPacket.end = p2DisplayListPacket.chain + P2_DISPLAY_LIST_BLOCK_SIZE - 16;
    p2SavedVif1Packet = p2DmaCurrentPacket[P2_DMA_VIF1];
    p2DmaCurrentPacket[P2_DMA_VIF1] = &p2DisplayListPacket;
    p2DisplayListPacket.limit = p2DisplayListPacket.end - P2_DISPLAY_LIST_RESERVE;
    p2DisplayListPacket.f44 = p2DisplayListPacket.limit;
    list->data = p2DisplayListPacket.chain;
    return list;
}

/* Ends recording: closes the list with a DMA return tag, notes what it draws, and shrinks the
 * last block to its contents. */
void p2EndDisplayList(void) {
    int fixedPoint = p2ProgramFlags[p2CurrentProgram] >> P2_CAP_FIXED_POINT & 1;
    if (p2DisplayListMode != 0) {
        p2DisplayList *list = p2RecordingList;
        p2DisplayList *block;
        unsigned int *p;
        char *data;
        int size;
        list->primitive = p2CurrentPrimitive;
        list->constantColour = p2ConstantColour;
        list->vertexCount = p2VertexCount - list->vertexCount;
        list->primitiveCount = p2PrimitiveCount - list->primitiveCount;
        if (p2VertexFormat & P2_FORMAT_BLEND) {
            list->blendWeightCount = p2BlendWeightCount;
            list->blendMatrixCount = p2BlendMatrixCount;
        } else {
            list->blendWeightCount = 0;
            list->blendMatrixCount = 0;
        }
        list->fixedPoint = fixedPoint;
        list->format = p2VertexFormat;
        p2DrawPipeline = 0;
        p2VertexFormat &= ~P2_FORMAT_RECORDING;
        p2DirtyFlags |= 0x90;
        p = (unsigned int *)p2DisplayListPacket.cursor;
        p[0] = p2DisplayListReturnTag.word[0];
        p[1] = p2DisplayListReturnTag.word[1];
        p[2] = p2DisplayListReturnTag.word[2];
        p[3] = p2DisplayListReturnTag.word[3];
        block = p2RecordingBlock;
        block->end = (unsigned int)(p + 4);
        p2DisplayListMode = 0;
        p2DmaCurrentPacket[P2_DMA_VIF1] = p2SavedVif1Packet;
        size = block->end - block->data;
        data = Memory_ReallocateAligned16((void *)block->data, size, P2_HEAP_DISPLAY_LIST);
        if ((unsigned int)data != block->data && block->previous) {
            ((p2DmaChainTag *)(block->previous->end - 16))->field.addr = (unsigned int)data;
        }
        block->data = (unsigned int)data;
        block->end = (unsigned int)(data + size);
    }
}

/* Chains a fresh block to the list being recorded once the current one is full: the old block
 * ends with a DMA next tag that points at the new one. */
void p2GrowDisplayList(void) {
    p2DisplayList *previous;
    unsigned int *p;
    p2DisplayList *block;

    previous = p2RecordingBlock;
    p2RecordingBlock = p2AllocDisplayList();
    block = p2RecordingBlock;
    block->next = 0;
    block->previous = previous;
    block->sequence = 0;
    previous->next = block;
    p = (unsigned int *)p2DisplayListPacket.cursor;
    memset(&p2DisplayListPacket, 0, sizeof(p2DmaPacket));
    p2DisplayListPacket.chain = (unsigned int)Memory_AllocateAligned16(P2_DISPLAY_LIST_BLOCK_SIZE, P2_HEAP_DISPLAY_LIST);
    p2DisplayListPacket.cursor = p2DisplayListPacket.chain;
    p2DisplayListPacket.end = p2DisplayListPacket.chain + P2_DISPLAY_LIST_BLOCK_SIZE - 16;
    p2DisplayListPacket.limit = p2DisplayListPacket.end - P2_DISPLAY_LIST_RESERVE;
    p2DisplayListPacket.f44 = p2DisplayListPacket.limit;
    block->data = p2DisplayListPacket.chain;
    p2DisplayListNextTag.field.addr = p2DisplayListPacket.chain;
    p[0] = p2DisplayListNextTag.word[0];
    p[1] = p2DisplayListNextTag.word[1];
    p[2] = p2DisplayListNextTag.word[2];
    p[3] = p2DisplayListNextTag.word[3];
    previous->end = (unsigned int)(p + 4);
}

int p2GetDisplayListBlendWeightCount(p2DisplayList *list) {
    return list->blendWeightCount;
}

int p2GetDisplayListBlendMatrixCount(p2DisplayList *list) {
    return list->blendMatrixCount;
}

/* Fills in the texture registers a display list left open: each patch is an A+D pair marked
 * with the program whose current TEX0 it takes. */
int p2PatchDisplayListTextures(p2DisplayList *list) {
    int patched = 0;
    unsigned int *p;
    p2GsRegisterSet *gs;
    int program;
    int set;
    do {
        for (p = (unsigned int *)list->data; p < (unsigned int *)list->end; p++) {
            if (p[0] == p2TexturePatchMarker && p[2] == P2_DISPLAY_LIST_PATCH_KEY) {
                program = p[1];
                if (program == p[3] && program < P2_PROGRAM_COUNT) {
                    if (program > 1) {
                        set = program - 1;
                    } else {
                        set = 0;
                    }
                    gs = &p2GsRegisterSets[set];
                    if (p[12] == P2_GS_REG_TEX0_2) {
                        p[10] = gs->tex0[1].half[0];
                        p[11] = gs->tex0[1].half[1];
                    } else {
                        p[10] = gs->tex0[0].half[0];
                        p[11] = gs->tex0[0].half[1];
                    }
                    patched = 1;
                }
            }
        }
        list = list->next;
    } while (list != 0);
    return patched;
}

void p2FreeDisplayList(p2DisplayList *list) {
    p2DisplayList *next;

    next = list->next;
    if (next != 0) {
        p2FreeDisplayList(next);
    }
    Memory_FreeToSelector((void *)list->data, P2_HEAP_DISPLAY_LIST);
    p2FreeDisplayListBlock(list);
}

/* Waits until the last packet that called the list has been sent, then frees it if it owns its
 * blocks. */
void p2ReleaseDisplayList(p2DisplayList *list) {
    p2WaitDmaSequence(P2_DMA_VIF1, list->sequence);
    if (list->ownsData) {
        p2FreeDisplayList(list);
    }
}

/* The bytes the list's data takes once its blocks are joined (without the chaining tags). */
int p2GetDisplayListSize(p2DisplayList *list) {
    int size = list->end - list->data;
    while ((list = list->next) != 0) {
        size -= 16;
        size += list->end - list->data;
    }
    return size;
}

unsigned int p2GetDisplayListData(p2DisplayList *list) {
    return list->data;
}

/* Joins the list's blocks into dest, writing each block over the chaining tag of the one
 * before; returns the bytes written. */
int p2CopyDisplayListData(p2DisplayList *list, char *dest) {
    p2DisplayList *block;
    int size;
    int blockSize;
    unsigned int data;
    block = list;
    size = block->end - (data = block->data);
    memcpy(dest, (void *)data, size);
    dest += size;
    while ((block = block->next) != 0) {
        dest -= 0x10;
        size -= 0x10;
        blockSize = block->end - (data = block->data);
        memcpy(dest, (void *)data, blockSize);
        dest += blockSize;
        size += blockSize;
    }
    return size;
}

p2DisplayList *p2CopyDisplayList(p2DisplayList *list) {
    p2DisplayList *copy;

    copy = (p2DisplayList *)Memory_AllocateAligned16(sizeof(p2DisplayList), P2_HEAP_DISPLAY_LIST);
    memcpy(copy, list, sizeof(p2DisplayList));
    return copy;
}

/* Points a copied list at data joined elsewhere: one block, called afresh, not owning it. */
p2DisplayList *p2RebaseDisplayList(unsigned int data, p2DisplayList *list) {
    int size = list->end - list->data;
    list->sequence = 0;
    list->memory = 0;
    list->data = data;
    list->end = data + size;
    list->next = 0;
    list->previous = 0;
    list->ownsData = 0;
    return list;
}
#pragma pop
