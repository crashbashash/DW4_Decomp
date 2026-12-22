/* p2core.h - the p2 renderer's GS register images, display state and display lists.
 *
 * The renderer keeps one image of the GS drawing registers per render program set and marks
 * each register it changes in p2GsDirtyRegisters; the next draw sends the marked ones. Program 0
 * draws in GS context 1 and every other program in context 2; with multipass rendering context 2
 * follows what program 0 sets. */
#ifndef DW4_P2_P2CORE_H
#define DW4_P2_P2CORE_H

#define P2_PROGRAM_COUNT 16
/* The colour scale that turns 255 into the GS's 128: 128 / 255 to eight places. */
#define P2_NEUTRAL_COLOUR_SCALE 0.50196078f

#define P2_VU_PROGRAM_COUNT 384

/* The GS registers of a register set, by index; bit n of p2GsDirtyRegisters marks register n. */
enum p2GsRegister {
    P2_GS_PRIM = 0,
    P2_GS_RGBAQ = 1,
    P2_GS_ST = 2,
    P2_GS_UV = 3,
    P2_GS_XYZF2 = 4,
    P2_GS_XYZ2 = 5,
    P2_GS_TEX0_1 = 6,
    P2_GS_TEX0_2 = 7,
    P2_GS_CLAMP_1 = 8,
    P2_GS_CLAMP_2 = 9,
    P2_GS_FOG = 10,
    P2_GS_XYZF3 = 11,
    P2_GS_XYZ3 = 12,                    /* a vertex that draws nothing */
    P2_GS_TEX1_1 = 13,
    P2_GS_TEX1_2 = 14,
    P2_GS_TEX2_1 = 15,
    P2_GS_TEX2_2 = 16,
    P2_GS_XYOFFSET_1 = 17,
    P2_GS_XYOFFSET_2 = 18,
    P2_GS_PRMODECONT = 19,
    P2_GS_PRMODE = 20,
    P2_GS_TEXCLUT = 21,
    P2_GS_SCANMSK = 22,
    P2_GS_MIPTBP1_1 = 23,
    P2_GS_MIPTBP1_2 = 24,
    P2_GS_MIPTBP2_1 = 25,
    P2_GS_MIPTBP2_2 = 26,
    P2_GS_TEXA = 27,
    P2_GS_FOGCOL = 28,
    P2_GS_TEXFLUSH = 30,
    P2_GS_SCISSOR_1 = 32,
    P2_GS_SCISSOR_2 = 33,
    P2_GS_ALPHA_1 = 34,
    P2_GS_ALPHA_2 = 35,
    P2_GS_DIMX = 36,
    P2_GS_DTHE = 37,
    P2_GS_COLCLAMP = 38,
    P2_GS_TEST_1 = 39,
    P2_GS_TEST_2 = 40,
    P2_GS_PABE = 41,
    P2_GS_FBA_1 = 42,
    P2_GS_FBA_2 = 43,
    P2_GS_FRAME_1 = 44,
    P2_GS_FRAME_2 = 45,
    P2_GS_ZBUF_1 = 46,
    P2_GS_ZBUF_2 = 47,
    P2_GS_BITBLTBUF = 48,
    P2_GS_TRXPOS = 49,
    P2_GS_TRXREG = 50,
    P2_GS_TRXDIR = 51,
    P2_GS_HWREG = 52,
    P2_GS_SIGNAL = 53,
    P2_GS_FINISH = 54,
    P2_GS_LABEL = 55,
    P2_GS_NOP = 56
};

/* The interrupt controller's causes the renderer installs handlers on. */
enum {
    P2_INTC_GS = 0,
    P2_INTC_VBLANK_START = 2,
    P2_INTC_VIF1 = 5,
    P2_INTC_TIMER0 = 9,
    P2_INTC_TIMER1 = 10,
    P2_INTC_CAUSES
};

