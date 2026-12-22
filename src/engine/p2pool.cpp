#include "dw4/p2/p2core.h"
#include "dw4/p2/p2dma.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2pool.h"
#include "dw4/p2/p2swap.h"
#include "dw4/p2/p2stateCache.h"
#include "dw4/p2/p2texture.h"
#include "dw4/core/igMemory.h"
#include "dw4/sony/libkernl.h"
#include "dw4/core/igMemoryPoolHandles.h"

/* records per block, by kind */
int p2ImageBlockSize = 32;
int p2TextureBlockSize = 1000;
int p2FinishBlockSize = 32;
int p2DmaPredicateBlockSize = 32;
int p2DmaCompletionBlockSize = 32;
int p2StateCacheBlockSize = 10;
int p2MultiPassBlockSize = 32;
int p2DisplayListBlockSize = 32;

/* records allocated so far, by kind */
int p2ImageRecords;
int p2TextureRecords;
int p2FinishRecords;
int p2DmaPredicateRecords;
int p2DmaCompletionRecords;
int p2StateCacheRecords;
int p2MultiPassRecords;
int p2DisplayListRecords;
int p2DmaPacketsAllocated[P2_DMA_CHANNEL_COUNT];

/* a channel whose packets come from one block only, and whether it has had it */
int p2DmaPoolFixedVif1;
int p2DmaPoolFixedGif;
int p2DmaPoolGrownVif1;
int p2DmaPoolGrownGif;

void p2ResetDmaPacketCount(int channel) {
    switch (channel) {
    case P2_DMA_VIF0:
        p2DmaPacketsAllocated[P2_DMA_VIF0] = 0;
        break;
    case P2_DMA_VIF1:
        p2DmaPacketsAllocated[P2_DMA_VIF1] = 0;
        break;
    case P2_DMA_GIF:
        p2DmaPacketsAllocated[P2_DMA_GIF] = 0;
        break;
    }
}

void p2SetPoolSize(int type, int size) {
    switch (type) {
    case P2_POOL_DISPLAY_LIST:
        p2DisplayListBlockSize = size;
        return;
    case P2_POOL_STATE_CACHE:
        p2StateCacheBlockSize = size;
        return;
    case P2_POOL_MULTIPASS:
        p2MultiPassBlockSize = size;
        return;
    case P2_POOL_IMAGE:
        p2ImageBlockSize = size;
        return;
    case P2_POOL_TEXTURE:
        p2TextureBlockSize = size;
        return;
    case P2_POOL_DMA_PREDICATE:
        p2DmaPredicateBlockSize = size;
        return;
    case P2_POOL_DMA_COMPLETION:
        p2DmaCompletionBlockSize = size;
        return;
    case P2_POOL_FINISH:
        p2FinishBlockSize = size;
        return;
    case P2_POOL_DMA_BUFFER_VIF0:
        p2DmaPacketCount[P2_DMA_VIF0] = size;
        p2DmaPacketsAllocated[P2_DMA_VIF0] = 0;
        return;
    case P2_POOL_DMA_BUFFER_VIF1:
        p2DmaPacketCount[P2_DMA_VIF1] = size;
        p2DmaPacketsAllocated[P2_DMA_VIF1] = 0;
        return;
    case P2_POOL_DMA_BUFFER_GIF:
        p2DmaPacketCount[P2_DMA_GIF] = size;
        p2DmaPacketsAllocated[P2_DMA_GIF] = 0;
        return;
    case P2_POOL_DMA_BUFFER_VIF0_SIZE:
        p2DmaPacketSizes[P2_DMA_VIF0].size = size;
        return;
    case P2_POOL_DMA_BUFFER_VIF1_SIZE:
        p2DmaPacketSizes[P2_DMA_VIF1].size = size;
        return;
    case P2_POOL_DMA_BUFFER_GIF_SIZE:
        p2DmaPacketSizes[P2_DMA_GIF].size = size;
    default:
        return;
    }
}

/* Allocates a block of blockSize records and links it onto a free list an interrupt handler returns records to: the
 * records are linked first and spliced in with interrupts disabled. The first record keeps the block's allocation
 * (memory) for p2FreePool. */
