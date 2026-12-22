#include "dw4/p2/p2core.h"
#include "dw4/p2/p2dma.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2draw.h"
#include "dw4/p2/p2gs.h"
#include "dw4/p2/p2lighting.h"
#include "dw4/p2/p2multipass.h"
#include "dw4/p2/p2packet.h"
#include "dw4/p2/p2pool.h"
#include "dw4/p2/p2stateCache.h"
#include "dw4/p2/p2vu0.h"
#include "dw4/p2/psx2ParticleFormat.h"
#include "dw4/p2/renderState.h"
#include "dw4/support/version.h"

p2VifCode p2StateCacheFlushe = { 0, 0, P2_VIF_FLUSHE };
p2DmaTag p2StateCacheTag = { 0, 0, 0, P2_DMA_TAG_CNT };

int p2StatMask;
p2StateCacheEntry *p2StateCache[P2_STATE_CACHE_BUCKETS];
p2StateCacheEntry *p2CurrentStateCacheEntry;
p2StateCacheEntry *p2FreeStateCacheEntries;

/* A word of p2StaleStateBuckets has bits for 64 buckets. */
#define P2_BUCKETS_PER_WORD_LOG2 6

/* A bit for each bucket whose entries are to be marked stale before they are looked at again. */
long long p2StaleStateBuckets[P2_STATE_CACHE_BUCKETS / 64];
int p2VifOffset;
int p2VifBase;
int p2StateCachePacketsUsed;

/* The block multipass setup packets are taken from, and how many of its quadwords are taken. */
__int128 *p2StateCachePacketArena;
p2VifCode p2StateCacheNop;

void p2InitStateCache(void) {
    int bucket = 0;
    do {
        p2StateCache[bucket] = 0;
        bucket += 1;
    } while (bucket < P2_STATE_CACHE_BUCKETS);
    p2CurrentStateCacheEntry = 0;
    p2StateCachePacketArena = 0;
    p2FreeStateCacheEntries = 0;
    p2StaleStateBuckets[0] = 0;
    p2StaleStateBuckets[1] = 0;
    p2StaleStateBuckets[2] = 0;
    p2StaleStateBuckets[3] = 0;
}

static inline unsigned int p2GetProgramFlags(void) {
    return p2ProgramFlags[p2CurrentProgram];
}

/* The bucket of a state: capabilities 6 to 9 (clipping, fog, lighting, vertex blending), the texture
 * function, the constant colour and the triangle primitives. */
static inline int p2StateCacheBucket(unsigned int programFlags) {
    int bucket = (programFlags >> P2_CAP_VIEWPORT_CLIPPING) & 0xF;

    if (p2CurrentPrimitive == P2_PRIM_TRIANGLE) {
        bucket |= 0x40;
    } else if (p2CurrentPrimitive == P2_PRIM_TRIANGLE_STRIP) {
        bucket |= 0x80;
    } else if (p2CurrentPrimitive == P2_PRIM_TRIANGLE_STRIPS) {
        bucket |= 0xC0;
    }
    bucket |= (p2TextureFunction[0] & 1) << 4;
    bucket |= p2ConstantColour << 5;
    return bucket;
}

/* The first bit of each field in a state's key.
 * A bug of the original: the generation of texture coordinates shares a bit with the texture function, so with a function
 * whose lowest bit is set, settings that differ in that bit only make the same key. */
enum {
    P2_KEY_PRIMITIVE = 0,               /* in the first half */
    P2_KEY_TEXGEN = 3,
    P2_KEY_TEXTURE_FUNCTION = 4,
    P2_KEY_FOG = 6,
    P2_KEY_SPRITE = 8,
    P2_KEY_POLYGON_MODE = 15,
    P2_KEY_VU0_PROGRAM = 17,
    P2_KEY_BLEND_WEIGHTS = 21,
    P2_KEY_BLEND_MATRICES = 23,
    P2_KEY_VERTEX_FORMAT = 31,
    P2_KEY_COLOUR_SCALE = 37,
    P2_KEY_POINT_LIGHTS = 0,            /* in the second half */
    P2_KEY_COLOUR_MATERIAL = 4,
    P2_KEY_LIGHT_VARIANT = 7,
    P2_KEY_LIGHTS = 27
};
#define P2_KEY_FIELD(value, bits, first) ((long long)((value) & ((1 << (bits)) - 1)) << (first))