/* The addresses of the same registers, as a packet names them beside their data. */
enum {
    P2_GS_REG_PRIM = 0x00,
    P2_GS_REG_RGBAQ = 0x01,
    P2_GS_REG_ST = 0x02,
    P2_GS_REG_UV = 0x03,
    P2_GS_REG_XYZF2 = 0x04,
    P2_GS_REG_XYZ2 = 0x05,
    P2_GS_REG_TEX0_1 = 0x06,
    P2_GS_REG_TEX0_2 = 0x07,
    P2_GS_REG_CLAMP_1 = 0x08,
    P2_GS_REG_CLAMP_2 = 0x09,
    P2_GS_REG_FOG = 0x0A,
    P2_GS_REG_XYZF3 = 0x0C,
    P2_GS_REG_XYZ3 = 0x0D,              /* a vertex that draws nothing */
    P2_GS_REG_TEX1_1 = 0x14,
    P2_GS_REG_TEX1_2 = 0x15,
    P2_GS_REG_TEX2_1 = 0x16,
    P2_GS_REG_TEX2_2 = 0x17,
    P2_GS_REG_XYOFFSET_1 = 0x18,
    P2_GS_REG_XYOFFSET_2 = 0x19,
    P2_GS_REG_PRMODECONT = 0x1A,
    P2_GS_REG_PRMODE = 0x1B,
    P2_GS_REG_TEXCLUT = 0x1C,
    P2_GS_REG_SCANMSK = 0x22,
    P2_GS_REG_MIPTBP1_1 = 0x34,
    P2_GS_REG_MIPTBP1_2 = 0x35,
    P2_GS_REG_MIPTBP2_1 = 0x36,
    P2_GS_REG_MIPTBP2_2 = 0x37,
    P2_GS_REG_TEXA = 0x3B,
    P2_GS_REG_FOGCOL = 0x3D,
    P2_GS_REG_TEXFLUSH = 0x3F,
    P2_GS_REG_SCISSOR_1 = 0x40,
    P2_GS_REG_SCISSOR_2 = 0x41,
    P2_GS_REG_ALPHA_1 = 0x42,
    P2_GS_REG_ALPHA_2 = 0x43,
    P2_GS_REG_DIMX = 0x44,
    P2_GS_REG_DTHE = 0x45,
    P2_GS_REG_COLCLAMP = 0x46,
    P2_GS_REG_TEST_1 = 0x47,
    P2_GS_REG_TEST_2 = 0x48,
    P2_GS_REG_PABE = 0x49,
    P2_GS_REG_FBA_1 = 0x4A,
    P2_GS_REG_FBA_2 = 0x4B,
    P2_GS_REG_FRAME_1 = 0x4C,
    P2_GS_REG_FRAME_2 = 0x4D,
    P2_GS_REG_ZBUF_1 = 0x4E,
    P2_GS_REG_ZBUF_2 = 0x4F,
    P2_GS_REG_BITBLTBUF = 0x50,
    P2_GS_REG_TRXPOS = 0x51,
    P2_GS_REG_TRXREG = 0x52,
    P2_GS_REG_TRXDIR = 0x53,
    P2_GS_REG_HWREG = 0x54,
    P2_GS_REG_SIGNAL = 0x60,
    P2_GS_REG_FINISH = 0x61,
    P2_GS_REG_LABEL = 0x62,
    P2_GS_REG_NOP = 0x7F
};

/* GS TEX1.MMAG and MMIN, a texture's filters. */
enum {
    P2_FILTER_NEAREST,
    P2_FILTER_LINEAR,
    P2_FILTER_NEAREST_MIPMAP_NEAREST,
    P2_FILTER_NEAREST_MIPMAP_LINEAR,
    P2_FILTER_LINEAR_MIPMAP_NEAREST,
    P2_FILTER_LINEAR_MIPMAP_LINEAR
};

/* GS TRXDIR: which way an image transfer goes. */
enum {
    P2_TRANSFER_TO_GS,
    P2_TRANSFER_FROM_GS,
    P2_TRANSFER_WITHIN_GS
};

/* GS pixel storage modes. */
enum {
    P2_PSM_CT32 = 0x00,
    P2_PSM_CT24 = 0x01,
    P2_PSM_CT16 = 0x02,
    P2_PSM_CT16S = 0x0A,
    P2_PSM_T8 = 0x13,
    P2_PSM_T4 = 0x14,
    P2_PSM_T8H = 0x1B,
    P2_PSM_T4HL = 0x24,
    P2_PSM_T4HH = 0x2C,
    P2_PSM_Z32 = 0x30,
    P2_PSM_Z24 = 0x31,
    P2_PSM_Z16 = 0x32,
    P2_PSM_Z16S = 0x3A
};

#define P2_GS_BIT(reg) (1LL << (reg))

/* p2DirtyFlags: the renderer state the next draw must send again. */
enum {
    P2_DIRTY_FUNCTION_TABLES = 0x1,     /* the vertex programs' function tables 0 and 1 */
    P2_DIRTY_LIGHTING_FUNCTIONS = 0x2,  /* function table 2, the lighting programs */
    P2_DIRTY_LIGHTS = 0x4,
    P2_DIRTY_GIF_TAGS = 0x8,
    P2_DIRTY_VERTEX_FORMAT = 0x10,
    P2_DIRTY_BLEND_MATRICES = 0x20,
    P2_DIRTY_GS_REGISTERS = 0x40,
    P2_DIRTY_VU_BUFFERS = 0x80,
    P2_DIRTY_PASSES = 0x100,            /* the multipass setup */
    P2_DIRTY_ALL = 0x1FF
};

/* Bits of p2VertexFormat: which arrays the vertex program unpacks. */
#define P2_FORMAT_NORMALS 0x1
#define P2_FORMAT_COLOURS 0x2
#define P2_FORMAT_TEXCOORDS 0x4
#define P2_FORMAT_ARRAY_BITS 0x7
#define P2_FORMAT_BLEND_WEIGHTS 0x8
#define P2_FORMAT_BLEND 0x10
#define P2_FORMAT_RECORDING 0x20
#define P2_FORMAT_SPRITE_SIZE_MODE0 0x40
#define P2_FORMAT_SPRITE_SIZE_MODE1 0x80
#define P2_FORMAT_SPRITE_SIZE 0xC0
#define P2_FORMAT_SPRITE_ROTATIONS 0x100
#define P2_FORMAT_SPRITE_WORDS 0x200
/* The bits the layout of the vertex buffers depends on. */
#define P2_FORMAT_LAYOUT 0x3CF