template <class T>
static inline void p2GrowSharedFreeList(T **freeList, const int &blockSize) {
    T *block = (T *)Memory_AllocateAligned16(blockSize * sizeof(T), kIGMemoryPoolHandleHandlesID);
    T *record = block;
    T *head = 0;
    for (int i = 0; i < blockSize; i++) {
        record->memory = 0;
        record->next = head;
        head = record;
        record++;
    }
    T *tail = (T *)(block->memory = block);
    DIntr();
    tail->next = *freeList;
    *freeList = head;
    EIntr();
}

/* A packet's soft limit, in quadwords; nothing reads it. */
#define P2_DMA_SOFT_LIMIT_QWC 0x600

/* Allocates a block of records of one kind and links it onto the kind's free list, *freeList. The first
 * record of a block keeps the block's allocation (memory) for p2FreePool. The DMA kinds instead build a
 * ring of packets and splice it into the channel's ring behind the current packet; a channel whose pool
 * is fixed grows only once. The multipass records are 16 bytes each and are not chained: freeList
 * receives the block itself. */
void p2GrowPool(int type, void *freeList) {
    /* matching construct: every case shares i and memory; with locals of its own the packet ring takes other registers for
     * its table offsets */
    void *memory;
    int i;

    switch (type) {
    case P2_POOL_MULTIPASS:
        memory = Memory_AllocateAligned16(p2MultiPassBlockSize * sizeof(__int128), kIGMemoryPoolHandleHandlesID);
        *(void **)freeList = memory;
        p2MultiPassRecords += p2MultiPassBlockSize;
        return;
    case P2_POOL_DISPLAY_LIST: {
        p2DisplayList *list;

        p2DisplayList *block = (p2DisplayList *)Memory_AllocateAligned16(p2DisplayListBlockSize * sizeof(p2DisplayList), kIGMemoryPoolHandleHandlesID);
        p2DisplayList *head = *(p2DisplayList **)freeList;
        list = block;
        for (i = 0; i < p2DisplayListBlockSize; i++) {
            list->memory = 0;
            list->next = head;
            head = list;
            list++;
        }
        block->memory = block;
        *(p2DisplayList **)freeList = head;
        p2DisplayListRecords += p2DisplayListBlockSize;
        return;
    }
    case P2_POOL_STATE_CACHE: {
        p2StateCacheEntry *entry;

        p2StateCacheEntry *block = (p2StateCacheEntry *)Memory_AllocateAligned16(p2StateCacheBlockSize * sizeof(p2StateCacheEntry), kIGMemoryPoolHandleHandlesID);
        p2StateCacheEntry *head = *(p2StateCacheEntry **)freeList;
        entry = block;
        for (i = 0; i < p2StateCacheBlockSize; i++) {
            entry->memory = 0;
            entry->packet = 0;
            entry->next = head;
            head = entry;
            entry++;
        }
        block->memory = block;
        *(p2StateCacheEntry **)freeList = head;
        p2StateCacheRecords += p2StateCacheBlockSize;
        return;
    }
    case P2_POOL_IMAGE: {
        p2Image *image;

        p2Image *block = (p2Image *)Memory_AllocateAligned16(p2ImageBlockSize * sizeof(p2Image), kIGMemoryPoolHandleHandlesID);
        p2Image *head = *(p2Image **)freeList;
        image = block;
        for (i = 0; i < p2ImageBlockSize; i++) {
            image->memory = 0;
            image->next = head;
            head = image;
            image++;
        }
        block->memory = block;
        *(p2Image **)freeList = head;
        p2ImageRecords += p2ImageBlockSize;
        return;
    }
    case P2_POOL_TEXTURE: {
        P2Texture *texture;

        P2Texture *block = (P2Texture *)Memory_AllocateAligned16(p2TextureBlockSize * sizeof(P2Texture), kIGMemoryPoolHandleHandlesID);
        P2Texture *head = *(P2Texture **)freeList;
        texture = block;
        for (i = 0; i < p2TextureBlockSize; i++) {
            texture->memory = 0;
            texture->state = P2_TEXTURE_FREE;
            texture->drawSequence = 0;
            texture->uploadSequence = 0;
            texture->next = head;
            texture->prev = 0;
            head = texture;
            texture++;
        }
        block->memory = block;
        *(P2Texture **)freeList = head;
        p2TextureRecords += p2TextureBlockSize;
        return;
    }
    case P2_POOL_DMA_PREDICATE:
        p2GrowSharedFreeList((p2DmaPredicate **)freeList, p2DmaPredicateBlockSize);
        p2DmaPredicateRecords += p2DmaPredicateBlockSize;
        return;
    case P2_POOL_DMA_COMPLETION:
        p2GrowSharedFreeList((p2DmaCompletion **)freeList, p2DmaCompletionBlockSize);
        p2DmaCompletionRecords += p2DmaCompletionBlockSize;
        return;
    case P2_POOL_FINISH:
        p2GrowSharedFreeList((p2FinishFunc **)freeList, p2FinishBlockSize);
        p2FinishRecords += p2FinishBlockSize;
        return;
    /* the three packet pools have the numbers of their DMA channels */
    case P2_POOL_DMA_BUFFER_VIF0:
    case P2_POOL_DMA_BUFFER_VIF1:
    case P2_POOL_DMA_BUFFER_GIF: {
        if (type == P2_DMA_VIF1) {
            if (p2DmaPoolGrownVif1 != 0 && p2DmaPoolFixedVif1 != 0) {
                return;
            }
            p2DmaPoolGrownVif1 = 1;
        }
        if (type == P2_DMA_GIF) {
            if (p2DmaPoolGrownGif != 0 && p2DmaPoolFixedGif != 0) {
                return;
            }
            p2DmaPoolGrownGif = 1;
        }
        memory = Memory_AllocateAligned16(p2DmaPacketCount[type] * sizeof(p2DmaPacket), kIGMemoryPoolHandleDMAID);
        if (memory == 0) {
            return;
        }
        p2DmaPacket *packet = (p2DmaPacket *)memory;
        for (i = 0; i < p2DmaPacketCount[type]; i++) {
            p2InitDmaPacket(packet, p2DmaPacketSizes[type].size, p2DmaPacketSizes[type].reserve, P2_DMA_SOFT_LIMIT_QWC);
            if (i == 0) {
                packet->blockHead = 1;
            }
            packet->next = packet + 1;
            packet++;
        }
        DIntr();
        p2DmaPacket *current = *(p2DmaPacket **)freeList;
        if (current == 0) {
            packet[-1].next = (p2DmaPacket *)memory;
            *(p2DmaPacket **)freeList = (p2DmaPacket *)memory;
        } else {
            packet[-1].next = current->next;
            current->next = (p2DmaPacket *)memory;
        }
        p2DmaFreePackets[type] += p2DmaPacketCount[type];
        EIntr();
        p2DmaPacketsAllocated[type] += p2DmaPacketCount[type];
    }
    }
}