/* What a sprite's field has beside the size mode. */
#define P2_SPRITES_TURNED 8
#define P2_SPRITES_WITHOUT_LIFETIME 16

/* Packs what the VU1 programs depend on besides the capabilities into the two halves of a key: the draw
 * state into the first, the lights into the second. */
static inline void p2MakeStateKey(long long *key) {
    unsigned int flags = p2ProgramFlags[p2CurrentProgram];
    int textured = (flags >> P2_CAP_TEXTURE) & 1;
    int fog = (flags >> P2_CAP_FOG) & 1;
    int sprite = p2CurrentPrimitive == P2_PRIM_SPRITE;
    int texgen = (flags >> P2_CAP_TEXGEN) & 1;
    int arrayFormat = (flags >> P2_CAP_ARRAY_FORMAT) & 1;
    int lighting = (flags >> P2_CAP_LIGHTING) & 1;
    int vertexBlend = (flags >> P2_CAP_VERTEX_BLEND) & 1;
    key[0] = P2_KEY_FIELD(p2PolygonMode, 2, P2_KEY_POLYGON_MODE);
    key[0] |= P2_KEY_FIELD(p2CurrentPrimitive, 4, P2_KEY_PRIMITIVE);
    key[0] |= P2_KEY_FIELD(p2ColorScalerState, 2, P2_KEY_COLOUR_SCALE);
    if (textured) {
        key[0] |= P2_KEY_FIELD(p2TextureFunction[0], 2, P2_KEY_TEXTURE_FUNCTION);
        if (texgen) {
            key[0] |= P2_KEY_FIELD(p2TexgenMode[0] | p2TexgenMode[1] << 1, 2, P2_KEY_TEXGEN);
        }
    }
    if (fog) {
        key[0] |= P2_KEY_FIELD(p2FogMode, 2, P2_KEY_FOG);
    }
    if (sprite) {
        bool counted = p2CurrentParticleFormat != 0 && p2CurrentParticleFormat->lifetimeCount > 0;

        key[0] |= P2_KEY_FIELD(p2SpriteSizeMode | (p2SpriteRotations == 0 ? 0 : P2_SPRITES_TURNED) |
                                   (counted ? 0 : P2_SPRITES_WITHOUT_LIFETIME), 5, P2_KEY_SPRITE);
    }
    if (arrayFormat) {
        key[0] |= P2_KEY_FIELD(p2Vu0Program, 4, P2_KEY_VU0_PROGRAM);
    }
    if (lighting) {
        long long *lights = &key[1];

        *lights = P2_KEY_FIELD(p2LightingVariantKey, 20, P2_KEY_LIGHT_VARIANT);
        *lights |= P2_KEY_FIELD(p2GetActiveLightCount(), 4, P2_KEY_LIGHTS);
        *lights |= P2_KEY_FIELD(p2GetActivePointLightCount(), 4, P2_KEY_POINT_LIGHTS);
        *lights |= P2_KEY_FIELD(p2LightingMode, 3, P2_KEY_COLOUR_MATERIAL);
    } else {
        key[1] = 0;
    }
    if (vertexBlend) {
        key[0] |= P2_KEY_FIELD(p2BlendMatrixCount, 8, P2_KEY_BLEND_MATRICES);
        key[0] |= P2_KEY_FIELD(p2BlendWeightCount, 2, P2_KEY_BLEND_WEIGHTS);
    }
    if ((p2VertexFormat & P2_FORMAT_RECORDING) || arrayFormat) {
        key[0] |= P2_KEY_FIELD(p2VertexFormat, 6, P2_KEY_VERTEX_FORMAT);
    }
}