/* TEST's methods: what the GS lets pass. */
enum p2AlphaMethod {
    P2_ATST_NEVER,
    P2_ATST_ALWAYS,
    P2_ATST_LESS,
    P2_ATST_LEQUAL,
    P2_ATST_EQUAL,
    P2_ATST_GEQUAL,
    P2_ATST_GREATER,
    P2_ATST_NOTEQUAL
};
enum p2DepthMethod {
    P2_ZTST_NEVER,
    P2_ZTST_ALWAYS,
    P2_ZTST_GEQUAL,                     /* a larger z is nearer */
    P2_ZTST_GREATER
};

/* CLAMP's wrap modes. */
enum p2TextureWrap {
    P2_WRAP_REPEAT,
    P2_WRAP_CLAMP,
    P2_WRAP_REGION_CLAMP,
    P2_WRAP_REGION_REPEAT
};

/* TEX0's texture functions. */
enum p2TextureFunction {
    P2_TFX_MODULATE,
    P2_TFX_DECAL,
    P2_TFX_HIGHLIGHT,
    P2_TFX_HIGHLIGHT2
};

/* The capability bits of a program's p2ProgramFlags entry. */
enum p2Capability {
    P2_CAP_DEPTH_TEST = 0,
    P2_CAP_TEXTURE = 1,
    P2_CAP_ALPHA_BLEND = 2,
    P2_CAP_ALPHA_TEST = 3,
    P2_CAP_DESTINATION_ALPHA_TEST = 4,
    P2_CAP_ANTIALIAS = 5,
    P2_CAP_VIEWPORT_CLIPPING = 6,
    P2_CAP_FOG = 7,
    P2_CAP_LIGHTING = 8,
    P2_CAP_VERTEX_BLEND = 9,
    P2_CAP_TEXGEN = 10,                 /* the texture coordinates are generated, as p2TexgenMode says */
    P2_CAP_DITHER = 11,
    P2_CAP_COLOUR_MATERIAL = 12,        /* the vertex colour replaces the material's, as p2LightingMode says */
    P2_CAP_TEXTURE_MATRIX = 13,
    P2_CAP_UNUSED = 14,                 /* only marks the state dirty: nothing switches or reads it */
    P2_CAP_CULL_FRONT = 15,
    P2_CAP_CULL_BACK = 16,
    P2_CAP_SMOOTH_SHADING = 17,
    P2_CAP_NORMALIZE_NORMALS = 18,
    P2_CAP_SEPARATE_PROGRAMS = 19,      /* a program for each feature, not the ones that merge several */
    P2_CAP_EYE_LOCAL_LIGHTS = 20,       /* local lights light in eye space, not in the object's */
    P2_CAP_CPU_LIGHT_LOADING = 21,      /* the CPU brings the lights into the object's space, not a VU1 program */
    P2_CAP_ARRAY_FORMAT = 22,           /* the format follows the bound arrays outside recording too */
    P2_CAP_MULTIPASS = 23,
    P2_CAP_FAST_SPOT_LIGHTS = 24,       /* the merged spot light programs, without specular light or attenuation */
    P2_CAP_GUARD_BAND_CLIPPING = 25,    /* leaves clipping to the guard band: no full clipping program */
    P2_CAP_PROJECTIVE_TEXTURE = 26,
    P2_CAP_FIXED_POINT = 27,
    P2_CAPABILITY_COUNT
};

/* p2FogMode */
enum {
    P2_FOG_LINEAR,
    P2_FOG_EXP,
    P2_FOG_EXP2,
    P2_FOG_NONE
};

/* The video modes of p2OpenDisplay; its other numbers are no modes. PAL has 576 lines, or 512 in the modes named so. */
enum p2VideoMode {
    P2_VIDEO_NTSC_256,
    P2_VIDEO_NTSC_320,
    P2_VIDEO_NTSC_384,
    P2_VIDEO_NTSC_512,
    P2_VIDEO_NTSC_640,
    P2_VIDEO_PAL_256,
    P2_VIDEO_PAL_320,
    P2_VIDEO_PAL_384,
    P2_VIDEO_PAL_512,
    P2_VIDEO_PAL_640,
    P2_VIDEO_VESA_640_60HZ,
    P2_VIDEO_VESA_640_72HZ,
    P2_VIDEO_VESA_640_75HZ,
    P2_VIDEO_VESA_800_56HZ = 14,
    P2_VIDEO_VESA_1024_75HZ = 17,
    P2_VIDEO_HD_1920 = 23,
    P2_VIDEO_PAL_256_LINES_512 = 25,
    P2_VIDEO_PAL_320_LINES_512,
    P2_VIDEO_PAL_384_LINES_512,
    P2_VIDEO_PAL_512_LINES_512,
    P2_VIDEO_PAL_640_LINES_512
};

/* The GS draws in a space of 4096 x 4096 pixels, which XYOFFSET centres the buffer in, and takes positions and texture
 * coordinates in fixed point with four fraction bits. */
