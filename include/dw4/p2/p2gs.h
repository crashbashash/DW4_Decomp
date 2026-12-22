#ifndef DW4_P2_P2GS_H
#define DW4_P2_P2GS_H

/* The renderer's counters as p2GetStatistics copies them out, most as running totals: the caller
 * takes the difference of two copies. */
typedef struct p2Statistics {
    long long vertices;
    long long primitives;
    long long textureBinds;
    long long textureMemoryUsed;
    long long textureMemoryFree;
    long long framesTimed;
    long long vsyncs;
    long long stateSends;
    long long functionTablesSent;
    long long lightingFunctionsSent;
    long long lightsSent;
    long long gifTagsSent;
    long long vertexFormatsSent;
    long long blendMatricesSent;
    long long gsRegistersSent;
    long long vuBufferLayoutsSent;
    long long passSetupsSent;
    long long lightingSwitches;
    long long materialSets;
    long long lightingModeSets;
    long long lightSets;
    long long lightSwitches;
    long long colourModeChanges;
    long long primitiveChanges;
    long long capabilityChanges;
    long long vif1InterruptCount;
    long long gifInterruptCount;
    long long vif1DmaCount;
    long long vif1PartialPackets;
    long long vif1DmaQuadwords;
    long long vif1DmaTime;
    long long gifDmaCount;
    long long gifPartialPackets;
    long long gifDmaQuadwords;
    long long gifDmaTime;
    long long dmaOverlapTime;
    long long frameTimeTotal;
    long long frameTimeMin;
    long long frameTimeMax;
    long long unusedWaitTime0;          /* the unused slots count in IG_GFX_STATISTIC_WAIT_TIME; nothing writes them */
    long long unusedWaitTime1;
    long long unusedWaitTime2;
    long long dmaWaitTime;
    long long swapWaitTime;
    long long finishWaitTime;
    long long unusedWaitTime3;
    long long sleepTime;
    long long unused;                   /* p2GetStatistics leaves it */
    long long displayListVertices;
    long long displayListPrimitives;
    long long fastPathVertices;
    long long fastLitPathVertices;
    long long litPathVertices;
    long long vu1BlendVertices;
    long long vu0BlendVertices;
    long long vu1MultiPassVertices;
    long long indexedVertices;
} p2Statistics;

/* The GS privileged registers p2readGSPrivRegister and p2writeGSPrivRegister take. */
enum GsPrivRegister {
    GSPRIV_PMODE = 0x0,
    GSPRIV_SMODE2 = 0x2,
    GSPRIV_DISPFB1 = 0x7,
    GSPRIV_DISPLAY1 = 0x8,
    GSPRIV_DISPFB2 = 0x9,
    GSPRIV_DISPLAY2 = 0xA,
    GSPRIV_EXTBUF = 0xB,
    GSPRIV_EXTDATA = 0xC,
    GSPRIV_EXTWRITE = 0xD,
    GSPRIV_BGCOLOR = 0xE,
    GSPRIV_CSR = 0x40,
    GSPRIV_IMR = 0x41,
    GSPRIV_BUSDIR = 0x44,
    GSPRIV_SIGLBLID = 0x48
};

/* The images of the GS privileged registers, which p2writeGSPrivRegister writes out. */
typedef union p2GsPmodeImage {
    long long word;
    struct {
        unsigned long long en1 : 1;     /* read circuits 1 and 2 on */
        unsigned long long en2 : 1;
        unsigned long long crtmd : 3;
        unsigned long long mmod : 1;    /* blend by alp, not by circuit 1's alpha */
        unsigned long long amod : 1;
        unsigned long long slbg : 1;    /* blend with the background colour, not circuit 2 */
        unsigned long long alp : 8;
    } field;
} p2GsPmodeImage;

typedef union p2GsSmode2Image {
    long long word;
    struct {
        unsigned long long interlaced : 1;
        unsigned long long ffmd : 1;    /* each field shows the whole buffer, not every other line */
        unsigned long long dpms : 2;
    } field;
} p2GsSmode2Image;

/* DISPFB: the frame buffer a read circuit shows. */
typedef union p2GsDispfbImage {
    long long word;
    struct {
        unsigned long long fbp : 9;
        unsigned long long fbw : 6;
        unsigned long long psm : 5;
        unsigned long long : 12;
        unsigned long long dbx : 11;
        unsigned long long dby : 11;
    } field;
} p2GsDispfbImage;