int p2GetPoolAllocated(unsigned int type) {
    switch (type) {
    case P2_POOL_STATE_CACHE:
        return p2StateCacheRecords;
    case P2_POOL_DISPLAY_LIST:
        return p2DisplayListRecords;
    case P2_POOL_MULTIPASS:
        return p2MultiPassRecords;
    case P2_POOL_IMAGE:
        return p2ImageRecords;
    case P2_POOL_TEXTURE:
        return p2TextureRecords;
    case P2_POOL_FINISH:
        return p2FinishRecords;
    case P2_POOL_DMA_PREDICATE:
        return p2DmaPredicateRecords;
    case P2_POOL_DMA_COMPLETION:
        return p2DmaCompletionRecords;
    case P2_POOL_DMA_BUFFER_VIF0:
    case P2_POOL_DMA_BUFFER_VIF1:
    case P2_POOL_DMA_BUFFER_GIF:
        return p2DmaPacketsAllocated[type];
    case P2_POOL_DMA_BUFFER_VIF0_SIZE:
        return p2DmaPacketSizes[P2_DMA_VIF0].size;
    case P2_POOL_DMA_BUFFER_VIF1_SIZE:
        return p2DmaPacketSizes[P2_DMA_VIF1].size;
    case P2_POOL_DMA_BUFFER_GIF_SIZE:
        return p2DmaPacketSizes[P2_DMA_GIF].size;
    default:
        return 0;
    }
}

void p2FixDmaPacketPool(int channel) {
    switch (channel) {
    case P2_DMA_VIF1:
        p2DmaPoolFixedVif1 = 1;
        break;
    case P2_DMA_GIF:
        p2DmaPoolFixedGif = 1;
        break;
    }
}

