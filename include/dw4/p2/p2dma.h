/* p2dma.h - the p2 renderer's DMA packet rings.
 *
 * Each of the three DMA channels the renderer drives (VIF0, VIF1 and GIF) owns a ring of packets.
 * The renderer appends DMA chain data at a packet's cursor; submitting the packet closes the chain
 * and makes the next packet in the ring current. A ready packet starts once its channel is idle and
 * every predicate attached to it holds; when its transfer ends, the channel's DMAC handler runs its
 * completion callbacks and starts the next ready packet. Every packet carries a sequence number one
 * higher than the packet before it on the same channel, so "the data handed over so far" is one
 * 64-bit value a caller can wait on.
 *
 * What a packet holds is written through a pointer to its next word. The tags and codes are constants with the
 * fields a draw changes set just before; assigning one to the packet copies it member by member. */
#ifndef DW4_P2_P2DMA_H
#define DW4_P2_P2DMA_H

enum p2DmaChannel {
    P2_DMA_VIF0,
    P2_DMA_VIF1,
    P2_DMA_GIF,
    P2_DMA_RENDER_CHANNELS,             /* how many of them the renderer drives */
    P2_DMA_CHANNEL_COUNT = 10           /* the EE's DMA channels */
};

/* A condition a packet waits for before it may start: test(arg) must return nonzero. */
typedef struct p2DmaPredicate {
    long long arg;
    void *memory;                     /* the first record of a pool block keeps the block */
    struct p2DmaPredicate *next;
    int (*test)(long long arg);
} p2DmaPredicate;

/* A function a packet's DMAC handler calls once the transfer has ended. */
typedef struct p2DmaCompletion {
    void *memory;                     /* the first record of a pool block keeps the block */
    struct p2DmaCompletion *next;
    void (*func)(void *arg);
    void *arg;
} p2DmaCompletion;

/* Where a GS-to-memory transfer queued behind a packet goes, and its size in quadwords. */
typedef struct p2StoreImageTarget {
    unsigned int addr;
    unsigned int qwc;
} p2StoreImageTarget;

typedef struct p2DmaPacket {
    long long sequence;
    long long waitSequence;           /* a GIF packet: the VIF1 packet the GS must have drawn first, -1 none */
    p2DmaPredicate *predicates;
    p2DmaPredicate *lastPredicate;
    p2DmaCompletion *completions;
    void *memory;                     /* the allocation a packet heading a block owns */
    char *chain;                      /* the first DMA tag, where the transfer starts */
    char *end;                        /* the end of the chain buffer */
    char *limit;                      /* past this the packet is full and is handed over */
    char *softLimit;                  /* 1536 quadwords in, a display list packet: limit; nothing reads it */
    char *cursor;                     /* where the next chain data goes; equals chain while empty */
    struct p2DmaPacket *next;
    p2StoreImageTarget storeImageTarget;
    unsigned char ready : 1;          /* submitted; may start */
    unsigned char finishPredicate : 1; /* waits for the previous GS FINISH functions */
    unsigned char signalWait : 1;     /* a thread waits on this packet's sequence */
    unsigned char restartProgram : 1; /* restart the VU1 program before the packet's data */
    unsigned char blockHead : 1;      /* first packet of an allocation block */
    unsigned char storeImage : 1;     /* storeImageTarget is to be read back */
    unsigned char : 2;
} p2DmaPacket;

/* Words a watchdog thread checks: code that waits on the DMA sets a bit in busy and the DMAC
 * handler clears it; each tick the watchdog copies busy into seen and gives up if the bits it copied
 * last time are still set. */
typedef struct p2DmaWatch {
    int busy;
    int f4;
    int seen;
} p2DmaWatch;

/* A DMA tag and the two VIF codes it carries. */
typedef struct p2DmaTag {
    unsigned int qwc : 16;
    unsigned int pad : 10;
    unsigned int pce : 2;
    unsigned int id : 3;                /* P2_DMA_TAG_* */
    unsigned int irq : 1;
    unsigned int addr : 31;
    unsigned int spr : 1;
    unsigned int vifCode0;
    unsigned int vifCode1;
} p2DmaTag;

enum {
    P2_DMA_TAG_CNT = 1,                 /* sends the quadwords behind it; the next tag follows them */
    P2_DMA_TAG_NEXT = 2,                /* sends the quadwords behind it; the next tag is at addr */
    P2_DMA_TAG_REF = 3,                 /* sends the quadwords at addr */
    P2_DMA_TAG_CALL = 5,                /* goes on at addr until a RET */
    P2_DMA_TAG_RET = 6,
    P2_DMA_TAG_END = 7                  /* sends the quadwords behind it and ends the transfer */
};

typedef struct p2VifCode {
    unsigned int immediate : 16;
    unsigned int num : 8;
    unsigned int command : 7;           /* P2_VIF_* */
    unsigned int interrupt : 1;
} p2VifCode;

/* A GIF tag: nloop register sets follow it, or image data. */
typedef struct p2GifTag {
    unsigned long long nloop : 15;
    unsigned long long eop : 1;
    unsigned long long pad : 16;
    unsigned long long id : 14;
    unsigned long long pre : 1;         /* prim holds a PRIM register value */
    unsigned long long prim : 11;
    unsigned long long flg : 2;
    unsigned long long nreg : 4;
    unsigned long long regs;            /* four bits a register; 0xE: address and data */
} __attribute__((aligned(16))) p2GifTag;