#define P2_GS_CENTRE 2048
#define P2_GS_SUBPIXEL_BITS 4

/* What 1 is for the GS: a colour goes to 255, an alpha to 128. */
#define P2_COLOUR_ONE 255.0f
#define P2_ALPHA_ONE 128.0f

/* The width of a page of GS memory in the formats of the frame and depth buffers, in pixels: buffer widths count in it. */
#define P2_GS_PAGE_PIXELS 64

/* GS memory in blocks, which texture addresses count, and in pages, which FRAME and ZBUF count. */
#define P2_GS_BLOCK_BYTES 256
#define P2_GS_MEMORY_BLOCKS 0x4000
#define P2_GS_BLOCKS_PER_PAGE 32

/* p2DisplayFlags */
enum {
    P2_DISPLAY_32_BACK_16_FRONT = 0x1, /* a 32-bit back buffer shown through a 16-bit front buffer */
    P2_DISPLAY_ANTIALIAS = 0x2         /* drawing goes to a larger buffer the display filters down */
};

typedef union p2GsPrim {
    unsigned long long word;
    struct {
        unsigned long long type : 3;
    } field;
} p2GsPrim;

typedef union p2GsRgbaq {
    unsigned long long word;
    struct {
        unsigned long long r : 8;
        unsigned long long g : 8;
        unsigned long long b : 8;
        unsigned long long a : 8;
    } field;
} p2GsRgbaq;

typedef union p2GsTex0 {
    unsigned long long word;
    struct {
        unsigned long long tbp0 : 14;
        unsigned long long tbw : 6;
        unsigned long long psm : 6;
        unsigned long long tw : 4;
        unsigned long long th : 4;
        unsigned long long tcc : 1;
        unsigned long long tfx : 2;
        unsigned long long cbp : 14;
        unsigned long long cpsm : 4;
        unsigned long long csm : 1;
        unsigned long long csa : 5;
        unsigned long long cld : 3;
    } field;
    unsigned int half[2];
} p2GsTex0;

typedef union p2GsTexClut {
    unsigned long long word;
    struct {
        unsigned int cbw : 6;
        unsigned int cou : 6;
        unsigned int cov : 10;
    } field;
} p2GsTexClut;

typedef union p2GsFogCol {
    unsigned long long word;
    struct {
        unsigned long long fcr : 8;
        unsigned long long fcg : 8;
        unsigned long long fcb : 8;
    } field;
} p2GsFogCol;

typedef struct p2GsScissorField {
    unsigned int scax0 : 11;
    unsigned int : 5;
    unsigned int scax1 : 11;
    unsigned int : 5;
    unsigned int scay0 : 11;
    unsigned int : 5;
    unsigned int scay1 : 11;
} p2GsScissorField;

typedef union p2GsScissor {
    unsigned long long word;
    p2GsScissorField field;
    unsigned int half[2];
} p2GsScissor;

typedef struct p2GsXyoffsetField {
    short ofx;
    short unused0;
    short ofy;
    short unused1;
} p2GsXyoffsetField;

typedef union p2GsXyoffset {
    unsigned long long word;
    p2GsXyoffsetField field;
} p2GsXyoffset;

typedef struct p2GsTestField {
    unsigned int ate : 1;
    unsigned int atst : 3;
    unsigned int aref : 8;
    unsigned int afail : 2;
    unsigned int date : 1;
    unsigned int datm : 1;
    unsigned int zte : 1;
    unsigned int ztst : 2;
    unsigned int high;
} p2GsTestField;

typedef union p2GsTest {
    unsigned long long word;
    p2GsTestField field;
    unsigned int half[2];
} p2GsTest;

typedef struct p2GsFrameField {
    unsigned int fbp : 9;
    unsigned int : 7;
    unsigned int fbw : 6;
    unsigned int : 2;
    unsigned int psm : 6;
    unsigned int : 2;
    unsigned int fbmsk;
} p2GsFrameField;

typedef union p2GsFrame {
    unsigned long long word;
    p2GsFrameField field;
    unsigned int half[2];
} p2GsFrame;

typedef union p2GsScanmsk {
    unsigned long long word;
    struct {
        unsigned char msk : 2;
    } field;
} p2GsScanmsk;

typedef struct p2GsZbufField {
    unsigned int zbp : 9;
    unsigned int : 15;
    unsigned int psm : 4;
    unsigned int : 4;
    unsigned int zmsk : 1;
} p2GsZbufField;

typedef union p2GsZbuf {
    unsigned long long word;
    p2GsZbufField field;
    unsigned int half[2];
} p2GsZbuf;

typedef struct p2GsBitField {
    unsigned int on : 1;
    unsigned int high;
} p2GsBitField;

typedef union p2GsBit {
    unsigned long long word;
    p2GsBitField field;
    unsigned int half[2];
} p2GsBit;

/* LABEL and SIGNAL: the id written for the bits the mask selects. */
typedef union p2GsLabel {
    unsigned long long word;
    struct {
        unsigned int id;
        unsigned int mask;
    } field;
} p2GsLabel;