/* Sends the lights and the blend matrices again when function table 0 gets another length that moves them. */
static inline void p2ResendBehindFunctionTable(const int &size) {
    if ((p2FunctionTableSizes[0] > P2_VU_FUNCTION_TABLE_ENTRIES || size > P2_VU_FUNCTION_TABLE_ENTRIES) &&
        p2FunctionTableSizes[0] != size) {
        p2DirtyFlags |= P2_DIRTY_BLEND_MATRICES | P2_DIRTY_LIGHTS;
    }
}

/* Looks for the current drawing state among those drawn before. What a state sends to VU1 (the addresses of its
 * programs, GIF tags, the layout of the buffers) takes long to work out, so the cache keeps it in packets. On a hit
 * those are copied into the VIF1 packet, and what else depends on the entry is marked to be sent again; the result says
 * whether that was all (P2_STATE_CACHE_SENT) or the programs have to be looked up again (P2_STATE_CACHE_STALE). After a
 * miss everything is dirty, and p2StoreStateCacheEntry makes the entry. Display lists do not use the cache. */
enum p2StateCacheState p2LookupStateCacheEntry(void) {
    enum p2StateCacheState result;
    int multipass;
    int bucket;
    p2StateCacheEntry *entry;
    unsigned int flags;
    long long bucketBit;
    long long *staleBuckets;
    __int128 key;
    p2StateCacheEntry *staleEntry;
    p2PacketQuad *packet;
    unsigned int i;