/* Releases the blocks a kind's records came from: gathers them from the free list first, into a temporary array. */
template <class T>
static inline void p2FreePoolBlocks(T *record, int records) {
    void **blocks = (void **)Memory_AllocateAligned16(records * 4, kIGMemoryPoolHandleTemporaryID);
    int count = 0;
    if (blocks != 0) {
        while (record != 0) {
            if (record->memory != 0) {
                blocks[count] = record->memory;
                count++;
            }
            record = record->next;
        }
    }
    for (int i = 0; i < count; i++) {
        Memory_FreeToSelector(blocks[i], kIGMemoryPoolHandleHandlesID);
    }
    Memory_FreeToSelector(blocks, kIGMemoryPoolHandleTemporaryID);
}

/* Releases the blocks of one kind of record. The first record of each block knows its allocation; those on the free
 * list, for the state cache also those in the cache, are gathered in a temporary array first. Of the DMA packets only the
 * number or the size is reset, and the multipass records are not released. The callers pass 0 for `unused`; nothing
 * reads it. */
void p2FreePool(unsigned int type, int unused) {
    switch (type) {
    case P2_POOL_STATE_CACHE: {
        void **blocks;
        int count;
        void *memory;
        void *freeMemory;

        blocks = (void **)Memory_AllocateAligned16(p2StateCacheRecords * 4, kIGMemoryPoolHandleTemporaryID);
        count = 0;
        if (blocks != 0) {
            int bucket = 0;
            do {
                p2StateCacheEntry *entry = p2StateCache[bucket];
                while (entry != 0) {
                    memory = entry->memory;
                    if (memory != 0) {
                        blocks[count] = memory;
                        count++;
                    }
                    void *data = entry->packet;
                    if (data != 0 && entry->ownsPacket != 0) {
                        Memory_FreeToSelector(data, kIGMemoryPoolHandleHandlesID);
                        entry->packet = 0;
                    }
                    entry = entry->next;
                }
                bucket++;
            } while (bucket < P2_STATE_CACHE_BUCKETS);
            p2StateCacheEntry *free = p2FreeStateCacheEntries;
            while (free != 0) {
                freeMemory = free->memory;
                if (freeMemory != 0) {
                    blocks[count] = freeMemory;
                    count++;
                }
                free = free->next;
            }
        }
        for (int i = 0; i < count; i++) {
            Memory_FreeToSelector(blocks[i], kIGMemoryPoolHandleHandlesID);
        }
        Memory_FreeToSelector(blocks, kIGMemoryPoolHandleTemporaryID);
        return;
    }
    case P2_POOL_DISPLAY_LIST:
        p2FreePoolBlocks(p2DisplayListPool, p2DisplayListRecords);
        return;
    case P2_POOL_IMAGE:
        p2FreePoolBlocks(p2ImagePool, p2ImageRecords);
        return;
    case P2_POOL_TEXTURE:
        p2FreePoolBlocks(p2FreeTextures, p2TextureRecords);
        return;
    case P2_POOL_FINISH:
        p2FreePoolBlocks(p2FreeFinishFuncs, p2FinishRecords);
        return;
    case P2_POOL_DMA_PREDICATE:
        p2FreePoolBlocks(p2DmaPredicatePool, p2DmaPredicateRecords);
        return;
    case P2_POOL_DMA_COMPLETION:
        p2FreePoolBlocks(p2DmaCompletionPool, p2DmaCompletionRecords);
        return;
    case P2_POOL_DMA_BUFFER_VIF0:
    case P2_POOL_DMA_BUFFER_VIF1:
    case P2_POOL_DMA_BUFFER_GIF:
        p2DmaPacketCount[type] = -1;
        return;
    /* A bug of the original: the sizes of VIF1's and the GIF's packets are not reset, VIF0's is three times. */
    case P2_POOL_DMA_BUFFER_VIF0_SIZE:
    case P2_POOL_DMA_BUFFER_VIF1_SIZE:
    case P2_POOL_DMA_BUFFER_GIF_SIZE:
        p2DmaPacketSizes[P2_DMA_VIF0].size = -1;
    default:
        return;
    }
}