typedef union p2GsXyz {
    unsigned long long word;
    struct {
        unsigned short x;
        unsigned short y;
        unsigned int z;
    } field;
} p2GsXyz;

typedef struct p2GsPrmodeField {
    unsigned int : 3;
    unsigned int iip : 1;     /* Gouraud shading */
    unsigned int tme : 1;     /* texture mapping */
    unsigned int fge : 1;     /* fogging */
    unsigned int abe : 1;     /* alpha blending */
    unsigned int aa1 : 1;     /* antialiasing */
    unsigned int fst : 1;
    unsigned int ctxt : 1;
    unsigned int fix : 1;
    unsigned int high;
} p2GsPrmodeField;

typedef union p2GsPrmode {
    unsigned long long word;
    p2GsPrmodeField field;
    unsigned int half[2];
} p2GsPrmode;

/* ALPHA: Cv = (A - B) * C >> 7 + D, each selecting Cs, Cd or 0 (C: As, Ad or FIX). */
typedef union p2GsAlpha {
    unsigned long long word;
    struct {
        unsigned long long a : 2;
        unsigned long long b : 2;
        unsigned long long c : 2;
        unsigned long long d : 2;
        unsigned long long : 24;
        unsigned long long fix : 8;
    } field;
    unsigned int half[2];
} p2GsAlpha;

/* TEX1: the level count, the filters and the level of detail (from Q with lcm 0, else K), shifted by l. */
typedef struct p2GsTex1Field {
    unsigned int lcm : 1;
    unsigned int : 1;
    unsigned int mxl : 3;
    unsigned int mmag : 1;
    unsigned int mmin : 3;
    unsigned int mtba : 1;
    unsigned int : 9;
    unsigned int l : 2;
    unsigned int : 11;
    unsigned int k : 12;
} p2GsTex1Field;

typedef union p2GsTex1 {
    unsigned long long word;
    p2GsTex1Field field;
} p2GsTex1;

/* MIPTBP1 and MIPTBP2: the base pointer and width of three mipmap levels each (1-3 and 4-6). */
typedef union p2GsMiptbp {
    unsigned long long word;
    struct {
        unsigned long long tbp1 : 14;
        unsigned long long tbw1 : 6;
        unsigned long long tbp2 : 14;
        unsigned long long tbw2 : 6;
        unsigned long long tbp3 : 14;
        unsigned long long tbw3 : 6;
    } field;
} p2GsMiptbp;

/* CLAMP: the wrap modes and the clamp window. */
typedef union p2GsClamp {
    unsigned long long word;
    struct {
        unsigned long long wms : 2;
        unsigned long long wmt : 2;
        unsigned long long minu : 10;
        unsigned long long maxu : 10;
        unsigned long long minv : 10;
        unsigned long long maxv : 10;
    } field;
} p2GsClamp;

/* UV: the texture coordinates of a vertex, in 12.4 fixed point. */
typedef struct p2GsUvField {
    short u : 14;
    short : 2;
    short v : 14;
    short : 2;
    unsigned int high;
} p2GsUvField;

typedef union p2GsUv {
    unsigned long long word;
    p2GsUvField field;
} p2GsUv;

/* TEXA: the alpha of pixels that have none (24 bits) or one bit (0: ta0, 1: ta1); aem keeps black transparent. */
typedef union p2GsTexa {
    unsigned long long word;
    struct {
        unsigned int ta0 : 8;
        unsigned int : 7;
        unsigned int aem : 1;
        unsigned int : 16;
        unsigned int ta1 : 8;
    } field;
} p2GsTexa;

/* BITBLTBUF: the buffers an image transfer reads and writes. */
typedef union p2GsBitbltbuf {
    unsigned long long word;
    struct {
        unsigned int sbp : 14;
        unsigned int : 2;
        unsigned int sbw : 6;
        unsigned int : 2;
        unsigned int spsm : 6;
        unsigned int : 2;
        unsigned int dbp : 14;
        unsigned int : 2;
        unsigned int dbw : 6;
        unsigned int : 2;
        unsigned int dpsm : 6;
    } field;
} p2GsBitbltbuf;

/* TRXPOS: the upper left corners of the two rectangles, and the direction pixels are copied in. */
typedef union p2GsTrxpos {
    unsigned long long word;
    struct {
        unsigned int ssax : 11;
        unsigned int : 5;
        unsigned int ssay : 11;
        unsigned int : 5;
        unsigned int dsax : 11;
        unsigned int : 5;
        unsigned int dsay : 11;
        unsigned int dir : 2;
    } field;
} p2GsTrxpos;

/* TRXREG: the size of the rectangle. */
typedef union p2GsTrxreg {
    unsigned long long word;
    struct {
        unsigned int rrw : 12;
        unsigned int : 20;
        unsigned int rrh : 12;
    } field;
} p2GsTrxreg;

/* TRXDIR: P2_TRANSFER_*. */
typedef union p2GsTrxdir {
    unsigned long long word;
    struct {
        unsigned int xdir : 2;
    } field;
} p2GsTrxdir;