    flags = p2GetProgramFlags();
    multipass = (flags >> P2_CAP_MULTIPASS) & 1;
    result = P2_STATE_CACHE_MISS;
    if (p2DisplayListMode != 0) {
        p2CurrentStateCacheEntry = 0;
        return P2_STATE_CACHE_MISS;
    }
    bucket = p2StateCacheBucket(flags);
    p2MakeStateKey((long long *)&key);
    entry = p2StateCache[bucket];
    staleBuckets = &p2StaleStateBuckets[bucket >> P2_BUCKETS_PER_WORD_LOG2];
    bucketBit = (long long)1 << (bucket & ((1 << P2_BUCKETS_PER_WORD_LOG2) - 1));
    /* p2InvalidateStateCache only marks the buckets; the entries get it here, when they are needed. */
    if (bucketBit & *staleBuckets) {
        for (staleEntry = entry; staleEntry != 0; staleEntry = staleEntry->next) {
            staleEntry->state = P2_STATE_CACHE_STALE;
        }
        *staleBuckets &= ~bucketBit;
    }
    for (; entry != 0; entry = entry->next) {
        if (entry->programFlags == flags && ((long long *)&entry->key)[0] == ((long long *)&key)[0] &&
            ((long long *)&entry->key)[1] == ((long long *)&key)[1]) {
            int same = 1;

            /* the key knows nothing of the other passes of a multipass draw */
            if (((p2GetProgramFlags() >> P2_CAP_MULTIPASS) & 1) &&
                ((entry->programFlags >> P2_CAP_MULTIPASS) & 1)) {
                if (entry->extraPassCount != p2ExtraPassCount) {
                    same = 0;
                } else {
                    for (int i = 0; i < (int)(sizeof(p2PassState) / sizeof(long long)); i++) {
                        if (((long long *)&entry->passState)[i] != ((long long *)&p2CurrentPassState)[i]) {
                            same = 0;
                            break;
                        }
                    }
                }
            }
            if (same) {
                if (entry->state == P2_STATE_CACHE_STALE) {
                    /* The entry still knows which programs it uses, but not where they are. */
                    int count = entry->functionTableSizes[0] + entry->functionTableSizes[1];

                    for (int i = 0; i < count; i++) {
                        p2FunctionTables[i] = entry->functionTableIds[i];
                    }
                    for (int i = 0; i < entry->functionTableSizes[2]; i++) {
                        p2LightingFunctions[i] = entry->lightingFunctionIds[i];
                    }
                    p2ResendBehindFunctionTable(entry->functionTableSizes[0]);
                    p2FunctionTableSizes[0] = entry->functionTableSizes[0];
                    p2FunctionTableSizes[1] = entry->functionTableSizes[1];
                    p2FunctionTableSizes[2] = entry->functionTableSizes[2];
                    for (int i = 0; i < P2_STATE_GIF_TAGS; i++) {
                        p2SentGifTags[i].quad = entry->gifTags[i];
                    }
                    if (multipass) {
                        p2DirtyFlags |= P2_DIRTY_PASSES;
                    }
                    p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_LIGHTING_FUNCTIONS | P2_DIRTY_GIF_TAGS;
                }
                result = (enum p2StateCacheState)entry->state;
                break;
            }
        }
    }
    if (entry != 0) {
        if (p2CurrentStateCacheEntry != entry) {
            p2CurrentStateCacheEntry = entry;
            /* the layout of the buffers in VU1 memory */
            if (p2VuBuffers.blendMatrices != entry->vuBuffers[P2_VU_BUFFER_BLEND_MATRICES]) {
                p2DirtyFlags |= P2_DIRTY_BLEND_MATRICES;
            }
            if (p2VuBuffers.lighting != entry->vuBuffers[P2_VU_BUFFER_LIGHTING]) {
                p2DirtyFlags |= P2_DIRTY_LIGHTS;
            }
            for (i = 0; i < P2_STATE_LAYOUT_QWC; i++) {
                ((long long *)&p2VuBuffers)[i] = ((long long *)entry->vuBuffers)[i];
            }
            packet = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
            p2StateCacheTag.qwc = P2_STATE_LAYOUT_QWC;
            (packet++)->tag = p2StateCacheTag;
            for (i = 0; i < P2_STATE_LAYOUT_QWC; i++) {
                (packet++)->quad = entry->vuBufferLayout[i];
            }
            /* the same double buffer: no wait for the GIF, and no VIF OFFSET, which would restart it. These are the first and
             * the last code of the layout just written. */
            if (p2VifOffset == entry->vuBuffers[P2_VU_BUFFER_OFFSET] && p2VifBase == entry->vuBuffers[P2_VU_BUFFER_BASE]) {
                packet[-P2_STATE_LAYOUT_QWC].code[0] = p2StateCacheFlushe;
                packet[-1].code[3] = p2StateCacheNop;
            }
            p2VifBase = entry->vuBuffers[P2_VU_BUFFER_BASE];
            p2VifOffset = entry->vuBuffers[P2_VU_BUFFER_OFFSET];
            /* the programs' addresses and the GIF tags, or only the tags, as the addresses are not known */
            if (result == P2_STATE_CACHE_SENT) {
                p2StateCacheTag.qwc = entry->functionTablesQwc + P2_STATE_TABLES_HEAD_QWC;
                (packet++)->tag = p2StateCacheTag;
                for (i = 0; i < entry->functionTablesQwc + P2_STATE_TABLES_HEAD_QWC; i++) {
                    (packet++)->quad = (&entry->lightingFunctionsCode)[i];
                }
                if (multipass) {
                    p2StateCacheTag.qwc = entry->extraPassCount + P2_PASS_SETUP_QWC;
                    (packet++)->tag = p2StateCacheTag;
                    for (unsigned int i = 0; i < entry->extraPassCount + P2_PASS_SETUP_QWC; i++) {
                        (packet++)->quad = entry->packet[i];
                    }
                }
            } else if (entry->spriteBits != p2VuProgramSpriteBits || multipass) {
                p2DirtyFlags &= ~P2_DIRTY_GIF_TAGS;
                p2VuProgramSpriteBits = entry->spriteBits;
                p2StateCacheTag.qwc = P2_STATE_GIF_TAGS;
                (packet++)->tag = p2StateCacheTag;
                for (i = 0; i < P2_STATE_GIF_TAGS; i++) {
                    (packet++)->quad = entry->gifTags[i];
                }
            }
            p2EndVif1Write(packet->word);
        }
        if (entry->lightingBits != p2VuProgramLightingBits) {
            p2VuProgramLightingBits = entry->lightingBits;
            p2LightCalcPending = 1;
            p2DirtyFlags |= P2_DIRTY_LIGHTING_FUNCTIONS;
        }
        p2VertexArrayMask = p2CurrentStateCacheEntry->vertexArrayMask;
        p2VertexFormat = entry->vertexFormat;
        p2StatMask = entry->statMask;
        p2ResendBehindFunctionTable(entry->functionTableSizes[0]);
        p2FunctionTableSizes[0] = entry->functionTableSizes[0];
    } else {
        p2CurrentStateCacheEntry = 0;
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_LIGHTING_FUNCTIONS | P2_DIRTY_GIF_TAGS |
                        P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_VU_BUFFERS | P2_DIRTY_PASSES;
    }
    return result;
}

