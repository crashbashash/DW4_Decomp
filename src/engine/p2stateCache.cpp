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

/* A bit for each bucket whose entries are to be marked stale before they are looked at again. */
extern long long p2StaleStateBuckets[P2_STATE_CACHE_BUCKETS / 64];
/* The block multipass setup packets are taken from, and how many of its quadwords are taken. */
extern __int128 *p2StateCachePacketArena;
extern int p2StateCachePacketsUsed;
extern p2VifCode p2StateCacheFlushe;
extern p2DmaTag p2StateCacheTag;
extern p2VifCode p2StateCacheNop;

void p2InitStateCache(void) {
    int bucket;

    bucket = 0;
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

/* Packs what the VU1 programs depend on besides the capabilities into the two halves of a key: the draw
 * state into the first, the lights into the second. */
static inline void p2MakeStateKey(long long *key) {
    /* matching construct: register order of retail — the order of the declarations */
    int textured;
    int fog;
    int sprite;
    int combine;
    int lighting;
    int arrayFormat;
    int vertexBlend;
    unsigned int flags;

    flags = p2ProgramFlags[p2CurrentProgram];
    textured = (flags >> P2_CAP_TEXTURE) & 1;
    sprite = p2CurrentPrimitive == P2_PRIM_SPRITE;
    fog = (flags >> P2_CAP_FOG) & 1;
    combine = (flags >> P2_CAP_TEXTURE_COMBINE) & 1;
    arrayFormat = (flags >> P2_CAP_ARRAY_FORMAT) & 1;
    lighting = (flags >> P2_CAP_LIGHTING) & 1;
    vertexBlend = (flags >> P2_CAP_VERTEX_BLEND) & 1;
    key[0] = (long long)(p2PolygonMode & 3) << 15;
    key[0] |= (long long)(p2CurrentPrimitive & 0xF);
    key[0] |= (long long)(p2ColorScalerState & 3) << 37;
    if (textured) {
        key[0] |= (long long)(p2TextureFunction[0] & 3) << 4;
        if (combine) {
            key[0] |= (long long)((p2TextureCombineMode[0] | p2TextureCombineMode[1] << 1) & 3) << 3;
        }
    }
    if (fog) {
        key[0] |= (long long)(p2FogMode & 3) << 6;
    }
    if (sprite) {
        bool counted = p2CurrentParticleFormat != 0 && p2CurrentParticleFormat->lifetimeCount > 0;

        key[0] |= (long long)((p2SpriteSizeMode | (p2SpriteBytes == 0 ? 0 : 8) | (counted ? 0 : 16)) & 0x1F) << 8;
    }
    if (arrayFormat) {
        key[0] |= (long long)(p2Vu0Program & 0xF) << 17;
    }
    if (lighting) {
        long long *lights = &key[1];

        *lights = (long long)(p2NormalArraySource & 0xFFFFF) << 7;
        *lights |= (long long)(p2GetActiveLightCount() & 0xF) << 27;
        *lights |= (long long)(p2GetActivePointLightCount() & 0xF);
        *lights |= (long long)(p2LightingMode & 7) << 4;
    } else {
        key[1] = 0;
    }
    if (vertexBlend) {
        key[0] |= (long long)(p2BlendMatrixCount & 0xFF) << 23;
        key[0] |= (long long)(p2BlendWeightCount & 3) << 21;
    }
    if ((p2VertexFormat & P2_FORMAT_RECORDING) || arrayFormat) {
        key[0] |= (long long)(p2VertexFormat & 0x3F) << 31;
    }
}

enum p2StateCacheState p2LookupStateCacheEntry(void) {
    enum p2StateCacheState found;
    int multipass;
    int bucket;
    p2StateCacheEntry *entry;
    unsigned int flags;
    long long bit;
    long long *stale;
    __int128 key;
    p2StateCacheEntry *other;
    __int128 *p;
    unsigned int i;

    flags = p2GetProgramFlags();
    multipass = (flags >> P2_CAP_MULTIPASS) & 1;
    found = P2_STATE_CACHE_MISS;
    if (p2DisplayListMode != 0) {
        p2CurrentStateCacheEntry = 0;
        return P2_STATE_CACHE_MISS;
    }
    bucket = p2StateCacheBucket(flags);
    p2MakeStateKey((long long *)&key);
    entry = p2StateCache[bucket];
    stale = &p2StaleStateBuckets[bucket >> 6];
    bit = (long long)1 << (bucket & 0x3F);
    if (bit & *stale) {
        for (other = entry; other != 0; other = other->next) {
            other->state = P2_STATE_CACHE_STALE;
        }
        *stale &= ~bit;
    }
    for (; entry != 0; entry = entry->next) {
        if (entry->programFlags == flags && ((long long *)&entry->key)[0] == ((long long *)&key)[0] &&
            ((long long *)&entry->key)[1] == ((long long *)&key)[1]) {
            int same = 1;

            if (((p2GetProgramFlags() >> P2_CAP_MULTIPASS) & 1) &&
                ((entry->programFlags >> P2_CAP_MULTIPASS) & 1)) {
                if (entry->extraPassCount != p2ExtraPassCount) {
                    same = 0;
                } else {
                    for (int i = 0; i < (int)(sizeof(p2PassState) / 8); i++) {
                        if (((long long *)&entry->passState)[i] != ((long long *)&p2CurrentPassState)[i]) {
                            same = 0;
                            break;
                        }
                    }
                }
            }
            if (same) {
                if (entry->state == P2_STATE_CACHE_STALE) {
                    int count = entry->functionTableSizes[0] + entry->functionTableSizes[1];

                    for (int i = 0; i < count; i++) {
                        p2FunctionTables[i] = entry->functionTableIds[i];
                    }
                    for (int i = 0; i < entry->functionTableSizes[2]; i++) {
                        p2LightingFunctions[i] = entry->lightingFunctionIds[i];
                    }
                    if ((p2FunctionTableSizes[0] > 12 || entry->functionTableSizes[0] > 12) &&
                        p2FunctionTableSizes[0] != entry->functionTableSizes[0]) {
                        p2DirtyFlags |= P2_DIRTY_BLEND_MATRICES | P2_DIRTY_LIGHTS;
                    }
                    p2FunctionTableSizes[0] = entry->functionTableSizes[0];
                    p2FunctionTableSizes[1] = entry->functionTableSizes[1];
                    p2FunctionTableSizes[2] = entry->functionTableSizes[2];
                    for (int i = 0; i < 2; i++) {
                        p2SentGifTags[i].quad = entry->gifTags[i];
                    }
                    if (multipass) {
                        p2DirtyFlags |= P2_DIRTY_PASSES;
                    }
                    p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_LIGHTING_FUNCTIONS | P2_DIRTY_GIF_TAGS;
                }
                found = (enum p2StateCacheState)entry->state;
                break;
            }
        }
    }
    if (entry != 0) {
        if (p2CurrentStateCacheEntry != entry) {
            p2CurrentStateCacheEntry = entry;
            if (p2VuBuffers.blendMatrices != entry->vuBuffers[8]) {
                p2DirtyFlags |= P2_DIRTY_BLEND_MATRICES;
            }
            if (p2VuBuffers.lighting != entry->vuBuffers[7]) {
                p2DirtyFlags |= P2_DIRTY_LIGHTS;
            }
            for (i = 0; i < 3; i++) {
                ((long long *)&p2VuBuffers)[i] = ((long long *)entry->vuBuffers)[i];
            }
            p = (__int128 *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
            p2StateCacheTag.qwc = 3;
            *(p2DmaTag *)p++ = p2StateCacheTag;
            for (i = 0; i < 3; i++) {
                *p++ = entry->vuBufferLayout[i];
            }
            /* the same double buffer: no wait for the GIF, and no VIF OFFSET, which would restart it */
            if (p2VifOffset == entry->vuBuffers[10] && p2VifBase == entry->vuBuffers[9]) {
                ((p2VifCode *)p)[-12] = p2StateCacheFlushe;
                ((p2VifCode *)p)[-1] = p2StateCacheNop;
            }
            p2VifBase = entry->vuBuffers[9];
            p2VifOffset = entry->vuBuffers[10];
            if (found == P2_STATE_CACHE_SENT) {
                p2StateCacheTag.qwc = entry->functionTablesQwc + 4;
                *(p2DmaTag *)p++ = p2StateCacheTag;
                for (i = 0; i < entry->functionTablesQwc + 4; i++) {
                    *p++ = (&entry->lightingFunctionsCode)[i];
                }
                if (multipass) {
                    p2StateCacheTag.qwc = entry->extraPassCount + 3;
                    *(p2DmaTag *)p++ = p2StateCacheTag;
                    for (unsigned int i = 0; i < entry->extraPassCount + 3; i++) {
                        *p++ = entry->packet[i];
                    }
                }
            } else if (entry->spriteBits != p2VuProgramSpriteBits || multipass) {
                p2DirtyFlags &= ~P2_DIRTY_GIF_TAGS;
                p2VuProgramSpriteBits = entry->spriteBits;
                p2StateCacheTag.qwc = 2;
                *(p2DmaTag *)p++ = p2StateCacheTag;
                for (i = 0; i < 2; i++) {
                    *p++ = entry->gifTags[i];
                }
            }
            p2EndVif1Write((unsigned int *)p);
        }
        if (entry->lightingBits != p2VuProgramLightingBits) {
            p2VuProgramLightingBits = entry->lightingBits;
            p2LightCalcPending = 1;
            p2DirtyFlags |= P2_DIRTY_LIGHTING_FUNCTIONS;
        }
        p2VertexArrayMask = p2CurrentStateCacheEntry->vertexArrayMask;
        p2VertexFormat = entry->vertexFormat;
        p2StatMask = entry->statMask;
        if ((p2FunctionTableSizes[0] > 12 || entry->functionTableSizes[0] > 12) &&
            p2FunctionTableSizes[0] != entry->functionTableSizes[0]) {
            p2DirtyFlags |= P2_DIRTY_BLEND_MATRICES | P2_DIRTY_LIGHTS;
        }
        p2FunctionTableSizes[0] = entry->functionTableSizes[0];
    } else {
        p2CurrentStateCacheEntry = 0;
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_LIGHTING_FUNCTIONS | P2_DIRTY_GIF_TAGS |
                        P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_VU_BUFFERS | P2_DIRTY_PASSES;
    }
    return found;
}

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
            int count;
            /* matching construct: register order of retail — the order of the four flags */
            int separatePrograms;
            int lighting;
            int normals;
            int vertexBlend;
            unsigned int flags;

            p2CurrentStateCacheEntry->programFlags = p2GetProgramFlags();
            p2MakeStateKey((long long *)&p2CurrentStateCacheEntry->key);
            p2CurrentStateCacheEntry->primitive = p2CurrentPrimitive;
            p2CurrentStateCacheEntry->lightingBits = p2VuProgramLightingBits;
            p2CurrentStateCacheEntry->spriteBits = p2VuProgramSpriteBits;
            p2CurrentStateCacheEntry->vertexFormat = p2VertexFormat;
            count = p2FunctionTableSizes[0] + p2FunctionTableSizes[1];
            for (i = 0; i < count; i++) {
                p2CurrentStateCacheEntry->functionTableIds[i] = p2FunctionTables[i];
            }
            for (i = 0; i < p2FunctionTableSizes[2]; i++) {
                p2CurrentStateCacheEntry->lightingFunctionIds[i] = p2LightingFunctions[i];
            }
            p2CurrentStateCacheEntry->functionTableSizes[0] = p2FunctionTableSizes[0];
            p2CurrentStateCacheEntry->functionTableSizes[1] = p2FunctionTableSizes[1];
            p2CurrentStateCacheEntry->functionTableSizes[2] = p2FunctionTableSizes[2];
            for (i = 0; i < 2; i++) {
                p2CurrentStateCacheEntry->gifTags[i] = p2SentGifTags[i].quad;
            }
            flags = p2GetProgramFlags();
            normals = p2VertexArrayMask & 0x180;
            vertexBlend = p2VertexArrayMask & 4;
            p2CurrentStateCacheEntry->statMask = 0;
            separatePrograms = (flags >> P2_CAP_SEPARATE_PROGRAMS) & 1;
            lighting = (flags >> P2_CAP_LIGHTING) & 1;
            if (!((flags >> P2_CAP_VIEWPORT_CLIPPING) & 1) && !separatePrograms) {
                p2CurrentStateCacheEntry->statMask |= 1;
            }
            if (lighting) {
                p2CurrentStateCacheEntry->statMask |= 2;
            }
            if (lighting && normals) {
                p2CurrentStateCacheEntry->statMask |= 4;
            }
            if (vertexBlend) {
                p2CurrentStateCacheEntry->statMask |= 8;
            }
            if (multipass) {
                p2CurrentStateCacheEntry->statMask |= 0x10;
            }
            p2StatMask = p2CurrentStateCacheEntry->statMask;
            for (i = 0; i < 12; i++) {
                p2CurrentStateCacheEntry->vuBuffers[i] = ((short *)&p2VuBuffers)[i];
            }
            p2CurrentStateCacheEntry->vuBufferLayout[0] = p2SentVuBufferLayout[0];
            p2CurrentStateCacheEntry->vuBufferLayout[1] = p2SentVuBufferLayout[1];
            p2CurrentStateCacheEntry->vuBufferLayout[2] = p2SentVuBufferLayout[2];
        }
        p2CurrentStateCacheEntry->lightingFunctionsCode = p2SentLightingFunctionsCode;
        p2CurrentStateCacheEntry->lightingFunctions = p2SentLightingFunctions;
        p2CurrentStateCacheEntry->functionTablesQwc = p2SentFunctionTablesQwc;
        for (i = 0; i < p2SentFunctionTablesQwc; i++) {
            p2CurrentStateCacheEntry->functionTables[i] = p2SentFunctionTables[i];
        }
        if (multipass) {
            if (p2CurrentStateCacheEntry->packet == 0) {
                int room = p2MultiPassBlockSize - p2StateCachePacketsUsed;
                char *ownsPacket = &p2CurrentStateCacheEntry->ownsPacket;
                __int128 *packet;

                *ownsPacket = 0;
                if (p2StateCachePacketArena == 0 || room < p2ExtraPassCount + 3) {
                    p2GrowPool(P2_POOL_MULTIPASS, &p2StateCachePacketArena);
                    p2StateCachePacketsUsed = 0;
                    *ownsPacket = 1;
                }
                packet = p2StateCachePacketArena + p2StateCachePacketsUsed;
                p2StateCachePacketsUsed += p2ExtraPassCount + 3;
                p2CurrentStateCacheEntry->packet = packet;
            }
            for (int i = 0; i < p2ExtraPassCount + 3; i++) {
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