/* The images of the GS drawing registers a render program uses, in GS register order. */
typedef struct p2GsRegisterSet {
    p2GsPrim prim;
    p2GsRgbaq rgbaq;
    unsigned long long st;
    p2GsUv uv;
    unsigned long long xyzf2;
    p2GsXyz xyz2;
    p2GsTex0 tex0[2];
    p2GsClamp clamp[2];
    unsigned long long fog;
    unsigned long long xyzf3;
    p2GsXyz xyz3;
    p2GsTex1 tex1[2];
    unsigned long long tex2[2];
    p2GsXyoffset xyoffset[2];
    p2GsBit prmodecont;
    p2GsPrmode prmode;
    p2GsTexClut texclut;
    p2GsScanmsk scanmsk;
    p2GsMiptbp miptbp1[2];
    p2GsMiptbp miptbp2[2];
    p2GsTexa texa;
    p2GsFogCol fogcol;
    unsigned long long unused29;
    unsigned long long texflush;
    unsigned long long unused31;
    p2GsScissor scissor[2];
    p2GsAlpha alpha[2];
    unsigned long long dimx;
    p2GsBit dthe;
    p2GsBit colclamp;
    p2GsTest test[2];
    p2GsBit pabe;
    p2GsBit fba[2];
    p2GsFrame frame[2];
    p2GsZbuf zbuf[2];
    p2GsBitbltbuf bitbltbuf;
    p2GsTrxpos trxpos;
    p2GsTrxreg trxreg;
    p2GsTrxdir trxdir;
    unsigned long long hwreg;
    p2GsLabel signal;
    unsigned long long finish;
    p2GsLabel label;
} p2GsRegisterSet;

/* Where the VU1 programs keep their buffers in VU1 data memory, in quadwords; -1 for one the vertex
 * format does without. The vertex batches are double buffered through the VIF BASE and OFFSET registers, and
 * a component's address counts from the start of a batch buffer; batchVertexLimit is how many vertices
 * one batch holds. */
typedef struct p2VuBufferLayout {
    short positions;
    short normals;                      /* sprites: their sizes; without normals, the blend weights */
    short colours;
    short texCoords;
    short blendWeights;                 /* sprites: a second quadword */
    short blendIndices;
    short output;                       /* where the program builds the batch's GS packet */
    short lighting;                     /* the lighting block and the blend matrices, from address 0 */
    short blendMatrices;
    short base;                         /* VIF BASE: the first batch buffer */
    short offset;                       /* VIF OFFSET: where the second starts, from the first */
    short batchVertexLimit;
} p2VuBufferLayout;

/* Each program's texturing: its texture function, two bits a program, and whether it maps
 * textures, a bit a program. */
typedef struct p2ProgramTextureState {
    unsigned int functions;
    unsigned short enabled;
} p2ProgramTextureState;

/* A bit for each stage; `word` is the whole datum, which p2OpenDisplay clears. */
typedef union p2StageMask {
    long long word;
    int stages;
} p2StageMask;
enum {
    P2_STAGE_0_PALETTED = 0x1,
    P2_STAGE_1_PALETTED = 0x2,
    P2_STAGES_BOTH_PALETTED = 0x3       /* both programs of a multipass draw */
};

/* What every render program draws with, packed into doublewords, so that the state cache can copy and
 * compare the state of a multipass draw as a whole. */
typedef struct p2PassState {
    unsigned long long texgenBits;      /* four bits a program: whether it generates texture coordinates, and how */
    union {
        unsigned long long textureWord;
        p2ProgramTextureState texture;
    };
    unsigned long long blendEquations[4]; /* sixteen bits a program: the blend equation as ALPHA packs it */
    p2StageMask paletted;               /* the stages whose texture has a palette */
} p2PassState;

/* The components of a vertex p2SetComponentLayout gives a layout. */
enum p2Component {
    P2_COMPONENT_POSITION,
    P2_COMPONENT_NORMAL,
    P2_COMPONENT_TEXCOORD,
    P2_COMPONENT_BLEND_WEIGHT,
    P2_COMPONENT_SPRITE_SIZE
};

/* What the vertices of a draw make up (p2CurrentPrimitive). */
enum p2Primitive {
    P2_PRIM_POINT,
    P2_PRIM_LINE,
    P2_PRIM_LINE_STRIP,
    P2_PRIM_TRIANGLE,
    P2_PRIM_TRIANGLE_STRIP,
    P2_PRIM_TRIANGLE_FAN,
    P2_PRIM_SPRITE,
    P2_PRIM_TRIANGLE_STRIPS,            /* a list of triangle strips */
    P2_PRIM_NONE = -1
};

/* One heap block of a recorded display list; the first block describes the whole list. */
typedef struct p2DisplayList {
    long long sequence;                 /* the VIF1 packet that last called the list */
    void *memory;                       /* the pool allocation a grow block heads */
    char *data;
    char *end;
    struct p2DisplayList *next;
    struct p2DisplayList *previous;
    unsigned char constantColour : 1;
    unsigned char ownsData : 1;
    unsigned char fixedPoint : 1;
    int format;
    int vertexCount;
    int primitiveCount;
    enum p2Primitive primitive;
    short blendWeightCount;
    short blendMatrixCount;
} p2DisplayList;

