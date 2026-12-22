#include "dw4/p2/p2core.h"
#include "dw4/p2/p2dma.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2pool.h"
#include "dw4/p2/p2swap.h"
#include "dw4/p2/p2stateCache.h"
#include "dw4/p2/p2texture.h"
#include "dw4/core/igMemory.h"
#include "dw4/sony/libkernl.h"

#define P2_HEAP_TEMPORARY 9
#define P2_HEAP_DMA_BUFFER 22
#define P2_HEAP_DRIVER 25

/* records per block, by kind */
extern int p2ImageBlockSize;
extern int p2TextureBlockSize;
extern int p2FinishBlockSize;
extern int p2DmaPredicateBlockSize;
extern int p2DmaCompletionBlockSize;
extern int p2StateCacheBlockSize;
extern int p2DisplayListBlockSize;

/* records allocated so far, by kind */
extern int p2ImageRecords;
extern int p2TextureRecords;
extern int p2FinishRecords;
extern int p2DmaPredicateRecords;
extern int p2DmaCompletionRecords;
extern int p2StateCacheRecords;
extern int p2MultiPassRecords;
extern int p2DisplayListRecords;
extern int p2DmaPacketsAllocated[P2_DMA_CHANNEL_COUNT];

/* a channel whose packets come from one block only, and whether it has had it */
extern int p2DmaPoolFixedVif1;
extern int p2DmaPoolFixedGif;
extern int p2DmaPoolGrownVif1;
extern int p2DmaPoolGrownGif;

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
    T *block;
    T *record;
    T *head;
    T *tail;
    int i;

    block = (T *)Memory_AllocateAligned16(blockSize * sizeof(T), P2_HEAP_DRIVER);
    record = block;
    head = 0;
    for (i = 0; i < blockSize; i++) {
        record->memory = 0;
        record->next = head;
        head = record;
        record++;
    }
    tail = (T *)(block->memory = block);
    DIntr();
    tail->next = *freeList;
    *freeList = head;
    EIntr();
}

/* Allocates a block of records of one kind and links it onto the kind's free list, *freeList. The first
 * record of a block keeps the block's allocation (memory) for p2FreePool. The DMA kinds instead build a
 * ring of packets and splice it into the channel's ring behind the current packet; a channel whose pool
 * is fixed grows only once. The multipass records are 16 bytes each and are not chained: freeList
 * receives the block itself. */
void p2GrowPool(int type, void *freeList) {
    /* matching construct: regalloc.py — every case shares i and memory, so that the packet ring's use of them
     * colours after its table offsets */
    int i;
    void *memory;

    switch (type) {
    case P2_POOL_MULTIPASS:
        memory = Memory_AllocateAligned16(p2MultiPassBlockSize * 16, P2_HEAP_DRIVER);
        *(void **)freeList = memory;
        p2MultiPassRecords += p2MultiPassBlockSize;
        return;
    case P2_POOL_DISPLAY_LIST: {
        p2DisplayList *block;
        p2DisplayList *list;
        p2DisplayList *head;

        block = (p2DisplayList *)Memory_AllocateAligned16(p2DisplayListBlockSize * sizeof(p2DisplayList), P2_HEAP_DRIVER);
        head = *(p2DisplayList **)freeList;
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
        p2StateCacheEntry *block;
        p2StateCacheEntry *entry;
        p2StateCacheEntry *head;

        block = (p2StateCacheEntry *)Memory_AllocateAligned16(p2StateCacheBlockSize * sizeof(p2StateCacheEntry), P2_HEAP_DRIVER);
        head = *(p2StateCacheEntry **)freeList;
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
        p2Image *block;
        p2Image *image;
        p2Image *head;

        block = (p2Image *)Memory_AllocateAligned16(p2ImageBlockSize * sizeof(p2Image), P2_HEAP_DRIVER);
        head = *(p2Image **)freeList;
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
        P2Texture *block;
        P2Texture *texture;
        P2Texture *head;

        block = (P2Texture *)Memory_AllocateAligned16(p2TextureBlockSize * sizeof(P2Texture), P2_HEAP_DRIVER);
        head = *(P2Texture **)freeList;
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
    case P2_POOL_DMA_BUFFER_VIF0:
    case P2_POOL_DMA_BUFFER_VIF1:
    case P2_POOL_DMA_BUFFER_GIF: {
        p2DmaPacket *packet;
        p2DmaPacket *current;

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
        memory = Memory_AllocateAligned16(p2DmaPacketCount[type] * sizeof(p2DmaPacket), P2_HEAP_DMA_BUFFER);
        if (memory == 0) {
            return;
        }
        packet = (p2DmaPacket *)memory;
        for (i = 0; i < p2DmaPacketCount[type]; i++) {
            p2InitDmaPacket(packet, p2DmaPacketSizes[type].size, p2DmaPacketSizes[type].reserve, 0x600);
            if (i == 0) {
                packet->blockHead = 1;
            }
            packet->next = packet + 1;
            packet++;
        }
        DIntr();
        current = *(p2DmaPacket **)freeList;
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
    void **blocks;
    int count;
    int i;

    blocks = (void **)Memory_AllocateAligned16(records * 4, P2_HEAP_TEMPORARY);
    count = 0;
    if (blocks != 0) {
        while (record != 0) {
            if (record->memory != 0) {
                blocks[count] = record->memory;
                count++;
            }
            record = record->next;
        }
    }
    for (i = 0; i < count; i++) {
        Memory_FreeToSelector(blocks[i], P2_HEAP_DRIVER);
    }
    Memory_FreeToSelector(blocks, P2_HEAP_TEMPORARY);
}

/* Releases every block of a kind. The block allocations are gathered first, from the first record of
 * each block on the free lists, into a temporary array. The callers pass 0 for `unused`; nothing reads it. */
void p2FreePool(unsigned int type, int unused) {
    switch (type) {
    case P2_POOL_STATE_CACHE: {
        p2StateCacheEntry *entry;
        void **blocks;
        int count;
        int bucket;
        void *memory;
        void *data;
        void *freeMemory;
        p2StateCacheEntry *free;
        int i;

        blocks = (void **)Memory_AllocateAligned16(p2StateCacheRecords * 4, P2_HEAP_TEMPORARY);
        count = 0;
        if (blocks != 0) {
            bucket = 0;
            do {
                entry = p2StateCache[bucket];
                while (entry != 0) {
                    memory = entry->memory;
                    if (memory != 0) {
                        blocks[count] = memory;
                        count++;
                    }
                    data = entry->packet;
                    if (data != 0 && entry->ownsPacket != 0) {
                        Memory_FreeToSelector(data, P2_HEAP_DRIVER);
                        entry->packet = 0;
                    }
                    entry = entry->next;
                }
                bucket++;
            } while (bucket < P2_STATE_CACHE_BUCKETS);
            free = p2FreeStateCacheEntries;
            while (free != 0) {
                freeMemory = free->memory;
                if (freeMemory != 0) {
                    blocks[count] = freeMemory;
                    count++;
                }
                free = free->next;
            }
        }
        for (i = 0; i < count; i++) {
            Memory_FreeToSelector(blocks[i], P2_HEAP_DRIVER);
        }
        Memory_FreeToSelector(blocks, P2_HEAP_TEMPORARY);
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
    case P2_POOL_DMA_BUFFER_VIF0_SIZE:
    case P2_POOL_DMA_BUFFER_VIF1_SIZE:
    case P2_POOL_DMA_BUFFER_GIF_SIZE:
        p2DmaPacketSizes[P2_DMA_VIF0].size = -1;
    default:
        return;
    }
}