/* Keeps what was just sent for the current drawing state, so that p2LookupStateCacheEntry finds it the next time. After a
 * miss the state gets a new entry in its bucket. An entry that is new gets all of it, one that was stale only the packets,
 * as they are what had changed: where the programs are. */
void p2StoreStateCacheEntry(void) {
    int multipass = (p2GetProgramFlags() >> P2_CAP_MULTIPASS) & 1;
    int i;

    if (p2CurrentStateCacheEntry == 0) {
        int bucket = p2StateCacheBucket(p2GetProgramFlags());

        if (p2FreeStateCacheEntries == 0) {
            p2GrowPool(P2_POOL_STATE_CACHE, &p2FreeStateCacheEntries);
        }
        p2StateCacheEntry *entry = p2FreeStateCacheEntries;
        p2FreeStateCacheEntries = entry->next;
        entry->packet = 0;
        p2CurrentStateCacheEntry = entry;
        if (entry != 0) {
            entry->state = P2_STATE_CACHE_MISS;
            p2CurrentStateCacheEntry->bucket = bucket;
            p2CurrentStateCacheEntry->next = p2StateCache[bucket];
            p2StateCache[bucket] = p2CurrentStateCacheEntry;
            p2MakeStateKey((long long *)&p2CurrentStateCacheEntry->key);
            p2CurrentStateCacheEntry->extraPassCount = p2ExtraPassCount;
            if (multipass) {
                p2CurrentStateCacheEntry->passState = p2CurrentPassState;
            }
            p2CurrentStateCacheEntry->vertexArrayMask = p2VertexArrayMask;
        }
    }
    if (p2CurrentStateCacheEntry != 0) {
        if (p2CurrentStateCacheEntry->state == P2_STATE_CACHE_MISS) {
            p2CurrentStateCacheEntry->programFlags = p2GetProgramFlags();
            p2MakeStateKey((long long *)&p2CurrentStateCacheEntry->key);
            p2CurrentStateCacheEntry->primitive = p2CurrentPrimitive;
            p2CurrentStateCacheEntry->lightingBits = p2VuProgramLightingBits;
            p2CurrentStateCacheEntry->spriteBits = p2VuProgramSpriteBits;
            p2CurrentStateCacheEntry->vertexFormat = p2VertexFormat;
            int count = p2FunctionTableSizes[0] + p2FunctionTableSizes[1];
            for (i = 0; i < count; i++) {
                p2CurrentStateCacheEntry->functionTableIds[i] = p2FunctionTables[i];
            }
            for (i = 0; i < p2FunctionTableSizes[2]; i++) {
                p2CurrentStateCacheEntry->lightingFunctionIds[i] = p2LightingFunctions[i];
            }
            p2CurrentStateCacheEntry->functionTableSizes[0] = p2FunctionTableSizes[0];
            p2CurrentStateCacheEntry->functionTableSizes[1] = p2FunctionTableSizes[1];
            p2CurrentStateCacheEntry->functionTableSizes[2] = p2FunctionTableSizes[2];
            for (i = 0; i < P2_STATE_GIF_TAGS; i++) {
                p2CurrentStateCacheEntry->gifTags[i] = p2SentGifTags[i].quad;
            }
            unsigned int flags = p2GetProgramFlags();
            int separatePrograms = (flags >> P2_CAP_SEPARATE_PROGRAMS) & 1;
            int lighting = (flags >> P2_CAP_LIGHTING) & 1;
            int normals = p2VertexArrayMask & (P2_BIT(P2_FEATURE_INFINITE_LIGHTS) | P2_BIT(P2_FEATURE_LOCAL_OBJECT_LIGHTS));
            int vertexBlend = p2VertexArrayMask & P2_BIT(P2_FEATURE_VERTEX_BLEND);
            p2CurrentStateCacheEntry->statMask = 0;
            if (!((flags >> P2_CAP_VIEWPORT_CLIPPING) & 1) && !separatePrograms) {
                p2CurrentStateCacheEntry->statMask |= P2_STAT_FAST_PATH;
            }
            if (lighting) {
                p2CurrentStateCacheEntry->statMask |= P2_STAT_LIT_PATH;
            }
            if (lighting && normals) {
                p2CurrentStateCacheEntry->statMask |= P2_STAT_FAST_LIT_PATH;
            }
            if (vertexBlend) {
                p2CurrentStateCacheEntry->statMask |= P2_STAT_VU1_BLEND;
            }
            if (multipass) {
                p2CurrentStateCacheEntry->statMask |= P2_STAT_VU1_MULTIPASS;
            }
            p2StatMask = p2CurrentStateCacheEntry->statMask;
            for (i = 0; i < P2_VU_BUFFER_WORDS; i++) {
                p2CurrentStateCacheEntry->vuBuffers[i] = ((short *)&p2VuBuffers)[i];
            }
            p2CurrentStateCacheEntry->vuBufferLayout[0] = p2SentVuBufferLayout[0];
            p2CurrentStateCacheEntry->vuBufferLayout[1] = p2SentVuBufferLayout[1];
            p2CurrentStateCacheEntry->vuBufferLayout[2] = p2SentVuBufferLayout[2];
        }
        p2CurrentStateCacheEntry->lightingFunctionsCode = p2SentLightingFunctionsCode;
        p2CurrentStateCacheEntry->lightingFunctions = p2SentLightingFunctions;
        p2CurrentStateCacheEntry->functionTablesQwc = p2SentFunctionTablesQwc;
#if VERSION >= VERSION_EUR
        int qwc = p2SentFunctionTablesQwc;
        for (i = 0; i < qwc; i++) {
#else
        for (i = 0; i < p2SentFunctionTablesQwc; i++) {
#endif
            p2CurrentStateCacheEntry->functionTables[i] = p2SentFunctionTables[i];
        }
        if (multipass) {
            if (p2CurrentStateCacheEntry->packet == 0) {
                int room = p2MultiPassBlockSize - p2StateCachePacketsUsed;
                char *ownsPacket = &p2CurrentStateCacheEntry->ownsPacket;

                *ownsPacket = 0;
                if (p2StateCachePacketArena == 0 || room < p2ExtraPassCount + P2_PASS_SETUP_QWC) {
                    p2GrowPool(P2_POOL_MULTIPASS, &p2StateCachePacketArena);
                    p2StateCachePacketsUsed = 0;
                    *ownsPacket = 1;
                }
                __int128 *packet = p2StateCachePacketArena + p2StateCachePacketsUsed;
                p2StateCachePacketsUsed += p2ExtraPassCount + P2_PASS_SETUP_QWC;
                p2CurrentStateCacheEntry->packet = packet;
            }
            for (int i = 0; i < p2ExtraPassCount + P2_PASS_SETUP_QWC; i++) {
                p2CurrentStateCacheEntry->packet[i] = p2SentPassSetup[i];
            }
        } else {
            p2CurrentStateCacheEntry->ownsPacket = 0;
            p2CurrentStateCacheEntry->packet = 0;
        }
        p2CurrentStateCacheEntry->state = P2_STATE_CACHE_SENT;
    }
}

void p2InvalidateStateCache(void) {
    p2StaleStateBuckets[0] = -1;
    p2StaleStateBuckets[1] = -1;
    p2StaleStateBuckets[2] = -1;
    p2StaleStateBuckets[3] = -1;
}