/* What the display was opened with. */
typedef struct p2DisplayState {
    int textureBase;                    /* the first VRAM page above the display buffers */
    int mode;                           /* the video mode p2OpenDisplay was given */
    short width;
    short height;
    short interlaced;
    short frameMode;                    /* frame rendering: full height in interlaced modes */
    short frameCount;
    short drawBuffer;                   /* the buffer being drawn, toggled at each swap */
    short displayBuffer;                /* the buffer on screen */
    short singleBuffered;
    short depthBits;
    short colourBits;
    short secondBufferPage;             /* the frame buffer page of buffer 1; buffer 0 is page 0 */
    short offsetX;                      /* where the picture starts on the screen, as DISPLAY takes it */
    short offsetY;
    short antialiasWidth;               /* the size of the buffer drawn into with antialiasing */
    short antialiasHeight;
    int renderTarget;                   /* -1 while drawing to the display buffer */
} p2DisplayState;

/* A VU program: the microcode the symbol table names, where it sits in VU memory once loaded. */
typedef struct p2VuProgram {
    long long key;                /* which variant of a program this is */
    int size;
    int state;
    int index;
    unsigned int code;            /* the microcode in the VU1 symbol image */
    struct p2VuProgram *alias;
    int reserved;
    int address;
    int listValue;                /* the program list's value beside key and flags; nothing reads it */
    unsigned int flags;           /* P2_VU_PROGRAM_*; the slot in the high half */
    char *name;
    int reservedWords[4];
} p2VuProgram;

struct P2Texture;

enum {
    P2_PALETTE_16,
    P2_PALETTE_256
};

/* A palette: colours in the caller's memory and the texture record that uploads them. */
typedef struct p2Image {
    void *memory;                 /* the first record of a pool block keeps the block */
    struct p2Image *next;
    void *pixels;
    struct P2Texture *texture;
    signed char format : 2;       /* the size: P2_PALETTE_* */
    signed char order : 4;        /* the GS palette storage mode (CSM) */
    short layout : 4;             /* the colours' GS pixel format (CPSM) */
} p2Image;