/* DISPLAY: where on the screen a read circuit shows it, magnified magh + 1 and magv + 1 times. */
typedef union p2GsDisplayImage {
    long long word;
    struct {
        unsigned long long dx : 12;
        unsigned long long dy : 11;
        unsigned long long magh : 4;
        unsigned long long magv : 2;
        unsigned long long : 3;
        unsigned long long dw : 12;
        unsigned long long dh : 11;
    } field;
} p2GsDisplayImage;

typedef union p2GsBgcolorImage {
    long long word;
    struct {
        unsigned char r;
        unsigned char g;
        unsigned char b;
    } field;
} p2GsBgcolorImage;

/* CSR: writing 1 to an event bit clears the event. */
typedef union p2GsCsrImage {
    long long word;
    struct {
        unsigned long long signal : 1;
        unsigned long long finish : 1;
        unsigned long long hsint : 1;
        unsigned long long vsint : 1;
        unsigned long long edwint : 1;
    } field;
} p2GsCsrImage;

/* The same event bits, and FIELD, which is set while the odd field is shown. */
enum {
    P2_GS_CSR_SIGNAL = 0x1,
    P2_GS_CSR_FINISH = 0x2,
    P2_GS_CSR_VSINT = 0x8,
    P2_GS_CSR_FIELD = 0x2000
};

/* IMR: a set bit masks the event's interrupt. */
typedef union p2GsImrImage {
    long long word;
    struct {
        unsigned long long : 8;
        unsigned long long sigmsk : 1;
        unsigned long long finishmsk : 1;
        unsigned long long hsmsk : 1;
        unsigned long long vsmsk : 1;
        unsigned long long edwmsk : 1;
    } field;
} p2GsImrImage;

enum {
    P2_GS_IMR_SIGMSK = 0x100,
    P2_GS_IMR_FINISHMSK = 0x200,
    P2_GS_IMR_VSMSK = 0x800
};

#ifdef __cplusplus
extern "C" {
#endif

/* The VU1 program that GS register uploads, the finish marker and program restarts run. */
extern int p2GsRegisterProgram;
/* How polygons are drawn (p2PolygonMode). */
enum {
    P2_POLYGON_POINTS,
    P2_POLYGON_LINES,                   /* as line strips */
    P2_POLYGON_FILL
};
extern int p2PolygonMode;

/* The lights that are switched on, and how many of them are point or spot lights. */
int p2GetActiveLightCount(void);
int p2GetActivePointLightCount(void);

extern p2GsBgcolorImage p2GsBgcolor;
extern long long p2GsBusdir;            /* 0: host to GS, 1: GS to host */
extern p2GsCsrImage p2GsCsr;
extern p2GsDispfbImage p2GsDispfb1;
extern p2GsDispfbImage p2GsDispfb2;
extern p2GsDisplayImage p2GsDisplay1;
extern p2GsDisplayImage p2GsDisplay2;
extern p2GsImrImage p2GsImr;
extern p2GsPmodeImage p2GsPmode;
extern p2GsSmode2Image p2GsSmode2;

void p2InitGs(void);
void p2InitGsSiglblid(void);
void p2FlushGsRegisters(void);
void p2InitGsInterrupt(void);
void p2InitGsRegisterAddresses(void);
void p2SendGsRegister(int registerIndex);
void p2SetColour(unsigned int colour);
long long p2readGSPrivRegister(int registerIndex);
void p2writeGSPrivRegister(int registerIndex);
void p2UploadGsRegisters(int count, int *registers);
/* The same upload through the GIF channel. */
void p2UploadGsRegistersGif(int count, int *registers, int flush);
/* Appends a DMA call of the chain at `chain` to the GIF packet. */
void p2CallGifChain(void *chain, int unused, int flush);
/* Append the VU1 program runs that end a VIF1 packet: the GS finish marker and a program restart. */
void p2AppendGsFinish(void);
void p2AppendProgramRestart(void);
/* The finish function and DMA predicate that let a GIF transfer wait until the GS has drawn the VIF1
 * packets submitted before it. */
struct p2FinishFunc;
void p2RecordFinishedSequence(struct p2FinishFunc *finish, int arg);
int p2SequenceFinishedPredicate(long long sequence);
void p2SetSpriteSizeMode(int mode);
int p2GetSpriteSizeMode(void);
/* Sends half a sprite's size to VU1 data memory. */
void p2SetSpriteHalfSize(float halfSize);

#ifdef __cplusplus
}
#endif

#endif