/* An UNPACK command names the vector's length, one to four, and the size of an element. */
enum {
    P2_VIF_NOP = 0x00,
    P2_VIF_STCYCL = 0x01,
    P2_VIF_OFFSET = 0x02,
    P2_VIF_BASE = 0x03,
    P2_VIF_STMOD = 0x05,
    P2_VIF_MSKPATH3 = 0x06,
    P2_VIF_MARK = 0x07,
    P2_VIF_FLUSHE = 0x10,
    P2_VIF_FLUSH = 0x11,
    P2_VIF_FLUSHA = 0x13,
    P2_VIF_MSCAL = 0x14,
    P2_VIF_MSCNT = 0x17,
    P2_VIF_STMASK = 0x20,
    P2_VIF_STROW = 0x30,
    P2_VIF_MPG = 0x4A,                  /* loads microcode */
    P2_VIF_DIRECT = 0x50,
    P2_VIF_UNPACK_S = 0x60,
    P2_VIF_UNPACK_V2 = 0x64,
    P2_VIF_UNPACK_V3 = 0x68,
    P2_VIF_UNPACK_V4 = 0x6C,
    P2_VIF_UNPACK_HALFWORDS = 0x01,
    P2_VIF_UNPACK_BYTES = 0x02,
    P2_VIF_UNPACK_MASKED = 0x10         /* leaves the words STMASK marks unwritten */
};

/* Flags of an UNPACK's address: from the current batch buffer (VIF TOPS), and elements that are not sign-extended. */
#define P2_VIF_UNPACK_RELATIVE 0x8000
#define P2_VIF_UNPACK_UNSIGNED 0x4000

/* The places in VU1 data memory the UNPACKs write, in quadwords, as src/engine/gfx/vu1/vumem.inc has them for the vertex
 * programs. */
enum p2VuAddress {
    P2_VU_MODEL_VIEW = 0x00,
    P2_VU_MODEL_VIEW_PROJECTION = 0x04,
    P2_VU_NORMAL_MATRIX = 0x06,
    P2_VU_PROJECTION = 0x0C,
    P2_VU_TEXTURE_MATRIX = 0x10,
    P2_VU_TEXGEN_MATRIX = 0x14,
    P2_VU_GIF_TAG_DRAW = 0x18,          /* the tag of a batch's packet, and that of a clipped polygon */
    P2_VU_COLOUR = 0x1B,
    P2_VU_SPRITE_SIZE = 0x1C,           /* and the pass being drawn */
    P2_VU_COLOUR_SCALE = 0x1D,
    P2_VU_FIXED_POINT_OFFSETS = 0x1E,
    P2_VU_FOG = 0x1F,
    P2_VU_FUNCTION_TABLE_1 = 0x21,
    P2_VU_LIGHTING_FUNCTIONS = 0x27,
    P2_VU_PARTICLE_TIME = 0x2B,         /* x a program to run first */
    P2_VU_VIEWPORT_SCALE = 0x2C,        /* and the offset behind it */
    P2_VU_GIF_TAG = 0x49,               /* the tag that ends a packet */
    P2_VU_LAYOUT_ARRAYS = 0x4A,         /* where a batch buffer keeps each array */
    P2_VU_LAYOUT_OUTPUT = 0x4C,         /* where the packet is built, and the two batch buffers */
    P2_VU_FUNCTION_TABLE_0 = 0x4E,
    P2_VU_PASSES = 0x4E                 /* a multipass draw's passes, in the place of the table */
};

/* A packet's unit, which DMA counts. A tag's `qwc` leaves the tag itself out. */
#define P2_QUADWORD_BYTES 16

/* The bits a DMA tag has for an address in main memory; the highest one would mean the scratchpad. */
#define P2_DMA_MAIN_MEMORY 0x7FFFFFFF

/* A GIF tag's register descriptor, 4 bits each, for a quadword that brings a value and the address of its register. */
#define P2_GIF_ADDRESS_DATA 0xEULL

/* The immediate of an MSKPATH3 that keeps PATH3, the textures' way to the GS, closed. */
#define P2_VIF_MASK_PATH3 0x8000

/* The numbers MARK leaves in VIF1_MARK: which kind of packet VIF1 passed last. */
enum p2VifMark {
    P2_MARK_VU_PROGRAM = 1,
    P2_MARK_GS_REGISTERS = 2,
    P2_MARK_GS_FINISH = 3,              /* behind the registers of p2AppendGsFinish */
    P2_MARK_VERTICES = 5,
    P2_MARK_MATRIX = 7,
    P2_MARK_LIGHTS = 9,
    P2_MARK_QUAD_ARRAY = 0x14,
    P2_MARK_TRIPLE_ARRAY = 0x15,
    P2_MARK_PAIR_ARRAY = 0x16,
    P2_MARK_WORD_ARRAY = 0x17,
    P2_MARK_BYTE_QUAD_ARRAY = 0x18,
    P2_MARK_PARTICLES = 0x1B
};

/* One quadword of a packet. */
typedef union p2PacketQuad {
    p2GifTag gif;
    p2DmaTag tag;
    p2VifCode code[4];
    unsigned int word[4];
    float real[4];
    unsigned long long data[2];
    unsigned __int128 quad;
} p2PacketQuad;

/* The end of a batch: its counts, unpacked behind the vertices, and the call that starts the vertex program. */
typedef struct p2BatchEnd {
    unsigned int counts;                /* vertices, and strips from bit 8 */
    p2VifCode programCall;
} p2BatchEnd;

/* A write position in a packet: what is written there next says how it is stepped. */
typedef union p2PacketCursor {
    p2DmaTag *tag;
    p2VifCode *code;
    p2GifTag *gif;
    unsigned int *word;
    unsigned long long *data;
    float *real;
    short *half;
    char *byte;
    unsigned __int128 *quad;
    p2BatchEnd *batchEnd;
    unsigned int address;
} p2PacketCursor;

#endif