#ifdef __cplusplus
extern "C" {
#endif

/* Context 2 takes over a context 1 register image, word by word; `registers` is the caller's local. */
#define P2_COPY_TO_CONTEXT_2(reg)                                          \
    registers = p2CurrentGsRegisters;                                      \
    registers->reg[1].half[0] = registers->reg[0].half[0];                 \
    registers->reg[1].half[1] = registers->reg[0].half[1]

extern int p2DirtyFlags;
extern unsigned int p2ProgramFlags[P2_PROGRAM_COUNT];
extern int p2CurrentProgram;
extern p2GsRegisterSet p2GsRegisterSets[15];
extern p2GsRegisterSet *p2CurrentGsRegisters;
extern long long p2GsDirtyRegisters;
extern long long p2StatCapabilityChanges;
extern int p2ExtraPassCount;
extern p2PassState p2CurrentPassState;
extern p2DisplayState p2Display;
extern int p2DisplayFlags;
extern int p2FirstOpen;
extern int p2DisplayClosing;
extern int p2DisplayListMode;
extern int p2BlockedSema;
extern int p2PreviousFinishFuncDone;
extern p2VuBufferLayout p2VuBuffers;
extern p2VuProgram p2VuPrograms[P2_VU_PROGRAM_COUNT];
extern p2Image *p2ImagePool;
extern p2DisplayList *p2DisplayListPool;

/* p2DisplayListMode: a list being recorded holds copies of its vertices, or refers to the arrays; 0 is no recording. */
#define P2_DISPLAY_LIST_COPIES 1
#define P2_DISPLAY_LIST_REFERENCES 2
p2DisplayList *p2BeginDisplayList(int mode);
/* What p2Clear clears. */
enum {
    P2_CLEAR_COLOUR = 0x1,
    P2_CLEAR_DEPTH = 0x2
};
void p2Clear(int mask, unsigned int colour, int depth);
void p2ClearDrawBuffer(int colour, int depth);
void p2InitDisplayListPool(void);
void p2InitImagePool(void);
/* programList and symbolTable name the files of the VU programs and their symbols; an antialias size of
 * -1 draws at the display's own size. */
void p2OpenDisplay(int mode, int colourBits, int depthBits, const char *programList,
                   const char *symbolTable, int antialiasWidth, int antialiasHeight);
void p2DebugBreak(void);
void p2InitReadCircuits(int width, int height, int psm);
void p2CloseDisplay(void);
p2DisplayList *p2CopyDisplayList(p2DisplayList *list);
int p2CopyDisplayListData(p2DisplayList *list, char *dest);
p2Image *p2CreateImage(int format, int order, int layout, void *pixels);
void p2DisableCapability(int capability);
void p2EnableCapability(int capability);
void p2EndDisplayList(void);
int p2FindVuProgramByBitCount(int bitCount, int first);
int p2FindVuProgramVariants(long long key, int *variants, int bit);
void p2FreeImage(p2Image *image);
int p2GetComponentFixedScale(int component, int *scale);
int p2GetComponentSize(int component);
int p2GetDisplayFlags(void);
int p2GetDisplayListBlendMatrixCount(p2DisplayList *list);
int p2GetDisplayListBlendWeightCount(p2DisplayList *list);
char *p2GetDisplayListData(p2DisplayList *list);
int p2GetDisplayListSize(p2DisplayList *list);
void p2GetDisplaySize(int *width, int *height, int *framePsm, int *depthPsm);
struct P2Texture *p2GetImageTexture(p2Image *image);
void p2GetTextureBase(int *base);
int p2FindVuProgram(const char *name);
void p2InitVuPrograms(const char *programList, const char *symbolTable);
int p2GetVuProgramAddress(int program);
char *p2GetVuProgramName(int program);
void p2SetVuProgram(int program, long long key, int listValue, unsigned int flags);
void p2SetVuProgramName(int program, const char *name);
void p2GrowDisplayList(void);
int p2IsCapabilityEnabled(int capability);
int p2IsVuProgramLoaded(int program);
int p2LoadVuPrograms(int *programs, int *extraPrograms, int count, int extraCount);
p2DisplayList *p2RebaseDisplayList(char *data, p2DisplayList *list);
int p2CallDisplayList(p2DisplayList *list);
void p2ReleaseDisplayList(p2DisplayList *list);
void p2SetAlphaTest(int method, int reference, int fail);
void p2SetDisplayFlag(int flag, int on);
void p2SetBlendEquation(int a, int b, int c, int d, int fix);
void p2SetBlendIndexArray(const void *indices);
void p2SetBlendMatrices(const void *matrices, int count);
void p2SetBlendWeightArray(const void *weights);
void p2SetBlendWeightCount(int count, int limit);
void p2SetClearWidth(int width);
void p2SetClut(p2Image *clut);
int p2SetColorScaler(int state, const float *value);
void p2SetColourClamp(int on);
void p2SetColourMask(int r, int g, int b, int a);
void p2SetComponentLayout(int component, int isSigned, int integerBits, int fractionBits);
void p2SetDepthFunction(int function, int writeDisabled);
void p2SetDestinationAlphaMode(int mode);
void p2SetDitherMatrix(long long matrix);
void p2SetFog(int mode, int unused, float start, float end, float density, float unused0, float unused1,
              float unused2);
void p2SetFogColour(float r, float g, float b);
void p2SetFrameBufferAlpha(int on);
void p2SetPixelAlphaBlend(int on);
void p2SetScissor(int x, int y, int width, int height);
void p2SetSoftwareBlendSource(const float *positions, const float *matrices, const void *weights,
                              const unsigned char *indices, int indexStride);
/* `matrixCount`, the context's blend matrix count, is passed by the caller and not read. */
int p2SoftwareBlend(int count, int weights, float *out, int matrixCount);
void p2UploadComponentOffsets(void);
/* The GS registers of `registers`, a P2_GS_BIT for each, go out with the next draw. */
inline void p2MarkGsRegisters(long long registers) {
    p2DirtyFlags |= P2_DIRTY_GS_REGISTERS;
    p2GsDirtyRegisters |= registers;
}

/* Whether a render program has a capability on. */
inline int p2ProgramHas(int program, enum p2Capability capability) {
    return (p2ProgramFlags[program] >> capability) & 1;
}

/* The XYOFFSET that puts the middle of a buffer `size` pixels wide or high in the middle of the drawing space. */
inline int p2CentredOffset(int size) {
    return (P2_GS_CENTRE - (size >> 1)) << P2_GS_SUBPIXEL_BITS;
}

/* A buffer's width as the GS registers take it, in units of 64 pixels, rounded up. */
inline int p2BufferWidth(int width) {
    return (width + 63) / 64;
}

/* Makes a render program the one the state setters work on, and its register set the current one: programs 0 and 1 share
 * the first set. */
inline void p2SelectProgram(int program) {
    int set = program > 1 ? program - 1 : 0;
    p2CurrentProgram = program;
    p2CurrentGsRegisters = &p2GsRegisterSets[set];
}

/* The page a block of GS memory lies in. A block is 512 half bytes, 8 half bytes are a word and 2048 words are a page. */
inline int p2PageOfBlock(int block) {
    return ((block << 9) / 8) / 2048;
}

extern int p2ClearPasses;
/* The width of the strips the buffer is cleared in; 0 clears it whole. */
extern int p2ClearWidth;
extern int p2ColorScalerState;
extern int p2BlendWeightCount;
extern const void *p2BlendIndexArray;
extern const void *p2BlendWeightArray;
extern int p2BlendMatrixCount;
extern int p2FogMode;
/* The id of the handler installed on each cause, -1 for none. */
extern int p2IntcHandlerIds[P2_INTC_CAUSES];
void p2EnableWatchdog(int on);
void p2SetClearPasses(int on);
void p2SetDisplayFrameCount(int count);
void p2SetFrameMode(int on);
void p2UploadBlendMatrices(void);

#ifdef __cplusplus
}
#endif

#endif
