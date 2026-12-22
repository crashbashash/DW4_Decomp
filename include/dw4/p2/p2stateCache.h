/* p2stateCache.h - the renderer's cache of render states.
 *
 * An entry is found by the state it stands for: the program's capabilities, a key packed from the rest of
 * what the VU1 programs depend on and, for a multipass draw, every program's texturing and blending. It keeps
 * what p2PrepareRenderState derived from that state and the VIF1 packets p2SendRenderState sent, so that a
 * hit sends them again. */
#ifndef DW4_P2_P2STATECACHE_H
#define DW4_P2_P2STATECACHE_H

#include "dw4/p2/p2core.h"

#define P2_STATE_CACHE_BUCKETS 256

/* p2StateCacheEntry.state, and what a lookup found. */
enum p2StateCacheState {
    P2_STATE_CACHE_MISS,                /* no entry; a new entry until its packets are recorded */
    P2_STATE_CACHE_STALE,               /* recorded, but the VU programs may since have moved */
    P2_STATE_CACHE_SENT                 /* recorded; its packets can be sent as they are */
};

/* The words of a p2VuBufferLayout an entry keeps. */
enum {
    P2_VU_BUFFER_LIGHTING = 7,
    P2_VU_BUFFER_BLEND_MATRICES,
    P2_VU_BUFFER_BASE,
    P2_VU_BUFFER_OFFSET,
    P2_VU_BUFFER_WORDS = 12
};

typedef struct p2StateCacheEntry {
    void *memory;                       /* the first entry of a pool block keeps the block */
    struct p2StateCacheEntry *next;
    unsigned short vuBuffers[P2_VU_BUFFER_WORDS]; /* a p2VuBufferLayout, by P2_VU_BUFFER_* */
    char ownsPacket;                    /* packet is the start of a p2StateCachePacketArena block */
    p2PassState passState;              /* multipass entries only */
    int programFlags;
    int extraPassCount;
    unsigned char state;                /* P2_STATE_CACHE_* */
    char primitive;
    char bucket;
    unsigned char functionTableIds[70]; /* p2FunctionTables, tables 0 and 1 */
    unsigned char lightingFunctionIds[6]; /* p2LightingFunctions */
    int functionTableSizes[3];
    int functionTablesQwc;              /* the quadwords functionTables holds */
    int lightingBits;
    int spriteBits;
    int vertexFormat;
    int vertexArrayMask;
    int statMask;
    __int128 key;
    __int128 vuBufferLayout[3];
    __int128 lightingFunctionsCode;     /* from here on the packet of a hit: functionTablesQwc + 4 quadwords */
    __int128 lightingFunctions;
    __int128 gifTags[2];
    __int128 functionTables[19];
    __int128 *packet;                   /* the multipass setup, extraPassCount + 3 quadwords */
} p2StateCacheEntry;

#ifdef __cplusplus
extern "C" {
#endif

extern p2StateCacheEntry *p2StateCache[P2_STATE_CACHE_BUCKETS];
extern p2StateCacheEntry *p2FreeStateCacheEntries;
/* The entry of the current state, 0 if it has none yet. */
extern p2StateCacheEntry *p2CurrentStateCacheEntry;
/* The VIF BASE and OFFSET last sent. */
extern int p2VifBase;
extern int p2VifOffset;
/* The vertex counters the current state's draws add to. */
enum {
    P2_STAT_FAST_PATH = 0x1,            /* neither clipped nor drawn by a program for each feature */
    P2_STAT_LIT_PATH = 0x2,
    P2_STAT_FAST_LIT_PATH = 0x4,        /* lit by a program for few lights */
    P2_STAT_VU1_BLEND = 0x8,
    P2_STAT_VU1_MULTIPASS = 0x10
};
extern int p2StatMask;

void p2InitStateCache(void);
/* Finds the current state's entry, makes it current, takes its derived state over and sends its packets;
 * returns the entry's state. */
enum p2StateCacheState p2LookupStateCacheEntry(void);
/* Records the state just sent in the current entry, a new one after a miss. */
void p2StoreStateCacheEntry(void);
/* Marks every entry stale. */
void p2InvalidateStateCache(void);

#ifdef __cplusplus
}
#endif

#endif
