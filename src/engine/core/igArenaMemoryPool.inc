#include "src/engine/core/igArenaChunk.h"

/* By EAllocationTypeFlag. */
static const char *allocationTypeNames[8] = { "None", "Alloc", "Free", "", "Realloc", "", "", "" };

namespace Gap {
namespace Core {

igArenaMemoryPool::igMemoryTriggerHandlerCallback igArenaMemoryPool::_triggerHandlerCallback;
int igArenaMemoryPool::_checkAllocationType = kAllocationTypeAny;
int igArenaMemoryPool::_checkPoolIndex = -1;
void *igArenaMemoryPool::_checkAddress = (void *)-1;
int igArenaMemoryPool::_checkSize = -1;
int igArenaMemoryPool::_checkOrdinal = -1;
int igArenaMemoryPool::_checkEventTrackerOrdinal = -1;
int igArenaMemoryPool::_memoryOperationOrdinal;
int igArenaMemoryPool::_checkTriggerFlags;

/* The default trigger check: a memory event of a type that is looked for, for which every condition that is set in
 * _checkTriggerFlags holds, goes to the handler, or is reported when there is none. */
void igArenaTriggerCheck(igArenaMemoryPool *pool, int allocationFlags, void *address, int size)
{
    int triggerFlags;
    int eventTrackerOrdinal;

    if (igArenaMemoryPool::_checkTriggerFlags != 0 && (triggerFlags = 0, eventTrackerOrdinal = -1, (igArenaMemoryPool::_checkAllocationType & allocationFlags) != 0)) {
        if (igArenaMemoryPool::_checkPoolIndex == pool->_poolIndex) {
            triggerFlags |= igArenaMemoryPool::kIndexTrigger;
        }
        if (address == igArenaMemoryPool::_checkAddress) {
            triggerFlags |= igArenaMemoryPool::kAddressTrigger;
        }
        if (size == igArenaMemoryPool::_checkSize) {
            triggerFlags |= igArenaMemoryPool::kSizeTrigger;
        }
        if (igArenaMemoryPool::_memoryOperationOrdinal == igArenaMemoryPool::_checkOrdinal) {
            triggerFlags |= igArenaMemoryPool::kOrdinalTrigger;
        }
        if (igArenaMemoryPool::_checkEventTrackerOrdinal != -1) {
            igEventTracker *tracker = pool->getEventTracker();
            if (tracker != 0) {
                eventTrackerOrdinal = tracker->getCount();
                if (eventTrackerOrdinal == igArenaMemoryPool::_checkEventTrackerOrdinal) {
                    triggerFlags |= igArenaMemoryPool::kEventTrackerOrdinalTrigger;
                }
            }
        }
        if (triggerFlags != 0 && igArenaMemoryPool::_checkTriggerFlags == (igArenaMemoryPool::_checkTriggerFlags & triggerFlags)) {
            if (igArenaMemoryPool::_triggerHandlerCallback != 0) {
                igArenaMemoryPool::_triggerHandlerCallback(pool, allocationFlags, address, size, igArenaMemoryPool::_memoryOperationOrdinal, eventTrackerOrdinal, triggerFlags);
                return;
            }
            if (igArenaMemoryPool::_defaultMessageLevel < 4) {
                IG_REPORT_ALWAYS(NOTICE, ("Arena trigger event(%s) address(0x%08x) size(0x%x) ord(%d) evt(%d) flags(0x%x).",
                                          allocationTypeNames[allocationFlags], address, size, igArenaMemoryPool::_memoryOperationOrdinal, eventTrackerOrdinal, triggerFlags));
            }
        }
    }
}

/* dlmalloc's malloc_init_state: empties the bins, sets the tuning defaults and, when the pool was
 * given raw memory, makes all of it the top chunk. */
void igArenaMemoryPool::igArenaInitState()
{
    igArenaState *state = _arenaState;
    unsigned long long size = _size;
    int i;
    char *base;
    Gap::Core::igSystemMemoryStartup();
    for (i = 1; i < NBINS; i++) {
        igArenaChunk *bin = bin_at(state, i);
        chunkLinks(bin)->fd = bin;
        chunkLinks(bin)->bk = bin;
    }
    state->top_pad = 0;
    state->n_mmaps_max = 0;
    state->mmap_threshold = 0x40000;
    state->trim_threshold = 0x40000;
    state->morecore_properties |= 1;
    state->max_fast = (75 < _smallestChunkSize ? _smallestChunkSize : 72) | (state->max_fast & 3);
    if (size != 0) {
        base = (char *)getRawMemoryForPool();
        IG_MEMORY_POOL_ASSERT_MESSAGE(base != 0, ("igArenaMemoryPool(E1): Raw memory size set, but no memory"));
        if (((unsigned int)base & 7) != 4) {
            char *unaligned = base;
            base = (char *)((((unsigned int)base + 7) & ~7) + 4);
            size -= base - unaligned;
        }
        IG_MEMORY_POOL_ASSERT_MESSAGE(size > _smallestChunkSize, ("igArenaMemoryPool(E2): Raw memory pool size too small.  Must be bigger than %d bytes.", _smallestChunkSize));
        state->top = (igArenaChunk *)base;
        set_head(this, state->top, (unsigned int)-1, (int)size, 0);
        state->top->prevInUse = 1;
    } else {
        state->top = unsorted_chunks(state);
    }
    state->pagesize = igSystemMemoryManager->getPageSize();
}

void igArenaMemoryPool::igArenaDoCheckChunk(igArenaChunk *p)
{
    igArenaState *state;
    unsigned int total;
    char *high;
    char *low;
    state = _arenaState;
    total = chunksize(p);
    high = (char *)getHighestAddress();
    low = (char *)getLowestAddress();
    if (chunk_is_mmapped(p) == 0) {
        if (p != state->top) {
            if (state->morecore_properties & 1) {
                IG_MEMORY_POOL_ASSERT_MESSAGE((char *)p >= low, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E3) Below used address range", p, low));
                IG_MEMORY_POOL_ASSERT_MESSAGE(high >= (char *)p + total, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E4) Above used address range", p, state->top));
            }
        } else {
            IG_MEMORY_POOL_ASSERT_MESSAGE(total >= MINSIZE, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E5) Block size less than", p, MINSIZE));
            IG_MEMORY_POOL_ASSERT_MESSAGE(p->prevInUse, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E6) Corrupted header", p));
        }
    } else {
        IG_MEMORY_POOL_ASSERT_MESSAGE(chunk_is_mmapped(p) == 0, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E10) Corrupted header", p));
    }
}

/* dlmalloc's do_check_free_chunk: a free chunk is not in use, its footer repeats its size, its
 * neighbours are in use and its list links point back at it. */
void igArenaMemoryPool::igArenaDoCheckFreeChunk(igArenaChunk *p)
{
    igArenaState *state;
    igArenaChunk *next;
    unsigned int total;
    state = _arenaState;
    total = chunksize(p);
    next = chunk_at_offset(p, total);
    igArenaDoCheckChunk(p);
    unsigned int size = p->size;
    int extended = p->extended;
    if (testHeapIntegrityCheckLevel(kLightChecking) && testMessageLevel(kErrorMessages)) {
        if (extended == 1) {
            size += p->sizeHigh << 19;
        }
        size = (size + 3) & ~3;
        if (chunk_at_offset(p, size + (p->words + 1) * 4)->prevInUse) {
            IG_MEMORY_POOL_REPORT_ERROR(IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E11) This block should be marked as free but it's not.", p));
        }
    }
    IG_MEMORY_POOL_ASSERT_MESSAGE(chunk_is_mmapped(p) == 0, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E12) Corrupted header", p));
    if (total >= MINSIZE) {
        IG_MEMORY_POOL_ASSERT_MESSAGE((total & 7) == 0, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E13) Chunk size not aligned", p, total));
        IG_MEMORY_POOL_ASSERT_MESSAGE(((int)chunkLinks(p) & 7) == 0, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E14) Misaligned, possibly corrupted header.", p));
        IG_MEMORY_POOL_ASSERT_MESSAGE(total == prev_size(next), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E15) Footer size doesn't match, possible corruption", p, total));
        IG_MEMORY_POOL_ASSERT_MESSAGE(p->prevInUse, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E16) Block may be corrupted - not consolidated.", p));
        IG_MEMORY_POOL_ASSERT_MESSAGE(!(next != state->top && !inuse(next)), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E17) Subsequent block may be corrupted - not consolidated.", p));
        IG_MEMORY_POOL_ASSERT_MESSAGE(!(chunkLinks(p)->fd == 0 || chunkLinks(chunkLinks(p)->fd)->bk != p), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E18) Corrupted free list forward link.", p));
        IG_MEMORY_POOL_ASSERT_MESSAGE(!(chunkLinks(p)->bk == 0 || chunkLinks(chunkLinks(p)->bk)->fd != p), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E19) Corrupted free list back link.", p));
    } else {
        IG_MEMORY_POOL_ASSERT_MESSAGE(total == 4, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E20) Invalid marker size, possible corruption", p, total));
    }
}

/* dlmalloc's do_check_inuse_chunk. Each failed check prints the pool statistics and reports a notice; answering
 * the notice with 2 silences that check for the rest of the run. */
void igArenaMemoryPool::igArenaDoCheckInUseChunk(igArenaChunk *p)
{
    igArenaState *state;
    igArenaChunk *next;
    igArenaChunk *prev;
    state = _arenaState;
    igArenaDoCheckChunk(p);
    if (chunk_is_mmapped(p) != 0) {
        return;
    }
    IG_MEMORY_POOL_ASSERT_MESSAGE(inuse(p), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E21) This block should be marked as in use but it's not.", p));
    next = chunk_at_offset(p, chunksize(p));
    if (!p->prevInUse) {
        prev = (igArenaChunk *)((char *)p - ((int *)p)[-1]);
        IG_MEMORY_POOL_ASSERT_MESSAGE(chunk_at_offset(prev, chunksize(prev)) == p, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E22) Corrupted free list.", p));
        igArenaDoCheckFreeChunk(prev);
    }
    if (next == state->top) {
        IG_MEMORY_POOL_ASSERT_MESSAGE(next->prevInUse, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E23) This block should be marked as in use but it's not.", p));
        IG_MEMORY_POOL_ASSERT_MESSAGE(chunksize(next) >= MINSIZE, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E24) Block size too small, possible corruption", p, chunksize(next)));
    } else if (!inuse(next)) {
        igArenaDoCheckFreeChunk(next);
    }
}

void igArenaMemoryPool::igArenaDoCheckRemallocedChunk(igArenaChunk *p, unsigned int s)
{
    igArenaState *state;
    unsigned int total;
    char *high;
    char *low;
    state = _arenaState;
    total = chunksize(p);
    high = (char *)getHighestAddress();
    low = (char *)getLowestAddress();
    if (chunk_is_mmapped(p) == 0) {
        if (p != state->top) {
            if (state->morecore_properties & 1) {
                IG_MEMORY_POOL_ASSERT_MESSAGE((char *)p >= low, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E25) Below used address range", p, low));
                IG_MEMORY_POOL_ASSERT_MESSAGE(high >= (char *)p + total, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E26) Above used address range", p, high));
            }
        } else {
            IG_MEMORY_POOL_ASSERT_MESSAGE(total >= MINSIZE, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E27) Block size less than", p, MINSIZE));
            IG_MEMORY_POOL_ASSERT_MESSAGE(p->prevInUse, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E28) Corrupted header", p));
        }
    } else {
        /* matching construct: the cast keeps the second test of `extended` in the code. */
        IG_MEMORY_POOL_ASSERT_MESSAGE(chunk_is_mmapped((igArenaChunk *)p) == 0, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E32) Corrupted header", p));
    }
    IG_MEMORY_POOL_ASSERT_MESSAGE(total >= MINSIZE, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E33) Block size too small - possible corruption", p, total));
    IG_MEMORY_POOL_ASSERT_MESSAGE(!((int)(chunk2mem(p)) & 7), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E34) Block not aligned properly", p));
    IG_MEMORY_POOL_ASSERT_MESSAGE((int)(total - s) >= 0, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E35) Block size bad - possible corruption", p, total));
    IG_MEMORY_POOL_ASSERT_MESSAGE((int)(total - (s + MINSIZE)) < 0, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E36) Block size bad - possible corruption", p, total));
}

void igArenaMemoryPool::igArenaDoCheckMallocedChunk(igArenaChunk *p, unsigned int s)
{
    igArenaDoCheckRemallocedChunk(p, s);
    IG_MEMORY_POOL_ASSERT_MESSAGE(p->prevInUse, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E37) Corrupted header", p));
}

/* dlmalloc's do_check_malloc_state: walks every fast bin and every bin, checking each chunk, that
 * it sits in the right bin, and that the bin map and the fast-chunk flag agree with what is there. */
void igArenaMemoryPool::igArenaDoCheckMallocState()
{
    unsigned int i;
    igArenaChunk *p;
    igArenaChunk *q;
    unsigned int idx;
    igArenaChunk *b;
    unsigned int binbit;
    unsigned int size;
    unsigned int maxFastBin;
    igArenaState *state = _arenaState;
    int empty;
    unsigned int total = 0;
    /* dlmalloc's two compile-time asserts, on the size type and on the alignment being a power of
     * two: neither can fail, but the integrity level they test is still read here. */
    IG_MEMORY_POOL_ASSERT(sizeof(unsigned int) <= sizeof(char *));
    IG_MEMORY_POOL_ASSERT((8 & (8 - 1)) == 0);
    if (state->top == 0 || state->top == unsorted_chunks(state)) {
        return;
    }
    IG_MEMORY_POOL_ASSERT_MESSAGE((state->pagesize & (state->pagesize - 1)) == 0, IG_MEMORY_POOL_ERROR_MESSAGE("(E38) Corrupted control structure - page size bad."));
    IG_MEMORY_POOL_ASSERT_MESSAGE((state->max_fast & ~3) <= (91 < _smallestChunkSize ? _smallestChunkSize : 88), IG_MEMORY_POOL_ERROR_MESSAGE("(E39) Corrupted control structure - bad _maxFastBinSize."));
    maxFastBin = fastbin_index(state->max_fast);
    for (i = 0; i < NFASTBINS; ++i) {
        p = state->fastbins[i];
        if (i > maxFastBin) {
            IG_MEMORY_POOL_ASSERT_MESSAGE(p == 0, IG_MEMORY_POOL_ERROR_MESSAGE("(E40) Corrupted control structure - all bins past _maxFastBinSize are not empty."));
        }
        if (p != 0) {
            IG_MEMORY_POOL_ASSERT_QUICK_BLOCK_CHECK(p, "igArenaDoCheckMallocState(E95)");
        }
        while (p != 0) {
            igArenaChunk *next;
            igArenaDoCheckInUseChunk(p);
            total += chunksize(p);
            IG_MEMORY_POOL_ASSERT_MESSAGE(fastbin_index(chunksize(p)) == i, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E41) Corrupted control structure - chunk doesn't belong in this bin.", p));
            next = chunkLinks(p)->fd;
            if (next != 0) {
                IG_MEMORY_POOL_ASSERT_MESSAGE(IG_MEMORY_POOL_QUICK_BLOCK_CHECK(next), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E96) Corrupted free block link in block.", p));
            }
            p = next;
        }
    }
    if (total != 0) {
        IG_MEMORY_POOL_ASSERT_MESSAGE(state->max_fast & 2, IG_MEMORY_POOL_ERROR_MESSAGE("(E42) Corrupted control structure - expected some fast chunks."));
    } else if (!have_fastchunks(state)) {
        IG_MEMORY_POOL_ASSERT_MESSAGE(total == 0, IG_MEMORY_POOL_ERROR_MESSAGE("(E43) Corrupted control structure - not expecting any fast chunks."));
    }
    for (i = 1; i < NBINS; ++i) {
        b = bin_at(state, i);
        if (i >= 2) {
            binbit = get_binmap(state, i);
            empty = chunkLinks(b)->bk == b;
            if (!binbit) {
                IG_MEMORY_POOL_ASSERT_MESSAGE(empty, IG_MEMORY_POOL_ERROR_MESSAGE("(E44) Corrupted control structure - bin should have been empty."));
            } else if (!empty) {
                IG_MEMORY_POOL_ASSERT_MESSAGE(binbit, IG_MEMORY_POOL_ERROR_MESSAGE("(E45) Corrupted control structure - bin used bit should have been set."));
            }
        }
        for (p = chunkLinks(b)->bk; p != b; p = chunkLinks(p)->bk) {
            igArenaDoCheckFreeChunk(p);
            size = chunksize(p);
            total += size;
            if (i >= 2) {
                idx = bin_index(size);
                IG_MEMORY_POOL_ASSERT_MESSAGE(idx == i, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E46) Corrupted block or free block list - bin block wrong size.", p));
                if (!in_smallbin_range(size)) {
                    IG_MEMORY_POOL_ASSERT_MESSAGE(chunkLinks(p)->bk == b || chunksize(chunkLinks(p)->bk) >= chunksize(p), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E47) Corrupted block or free block list - bad links or block size.", p));
                }
            }
            for (q = chunk_at_offset(p, chunksize(p)); q != state->top && inuse(q) && chunksize(q) >= MINSIZE; q = chunk_at_offset(q, chunksize(q))) {
                igArenaDoCheckInUseChunk(q);
            }
        }
    }
    IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckChunk(state->top));
}

void igArenaMemoryPool::arenaBlockManagement(void *address, int size)
{
    igArenaState *state;
    int i;
    bool found;
    void *top;
    found = false;
    state = _arenaState;
    state->systemBytes += size;
    if (size < 0) {
        top = address;
    } else {
        top = (char *)address + size;
    }
    i = state->blockCount - 2;
    for (; i >= 0; i -= 2) {
        igArenaChunk **block = &state->blocks[i];
        void *start = block[0];
        igArenaChunk **end;
        if (address >= start && (end = block + 1, address <= block[1])) {
            if (found) {
                IG_MEMORY_POOL_REPORT_WARNING(("igArenaMemoryPool(E67): Block list is invalid.", state->blocks, end, start));
                return;
            } else {
                if (size < 0 && start == top) {
                    int count = state->blockCount;
                    int next = i + 2;
                    if (next < count) {
                        memcpy(block, &state->blocks[next], (count - next) * 4);
                    }
                    state->blockCount -= 2;
                } else if (size < 0 || block[1] < top) {
                    *end = (igArenaChunk *)top;
                }
                found = true;
                if (_heapIntegrityCheckLevel < 2) {
                    break;
                }
            }
        }
        if (size > 0) {
            break;
        }
    }
    if (!found && size >= 0) {
        int newCapacity;
        int capacity = state->blockCapacity;
        if (state->blockCount >= capacity) {
            void *blocks;
            newCapacity = capacity + 2;
            if (newCapacity == 0) {
                newCapacity = 512;
            }
            blocks = igSystemMemoryManager->systemRealloc(state->blocks, newCapacity * 4);
            if (blocks != 0) {
                state->blocks = (igArenaChunk **)blocks;
                state->blockCapacity = newCapacity;
            } else {
                IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool(E68): Unable to allocate new block list."));
                return;
            }
        }
        {
            int pairs;
            state->blocks[state->blockCount] = (igArenaChunk *)address;
            state->blocks[state->blockCount + 1] = chunk_at_offset(address, size);
            state->blockCount += 2;
            pairs = state->blockCount / 2;
            if (state->maxBlockPairs < pairs) {
                state->maxBlockPairs = pairs;
            }
        }
    }
}

void igArenaMemoryPool::displayOutstandingAllocations()
{
    igArenaState *state = _arenaState;
    int i;
    if (state->blockCount == 0 || state->blocks == 0 || state->blockCapacity == 0) {
        return;
    }
    if (state->blockCount < 0 || state->blockCapacity < 0 || state->blockCount > state->blockCapacity) {
        return;
    }
    for (i = 0; i < state->blockCount; i += 2) {
        igArenaChunk **block = &state->blocks[i];
        displayOutstandingAllocationsBlock(i, block[0], block[1]);
    }
    IG_PRINTF(("\n"));
}

/* Walks the chunks of system block `index` from `cur` to `end` and prints each chunk still in use
 * (its successor's previous-in-use bit is set); a bad block bound or chunk size stops the walk with a
 * message. */
void igArenaMemoryPool::displayOutstandingAllocationsBlock(int index, igArenaChunk *start, igArenaChunk *end)
{
    igArenaChunk *hi = (igArenaChunk *)getHighestAddress();
    igArenaChunk *lo = (igArenaChunk *)getLowestAddress();
    igArenaChunk *n;
    unsigned int size = 0;
    int count = 0;
    bool ok = false;
    if (start < lo || hi < start) {
        IG_PRINTF(("igArenaMemoryPool::displayOutstandingAllocationsBlock: At index %d, block (0x%x) is not in a valid range (0x%x-0x%x).", index, start, lo, hi));
        return;
    }
    if (end < lo || hi < end) {
        IG_PRINTF(("igArenaMemoryPool::displayOutstandingAllocationsBlock: At index %d, block end (0x%x) is not in a valid range (0x%x-0x%x).", index, end, lo, hi));
        return;
    }
    if (end < start) {
        IG_PRINTF(("igArenaMemoryPool::displayOutstandingAllocationsBlock: At index %d, the end block (0x%x) is less than the start block (0x%x).", index, end, start));
        return;
    }
    if (!start->prevInUse) {
        IG_PRINTF(("igArenaMemoryPool::displayOutstandingAllocationsBlock: Arena (0x%x) corrupted.  First block should have had previous in use bit set."));
        return;
    }
    /* The jumps to `bad` pass the test after the loop, as in retail; a break would run it. */
    while (start < end) {
        unsigned int sz = start->size;
        int extended = start->extended;
        if (extended == 1) {
            sz += start->sizeHigh << 19;
        }
        sz = (sz + 3) & ~3;
        size = sz + (start->words + 1) * 4;
        int min = _smallestChunkSize;
        n = chunk_at_offset(start, size);
        if (size < min) {
            if ((char *)end - (char *)start <= min) {
                ok = true;
                break;
            }
            if (n->getSize() < min) {
                if ((char *)end - (char *)n <= min * 2) {
                    ok = true;
                    break;
                }
            }
            goto bad;
        }
        if (n > end || n < start) {
            goto bad;
        }
        if (n != end && n->prevInUse) {
            char *allocation = (char *)start + (extended == 0 ? 4 : 12);
            IG_PRINTF(("    Outstanding allocation at 0x%08x size %d\n", allocation, extended == 0 ? start->size : start->size + (start->sizeHigh << 19), sz));
        }
        start = n;
        count++;
    }
    if (start != end && !ok) {
bad:
        IG_PRINTF(("igArenaMemoryPool::displayOutstandingAllocationsBlock: The block at 0x%x at block index %d chunk index %d has an invalid chunk size 0x%x.", start, index, count, size));
        return;
    }
}
}
}

char *igMetaEnum_GetNamesByMask(char *buffer, int size, int mask, igMetaEnum *metaEnum) {
    int count;
    int i;
    int written;
    int room;
    written = 0;
    count = metaEnum->getEnumCount();
    *buffer = 0;
    i = 0;
    room = size - 1;
    for (; i < count; i++) {
        if (mask & metaEnum->getIndexedEnumValue(i)) {
            if (written != 0) {
                strncat(buffer, " ", room);
            }
            {
                igStringRef name = metaEnum->getIndexedEnumName(i);
                strncat(buffer, name.p, room);
            }
            written++;
        }
    }
    buffer[size - 1] = 0;
    return buffer;
}

char *igMetaEnum_GetValueName(char *buffer, int size, int value, igMetaEnum *metaEnum) {
    igStringRef name = metaEnum->getEnumName(value);
    strncpy(buffer, name.p, size - 1);
    *(buffer + size - 1) = 0;
    return buffer;
}

namespace Gap {
namespace Core {

/* Print the pool's statistics: the igMemoryPool block, then the arena's sizes, address range, arena
 * counts and option names. */
void igArenaMemoryPool::displayPoolStatistics(const char *label)
{
    char flagsText[256];
    char heapCheckText[64];
    char messageLevelText[64];
    char *messageLevel;
    char *heapCheck;
    char *flags;
    int named;
    igMemoryPool::displayPoolStatistics((char *)label);
    named = ArkCore->getMetaEnums() != 0;
    messageLevel = named ? igMetaEnum_GetValueName(messageLevelText, 64, _messageLevel, getMessageLevelMetaEnum()) : (char *)"";
    heapCheck = named ? igMetaEnum_GetValueName(heapCheckText, 64, _heapIntegrityCheckLevel, getHeapIntegrityCheckLevelMetaEnum()) : (char *)"";
    flags = named ? igMetaEnum_GetNamesByMask(flagsText, 256, _poolOptionFlags, getArenaMemoryPoolFlagsMetaEnum()) : (char *)"";
    IG_PRINTF(("    Pre size:                             %d\n    Raw size:                             %d\n    Raw address:                          0x%08x\n    Lowest address:                       0x%08x\n    Highest address:                      0x%08x\n    Arena count:                          %d\n    Arena count high:                     %d\n    Pool index:                           %d\n    Pool flags:                           %s\n    Check level:                          %s\n    Message Level:                        %s\n", getPreSize(), (int)getPoolSize(), getRawMemoryForPool(), getLowestAddress(), getHighestAddress(),
                 getArenaCount(), getArenaCountHigh(), getMemoryPoolIndex(), flags, heapCheck, messageLevel));
}

/* Add one memory-dump region per arena block (blocks holds start/end pairs), sorted into `list`. */
void igArenaMemoryPool::loadPoolMemoryMap(igPointerList *memoryMap)
{
    char annotation[140];
    igArenaState *arena = _arenaState;
    int i;
    const char *poolName;
    igMemoryMapItem *entry;
    igMemoryMapItem *created;
    igArenaChunk **block;

    if (isActive()) {
        i = 0;
        if (arena->blockCount) {
            while (i < arena->blockCount) {
                poolName = igGetMemoryPoolName(this);
                sprintf(annotation,"Pool %d of %d tot 0x%06x", i / 2 + 1, arena->blockCount / 2, (long long)(int)getPoolSize());
                created = new igMemoryMapItem;
                entry = created;
                created->_start = (int)arena->blocks[i];
                block = i + arena->blocks;
                entry->_size = (char *)block[1] - (char *)block[0];
                entry->setAnnotation(annotation);
                entry->setPoolName(poolName);
                memoryMap->sortedAdd(entry, igMemoryMapItemCompareFunction);
                i = i + 2;
            }
        }
    }
}

igResult igArenaMemoryPool::checkHeap()
{
    lock();
    igResult result = checkHeapInternal();
    unlock();
    return result;
}

igResult igArenaMemoryPool::checkHeapInternal()
{
    igResult r = checkArena();
    igArenaDoCheckMallocState();
    return r;
}

igResult igArenaMemoryPool::checkArena()
{
    igArenaState *arena = _arenaState;
    igResult result;
    int i;

    result = g_resultSuccess;
    if (arena->blockCount == 0) {
        return g_resultSuccess;
    }
    if (arena->blocks == 0 || arena->blockCapacity == 0) {
        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::checkHeap(E69): No arena block list."));
        result = g_resultFailure;
    }
    if (arena->blockCount < 0 || arena->blockCapacity < 0 || arena->blockCount > arena->blockCapacity) {
        IG_MEMORY_POOL_REPORT_NOTIFICATION(("igArenaMemoryPool::checkHeap(E70): Arena block list data corrupted."));
        return g_resultFailure;
    }
    for (i = 0; i < arena->blockCount; i += 2) {
        igArenaChunk **p = &arena->blocks[i];
        if (checkArenaBlock(i, p[0], p[1]) == g_resultFailure) {
            result = g_resultFailure;
            break;
        }
    }
    return result;
}

igResult igArenaMemoryPool::checkArenaBlock(int index, igArenaChunk *start, igArenaChunk *end)
{
    igArenaChunk *hi = (igArenaChunk *)getHighestAddress();
    igArenaChunk *lo = (igArenaChunk *)getLowestAddress();
    igArenaChunk *n;
    unsigned int size = 0;
    int count = 0;
    bool ok = false;
    if (start < lo || hi < start) {
        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::checkHeap(E71): At index %d, block (0x%x) is not in a valid range (0x%x-0x%x).", index, start, lo, hi));
        return g_resultFailure;
    }
    if (end < lo || hi < end) {
        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::checkHeap(E72): At index %d, block end (0x%x) is not in a valid range (0x%x-0x%x).", index, end, lo, hi));
        return g_resultFailure;
    }
    if (end < start) {
        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::checkHeap(E73): At index %d, the end block (0x%x) is less than the start block (0x%x).", index, end, start));
        return g_resultFailure;
    }
    if (!start->prevInUse) {
        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::checkHeap(E74): Arena (0x%x) corrupted.  First block should have had previous in use bit set."));
        return g_resultFailure;
    }
    /* The jumps to `bad` pass the test after the loop, as in retail; a break would run it. */
    while (start < end) {
        size = chunksize(start);
        int min = _smallestChunkSize;
        n = chunk_at_offset(start, size);
        if (size < min) {
            if ((char *)end - (char *)start <= min) {
                ok = true;
                break;
            }
            if (n->getSize() < min) {
                if ((char *)end - (char *)n <= min * 2) {
                    ok = true;
                    break;
                }
            }
            goto bad;
        }
        if (n > end || n < start) {
            goto bad;
        }
        start = n;
        count++;
    }
    if (start != end && !ok) {
bad:
        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::checkHeap(E75): The block at 0x%x at block index %d chunk index %d has an invalid chunk size 0x%x.", start, index, count, size));
        return g_resultFailure;
    }
    return g_resultSuccess;
}

/* dlmalloc's sYSMALLOc: the top chunk cannot hold `nb` bytes, so the arena asks the system for
 * more. It first tries to extend the top in place, to the page after the new top plus one smallest
 * chunk; failing that it takes a separate block, closes the old top off with two fenceposts and
 * frees what is left of it. A pre-sized pool asks for all of its pre-size at once. When the system
 * has nothing, the pool is asked to give memory back and the request is retried. */
void *igArenaMemoryPool::igArenaSystemMalloc(unsigned int nb, unsigned int rb)
{
    igArenaState *state;
    unsigned int pageMask;
    int tries;
    igArenaChunk *oldTop;
    unsigned int oldSize;
    char *oldEnd;
    char *newEnd;
    char *newTop;
    int size;
    unsigned int preSize;
    unsigned int room;
    unsigned int brk;
    igArenaChunk *p;
    state = _arenaState;
    pageMask = state->pagesize - 1;
    tries = 0;
    if (_poolPreSized == 1 && hasPoolOption(_poolOptionFlags, kAssertOnPreSizeReached)) {
        IG_MEMORY_POOL_ASSERT_MESSAGE(_poolPreSized == 1, ("igArenaMemoryPool(E102): Pre size value of %d bytes reached.  %d bytes already allocated.", _preSize, (unsigned int)_localNetAllocated));
        _poolPreSized = 2;
    }
    for (;;) {
        oldTop = state->top;
        oldSize = chunksize(oldTop);
        if (oldTop == unsorted_chunks(state)) {
            oldSize = 0;
        } else {
            IG_MEMORY_POOL_ASSERT_QUICK_BLOCK_CHECK(oldTop, "igArenaSystemMalloc (E66)");
        }
        oldEnd = (char *)oldTop + oldSize;
        newEnd = (char *)(((unsigned int)oldTop + nb + MINSIZE + pageMask) & ~pageMask);
        newTop = (char *)oldTop + nb;
        size = newEnd - oldEnd;
        preSize = _preSize;
        if (preSize != 0) {
            if (size + _systemAllocated < preSize) {
                room = preSize - (int)_localNetAllocatedWithOverhead;
                size = (room + pageMask) & ~pageMask;
                _poolPreSized = 1;
                newEnd = oldEnd + size;
            } else {
                if (_poolPreSized == 0 && hasPoolOption(_poolOptionFlags, kAssertOnPreSizeReached)) {
                    IG_MEMORY_POOL_ASSERT_MESSAGE(_poolPreSized == 1, ("igArenaMemoryPool(E105): Pre size value of %d bytes reached.  %d bytes already allocated.", _preSize, (unsigned int)_localNetAllocated));
                }
                _poolPreSized = 2;
            }
        }
        brk = (unsigned int)arenaAllocate(oldEnd, size);
        if (brk != (unsigned int)-1) {
            state->top = (igArenaChunk *)newTop;
            set_head(this, state->top, (unsigned int)-1, newEnd - newTop, 0);
            state->top->prevInUse = 1;
            arenaBlockManagement(oldEnd, size);
            set_head(this, oldTop, rb, nb, 0);
            oldTop->prevInUse = 1;
            IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckMallocedChunk(oldTop, nb));
            return chunk2mem(oldTop);
        }
        size = (nb + MINSIZE + 4 + pageMask) & ~pageMask;
        preSize = _preSize;
        if (preSize != 0) {
            if (size + _systemAllocated < preSize) {
                room = preSize - (int)_localNetAllocatedWithOverhead;
                size = (room + pageMask) & ~pageMask;
                _poolPreSized = 1;
            } else {
                if (_poolPreSized == 0 && hasPoolOption(_poolOptionFlags, kAssertOnPreSizeReached)) {
                    IG_MEMORY_POOL_ASSERT_MESSAGE(_poolPreSized == 1, ("igArenaMemoryPool(E106): Pre size value of %d bytes reached.  %d bytes already allocated.", _preSize, (unsigned int)_localNetAllocated));
                }
                _poolPreSized = 2;
            }
        }
        brk = (unsigned int)arenaAllocate(0, size);
        if (brk != (unsigned int)-1) {
            newEnd = (char *)brk + size;
            p = (igArenaChunk *)brk;
            if ((brk & 7) != 4) {
                p = (igArenaChunk *)(((brk + 4) | 4) & ~3);
            }
            newTop = (char *)p + nb;
            state->top = (igArenaChunk *)newTop;
            set_head(this, state->top, (unsigned int)-1, newEnd - newTop, 0);
            state->top->prevInUse = 1;
            arenaBlockManagement((char *)p, newEnd - (char *)p);
            set_head(this, p, rb, nb, 0);
            p->prevInUse = 1;
            IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckMallocedChunk(p, nb));
            if ((oldSize & 7) != 0) {
                oldSize &= ~7;
            }
            if (oldSize >= MINSIZE + 8) {
                unsigned int trimThreshold;
                unsigned int shortened = oldSize - 8;
                set_head_size(oldTop, shortened);
                set_fencepost(chunk_at_offset(oldTop, oldSize - 8));
                chunk_at_offset(oldTop, oldSize - 8)->prevInUse = 1;
                set_fencepost(chunk_at_offset(oldTop, oldSize - 4));
                chunk_at_offset(oldTop, oldSize - 4)->prevInUse = 1;
                trimThreshold = state->trim_threshold;
                state->trim_threshold = (unsigned int)-1;
                igArena_free(chunk2mem(oldTop));
                state->trim_threshold = trimThreshold;
            } else if (oldSize != 0) {
                set_fencepost(oldTop);
                oldTop->prevInUse = 1;
                set_fencepost(chunk_at_offset(oldTop, 4));
                chunk_at_offset(oldTop, 4)->prevInUse = 1;
            }
            return chunk2mem(p);
        }
        if (tries < 2) {
            tries++;
            if (trimAll(false)) {
                continue;
            }
            if (trimAll(true)) {
                continue;
            }
        }
        if (allocationFailure(rb, 3) != 0) {
            continue;
        }
        if (isAssertOnSystemMemoryExhausted()) {
            igSystemMemoryStatistics stats;
            igSystemMemoryManager->getSystemMemoryStatistics(stats);
            igDisplayMemoryPoolStatistics(0, this);
            IG_MEMORY_POOL_ASSERT_MESSAGE(false, ("igArenaMemoryPool(E103): %s memory exhausted.\nThis pool's (index %d) statistics:\n    Total allocated:                      %u\n    Total freed:                          %u\n    Net allocated:                        %u\n    Net allocated high:                   %u\n    Total allocated with overhead:        %u\n    Total freed with overhead:            %u\n    Net allocated with overhead:          %u\n    Net allocated high with overhead:     %u\n    Total allocation count:               %u\n    Total free count:                     %u\n    Net allocation count:                 %u\n    Net allocation count high:            %u\nThe system pool's statistics:\n    totalSystemMemorySize:                %d\n    allocationSpan:                       %d\n    maximumSpan:                          %d\n    allocatedAndInUse:                    %d\n    allocatedAndAvailable:                %d\n    freeFromTop:                          %d\n", _size != 0 ?"Raw" :"System", _poolIndex,
                                       (unsigned int)getLocalAllocated(), (unsigned int)getLocalFreed(), (unsigned int)getLocalNetAllocated(),
                                       (unsigned int)getLocalNetAllocatedHigh(), (unsigned int)getLocalAllocatedWithOverhead(),
                                       (unsigned int)getLocalFreedWithOverhead(), (unsigned int)getLocalNetAllocatedWithOverhead(),
                                       (unsigned int)getLocalNetAllocatedWithOverheadHigh(), (unsigned int)getLocalAllocationCount(),
                                       (unsigned int)getLocalFreeCount(), (unsigned int)getLocalNetAllocationCount(),
                                       (unsigned int)getLocalNetAllocationCountHigh(), stats.totalSystemMemorySize,
                                       stats.allocationSpan, stats.maximumSpan, stats.allocatedAndInUse,
                                       stats.allocatedAndAvailable, stats.freeFromTop));
        }
        return 0;
    }
}

/* dlmalloc's sYSTRIm: gives the pages at the end of the top chunk back to the system, keeping `pad`
 * bytes and, unless forced, the pool's pre-size. */
int igArenaMemoryPool::igArenaSystemTrim(unsigned int pad, bool evenPresized)
{
    igArenaState *state = _arenaState;
    unsigned int topSize;
    int extra;
    char *released;
    unsigned int pageSize = state->pagesize;
    if (state->top != unsorted_chunks(state) && _size == 0) {
        igArenaChunk *top = state->top;
        unsigned int payload = alignedPayloadSize(top);
        topSize = payload + (top->words + 1) * 4;
        extra = ((topSize - pad - MINSIZE + (pageSize - 1)) / pageSize - 1) * pageSize;
        if (_preSize != 0 && !evenPresized) {
            if (_systemAllocated - extra < _preSize) {
                unsigned int surplus = (int)_systemAllocated - _preSize;
                extra = ((surplus + (pageSize - 1)) / pageSize - 1) * pageSize;
            }
        }
        if (evenPresized) {
            _poolPreSized = 0;
        }
        if (extra > 0) {
            released = (char *)state->top + topSize - extra;
            arenaDeallocate(released, extra);
            state->sbrked_mem -= extra;
            set_head(this, state->top, (unsigned int)-1, topSize - extra, 0);
            state->top->prevInUse = 1;
            arenaBlockManagement(released, -extra);
            IG_MEMORY_POOL_CHECK_MODERATE(igArenaDoCheckMallocState());
            return 1;
        }
    }
    return 0;
}

bool igArenaMemoryPool::trim(bool evenPresized)
{
    int count;
    int cap;
    igArenaState *a;
    int i;
    bool trimmed;
    a = _arenaState;
    trimmed = false;
    consolidate();
    if (_size != 0) {
        return false;
    }
    count = a->blockCount;
    if (count < 0 || (cap = a->blockCapacity) < 0 || count > cap) {
        IG_MEMORY_POOL_REPORT_NOTIFICATION(("igArenaMemoryPool::trim(E76): Arena block list data corrupted."));
        return false;
    }
    for (i = a->blockCount - 2; i >= 0; i -= 2) {
        if (trimArenaBlock(i, a->blocks[i], a->blocks[i + 1]) == g_resultSuccess) {
            if (i < a->blockCount - 2) {
                memcpy(a->blocks + i, a->blocks + (i + 2), (a->blockCount - (i + 2)) * 4);
            }
            trimmed = true;
            a->blocks[a->blockCount - 1] = 0;
            a->blocks[a->blockCount - 2] = 0;
            a->blockCount = a->blockCount - 2;
        }
    }
    igArenaSystemTrim(a->top_pad, evenPresized);
    return trimmed;
}

/* Walks one system block of the arena. When every chunk in it is free it unlinks them, moves the top
 * pointer off the block if it was there, and gives the block's pages back to the system. */
igResult igArenaMemoryPool::trimArenaBlock(int index, igArenaChunk *start, igArenaChunk *end)
{
    igArenaChunk *top = _arenaState->top;
    igArenaChunk *walk = start;
    igArenaChunk *hi = (igArenaChunk *)getHighestAddress();
    igArenaChunk *lo = (igArenaChunk *)getLowestAddress();
    igArenaChunk *n;
    unsigned int size = 0;
    int count = 0;
    int inUse = 0;
    bool ok = false;
    if (start < lo || hi < start) {
        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::trimArenaBlock(E77): At index %d, block (0x%x) is not in a valid range (0x%x-0x%x).", index, start, lo, hi));
        return g_resultFailure;
    }
    if (end < lo || hi < end) {
        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::trimArenaBlock(E78): At index %d, block end (0x%x) is not in a valid range (0x%x-0x%x).", index, end, lo, hi));
        return g_resultFailure;
    }
    if (end < start) {
        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::trimArenaBlock(E79): At index %d, the end block (0x%x) is less than the start block (0x%x).", index, end, start));
        return g_resultFailure;
    }
    if (!start->prevInUse) {
        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::trimArenaBlock(E80): Arena (0x%x) corrupted.  First block should have had previous in use bit set."));
        return g_resultFailure;
    }
    /* A block that starts at the top chunk has nothing to walk. A jump to the release fits retail; the walk inside an
     * if block compiles to other registers. */
    if (start == top) {
        goto reset;
    }
    /* The jumps to `bad` pass the test after the loop, as in retail; a break would run it. */
    while (walk < end) {
        size = chunksize(walk);
        n = chunk_at_offset(walk, size);
        if (walk == top) {
            walk = n;
            break;
        }
        int min = _smallestChunkSize;
        if (size < min) {
            if ((char *)end - (char *)walk <= min) {
                ok = true;
                break;
            }
            if (n->getSize() < min) {
                if ((char *)end - (char *)n <= min * 2) {
                    ok = true;
                    break;
                }
            }
            goto bad;
        }
        if (n->prevInUse) {
            inUse++;
        }
        if (n > end || n < walk) {
            goto bad;
        }
        walk = n;
        count++;
    }
    if (walk != end && !ok) {
bad:
        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::trimArenaBlock(E81): The block at 0x%x at block index %d chunk index %d has an invalid chunk size 0x%x.  Arena start is 0x%x, end is 0x%x", walk, index, count, size, start, end));
        return g_resultFailure;
    }
    if (inUse == 0) {
        {
            igResult removed = trimFreeBlockRange(start, end);
        }
reset:
        if (top >= start && top < end) {
            _arenaState->top = unsorted_chunks(_arenaState);
        }
        unsigned int pageMask = igSystemMemoryManager->getPageSize() - 1;
        start = (igArenaChunk *)((unsigned int)start & ~pageMask);
        end = (igArenaChunk *)(((unsigned int)end + pageMask) & ~pageMask);
        arenaDeallocate(start, (char *)end - (char *)start);
        return g_resultSuccess;
    }
    return g_resultFailure;
}

igResult igArenaMemoryPool::trimFreeBlockRange(igArenaChunk *start, igArenaChunk *end)
{
    igArenaState *state = _arenaState;
    int i;
    igArenaChunk *bin = bin_at(state, 1);
    igArenaChunk *p;
    igArenaChunk *previous;
    for (i = 1; i < NBINS; i++, bin = next_bin(bin)) {
        p = chunkLinks(bin)->bk;
        while (p != bin) {
            if (p >= start && p < end) {
                previous = chunkLinks(p)->fd;
                p = chunkLinks(p)->bk;
                chunkLinks(previous)->bk = p;
                chunkLinks(p)->fd = previous;
            } else {
                p = chunkLinks(p)->bk;
            }
        }
    }
    p = state->last_remainder;
    if (p != 0 && p >= start && p < end) {
        state->last_remainder = 0;
    }
    return g_resultSuccess;
}

/* dlmalloc's mALLOc: a fast bin or small bin of the exact size, then the unsorted list (binning what
 * does not fit), the request's large bin, the next non-empty bin by the bin map, and last the top
 * chunk. A pool with the top-only option goes straight to the top. When the top is too small, a pool
 * on raw memory, or one not pre-sized, consolidates the fast bins and tries once more before the
 * system is asked. */
void *igArenaMemoryPool::igArena_malloc(unsigned int bytes)
{
    igArenaState *state;
    unsigned int nb;
    unsigned int idx;
    igArenaChunk *bin;
    igArenaChunk **fb;
    igArenaChunk *victim;
    unsigned int size;
    int victimIndex;
    igArenaChunk *remainder;
    unsigned int remainderSize;
    unsigned int block;
    unsigned int bit;
    unsigned int map;
    igArenaChunk *fwd;
    igArenaChunk *bck;
    int attempt;
    if (testHeapIntegrityCheckLevel(kHeavyChecking)) {
        igArenaCheckMallocState check(this);
    }
    state = _arenaState;
    attempt = 1;
    nb = 0;
    if (REQUEST_OUT_OF_RANGE(bytes)) {
        if (allocationFailure(bytes, attempt) == 0) {
            return 0;
        }
    } else {
        unsigned int smallest = _smallestChunkSize;
        nb = (bytes + headerBytesFor(bytes, (unsigned int)_poolIndex >> 1) + MALLOC_ALIGN_MASK) & ~MALLOC_ALIGN_MASK;
        if (nb < smallest) {
            nb = smallest;
        }
    }
    for (;;) {
        if (hasPoolOption(_poolOptionFlags, kContiguous)) {
            goto use_top;
        }
        if (!have_anychunks(state)) {
            if (state->max_fast == 0) {
                consolidate();
            }
            goto use_top;
        }
        if (nb <= state->max_fast) {
            fb = &state->fastbins[fastbin_index(nb)];
            if ((victim = *fb) != 0) {
                *fb = chunkLinks(victim)->fd;
                setChunkPayload(victim, bytes, nb);
                IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckRemallocedChunk(victim, nb));
                return chunk2mem(victim);
            }
        }
        if (in_smallbin_range(nb)) {
            idx = smallbin_index(nb);
            bin = bin_at(state, idx);
            if ((victim = chunkLinks(bin)->bk) != bin) {
                setChunkPayload(victim, bytes, nb);
                igArenaChunk *previous = chunkLinks(victim)->bk;
                chunk_at_offset(victim, nb)->prevInUse = 1;
                chunkLinks(bin)->bk = previous;
                chunkLinks(previous)->fd = bin;
                IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckMallocedChunk(victim, nb));
                return chunk2mem(victim);
            }
        } else {
            idx = largebin_index(nb);
            if (have_fastchunks(state)) {
                consolidate();
            }
        }
        while ((victim = chunkLinks(unsorted_chunks(state))->bk) != unsorted_chunks(state)) {
            igArenaChunk *previous = chunkLinks(victim)->bk;
            size = chunksize(victim);
            if (in_smallbin_range(nb) && previous == unsorted_chunks(state) && victim == state->last_remainder && size > nb + MINSIZE) {
                remainderSize = size - nb;
                remainder = chunk_at_offset(victim, nb);
                set_head(this, victim, bytes, nb, 0);
                victim->prevInUse = 1;
                set_head(this, remainder, (unsigned int)-1, remainderSize, 0);
                remainder->prevInUse = 1;
                set_foot(remainder, remainderSize);
                chunkLinks(unsorted_chunks(state))->bk = remainder;
                chunkLinks(unsorted_chunks(state))->fd = remainder;
                state->last_remainder = remainder;
                chunkLinks(remainder)->bk = unsorted_chunks(state);
                chunkLinks(remainder)->fd = unsorted_chunks(state);
                IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckMallocedChunk(victim, nb));
                return chunk2mem(victim);
            }
            chunkLinks(unsorted_chunks(state))->bk = previous;
            chunkLinks(previous)->fd = unsorted_chunks(state);
            if (size == nb) {
                chunk_at_offset(victim, size)->prevInUse = 1;
                setChunkPayload(victim, bytes, size);
                IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckMallocedChunk(victim, nb));
                return chunk2mem(victim);
            }
            if (in_smallbin_range(size)) {
                victimIndex = smallbin_index(size);
                bck = bin_at(state, victimIndex);
                fwd = chunkLinks(bck)->fd;
            } else {
                victimIndex = largebin_index(size);
                bck = bin_at(state, victimIndex);
                fwd = chunkLinks(bck)->fd;
                if (fwd != bck) {
                    if (size < chunksize(chunkLinks(bck)->bk)) {
                        fwd = bck;
                        bck = chunkLinks(bck)->bk;
                    } else if (!in_smallbin_range(size)) {
                        size |= 1;
                        while (size < chunksize(fwd)) {
                            fwd = chunkLinks(fwd)->fd;
                        }
                        bck = chunkLinks(fwd)->bk;
                    }
                }
            }
            mark_bin(state, victimIndex);
            chunkLinks(victim)->bk = bck;
            chunkLinks(victim)->fd = fwd;
            chunkLinks(fwd)->bk = victim;
            chunkLinks(bck)->fd = victim;
        }
        if (!in_smallbin_range(nb)) {
            bin = bin_at(state, idx);
            for (victim = chunkLinks(bin)->bk; victim != bin; victim = chunkLinks(victim)->bk) {
                size = chunksize(victim);
                if (size >= nb) {
                    remainderSize = size - nb;
                    unlink_chunk(victim);
                    if (remainderSize < MINSIZE) {
                        chunk_at_offset(victim, size)->prevInUse = 1;
                        setChunkPayload(victim, bytes, size);
                        IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckMallocedChunk(victim, size));
                        return chunk2mem(victim);
                    } else {
                        remainder = chunk_at_offset(victim, nb);
                        set_head(this, victim, bytes, nb, 0);
                        victim->prevInUse = 1;
                        set_head(this, remainder, (unsigned int)-1, remainderSize, 0);
                        remainder->prevInUse = 1;
                        set_foot(remainder, remainderSize);
                        chunkLinks(unsorted_chunks(state))->bk = remainder;
                        chunkLinks(unsorted_chunks(state))->fd = remainder;
                        chunkLinks(remainder)->bk = unsorted_chunks(state);
                        chunkLinks(remainder)->fd = unsorted_chunks(state);
                        IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckMallocedChunk(victim, nb));
                        return chunk2mem(victim);
                    }
                }
            }
        }
        ++idx;
        bin = bin_at(state, idx);
        block = idx2block(idx);
        map = state->binmap[block];
        bit = idx2bit(idx);
        for (;;) {
            if (bit > map || bit == 0) {
                do {
                    if (++block >= BINMAPSIZE) {
                        goto use_top;
                    }
                } while ((map = state->binmap[block]) == 0);
                bin = bin_at(state, block << BINMAPSHIFT);
                bit = 1;
            }
            while ((bit & map) == 0) {
                bin = next_bin(bin);
                bit <<= 1;
                IG_MEMORY_POOL_ASSERT_MESSAGE(bit != 0, IG_MEMORY_POOL_ERROR_MESSAGE("(E59) Corrupted control structure."));
            }
            victim = chunkLinks(bin)->bk;
            if (victim == bin) {
                state->binmap[block] = map &= ~bit;
                bin = next_bin(bin);
                bit <<= 1;
            } else {
                size = chunksize(victim);
                IG_MEMORY_POOL_ASSERT_MESSAGE(size >= nb, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E60) Corrupted block header.", victim));
                remainderSize = size - nb;
                bck = chunkLinks(victim)->bk;
                chunkLinks(bin)->bk = bck;
                chunkLinks(bck)->fd = bin;
                if (remainderSize < MINSIZE) {
                    chunk_at_offset(victim, size)->prevInUse = 1;
                    setChunkPayload(victim, bytes, size);
                    IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckMallocedChunk(victim, size));
                    return chunk2mem(victim);
                } else {
                    remainder = chunk_at_offset(victim, nb);
                    set_head(this, victim, bytes, nb, 0);
                    victim->prevInUse = 1;
                    set_head(this, remainder, (unsigned int)-1, remainderSize, 0);
                    remainder->prevInUse = 1;
                    set_foot(remainder, remainderSize);
                    chunkLinks(unsorted_chunks(state))->bk = remainder;
                    chunkLinks(unsorted_chunks(state))->fd = remainder;
                    chunkLinks(remainder)->bk = unsorted_chunks(state);
                    chunkLinks(remainder)->fd = unsorted_chunks(state);
                    if (in_smallbin_range(nb)) {
                        state->last_remainder = remainder;
                    }
                    IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckMallocedChunk(victim, nb));
                    return chunk2mem(victim);
                }
            }
        }
    use_top: /* dlmalloc's own label and jumps */
        victim = state->top;
        size = chunksize(victim);
        if (size >= nb + MINSIZE) {
            IG_MEMORY_POOL_ASSERT_QUICK_BLOCK_CHECK(state->top, "igArena_malloc (E67)");
            remainderSize = size - nb;
            remainder = chunk_at_offset(victim, nb);
            state->top = remainder;
            set_head(this, victim, bytes, nb, 0);
            victim->prevInUse = 1;
            set_head(this, remainder, (unsigned int)-1, remainderSize, 0);
            remainder->prevInUse = 1;
            IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckMallocedChunk(victim, nb));
            return chunk2mem(victim);
        }
        if (_size != 0 || _poolPreSized == 0) {
            if (attempt-- != 0) {
                consolidate();
                continue;
            }
        }
        return igArenaSystemMalloc(nb, bytes);
    }
}

/* dlmalloc's fREe: a small chunk goes on its fast bin; any other is merged with its free neighbours
 * and put on the unsorted list or into the top chunk, and a large enough result consolidates the
 * fast bins and trims the top. */
void igArenaMemoryPool::igArena_free(void *mem)
{
    igArenaState *state;
    igArenaChunk *p;
    unsigned int size;
    igArenaChunk **fb;
    igArenaChunk *nextchunk;
    unsigned int nextsize;
    int nextinuse;
    unsigned int prevsize;
    igArenaChunk *bck;
    igArenaChunk *fwd;
    if (testHeapIntegrityCheckLevel(kHeavyChecking)) {
        igArenaCheckMallocState check(this);
    }
    state = _arenaState;
    if (mem != 0) {
        p = mem2chunk(mem);
        size = chunksize(p);
        IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckInUseChunk(p));
        if (size <= state->max_fast) {
            set_fastchunks(state);
            fb = &state->fastbins[fastbin_index(size)];
            setForwardLink(p, *fb);
            *fb = p;
        } else if (!chunk_is_mmapped(p)) {
            set_anychunks(state);
            nextchunk = chunk_at_offset(p, size);
            nextsize = chunksize(nextchunk);
            if (!p->prevInUse) {
                prevsize = prev_size(p);
                size += prevsize;
                p = (igArenaChunk *)((char *)p - prevsize);
                unlink_chunk(p);
            }
            if (nextchunk != state->top) {
                nextinuse = chunk_at_offset(nextchunk, nextsize)->prevInUse;
                nextchunk->prevInUse = 0;
                if (!nextinuse) {
                    unlink_chunk(nextchunk);
                    size += nextsize;
                }
                set_head(this, p, (unsigned int)-1, size, 0);
                p->prevInUse = 1;
                set_foot(p, size);
                bck = unsorted_chunks(state);
                fwd = chunkLinks(bck)->fd;
                chunkLinks(p)->bk = bck;
                chunkLinks(p)->fd = fwd;
                chunkLinks(bck)->fd = p;
                chunkLinks(fwd)->bk = p;
                IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckFreeChunk(p));
            } else {
                size += nextsize;
                set_head(this, p, (unsigned int)-1, size, 0);
                p->prevInUse = 1;
                state->top = p;
                IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckChunk(p));
            }
            if (size >= FASTBIN_CONSOLIDATION_THRESHOLD) {
                if (have_fastchunks(state)) {
                    consolidate();
                }
                if (chunksize(state->top) >= state->trim_threshold) {
                    igArenaSystemTrim(state->top_pad, false);
                }
            }
        }
    }
}

/* dlmalloc's malloc_consolidate: empties the fast bins, merging each chunk with its free neighbours
 * and putting the result on the unsorted list or into the top chunk. A state not yet set up is
 * initialised instead. */
void igArenaMemoryPool::consolidate()
{
    igArenaState *state;
    igArenaChunk **fb;
    igArenaChunk **maxfb;
    igArenaChunk *p;
    unsigned int size;
    igArenaChunk *nextp;
    igArenaChunk *unsortedBin;
    igArenaChunk *firstUnsorted;
    igArenaChunk *nextchunk;
    unsigned int nextsize;
    unsigned int prevsize;
    int nextinuse;
    if (testHeapIntegrityCheckLevel(kHeavyChecking)) {
        igArenaCheckMallocState check(this);
    }
    state = _arenaState;
    if (state->max_fast != 0) {
        clear_fastchunks(state);
        unsortedBin = unsorted_chunks(state);
        maxfb = &state->fastbins[fastbin_index(state->max_fast)];
        fb = &state->fastbins[0];
        do {
            if ((p = *fb) != 0) {
                *fb = 0;
                do {
                    IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckInUseChunk(p));
                    nextp = chunkLinks(p)->fd;
                    size = chunksize(p);
                    nextchunk = chunk_at_offset(p, size);
                    nextsize = chunksize(nextchunk);
                    if (!p->prevInUse) {
                        prevsize = prev_size(p);
                        size += prevsize;
                        p = (igArenaChunk *)((char *)p - prevsize);
                        unlink_chunk(p);
                    }
                    if (nextchunk != state->top) {
                        nextinuse = chunk_at_offset(nextchunk, nextsize)->prevInUse;
                        nextchunk->prevInUse = 0;
                        if (!nextinuse) {
                            size += nextsize;
                            unlink_chunk(nextchunk);
                        }
                        firstUnsorted = chunkLinks(unsortedBin)->fd;
                        chunkLinks(unsortedBin)->fd = p;
                        chunkLinks(firstUnsorted)->bk = p;
                        set_head_size(p, size);
                        p->prevInUse = 1;
                        chunkLinks(p)->bk = unsortedBin;
                        chunkLinks(p)->fd = firstUnsorted;
                        set_foot(p, size);
                    } else {
                        size += nextsize;
                        set_head_size(p, size);
                        p->prevInUse = 1;
                        state->top = p;
                    }
                } while ((p = nextp) != 0);
            }
        } while (fb++ != maxfb);
    } else {
        igArenaInitState();
        IG_MEMORY_POOL_CHECK_MODERATE(igArenaDoCheckMallocState());
    }
}

/* dlmalloc's rEALLOc, with the header's size taken into account: a request that moves the chunk
 * between the 4-byte and the 12-byte header keeps the larger header when the chunk already has it,
 * and otherwise moves the payload to its new offset. The chunk is resized in place when it is big
 * enough or can grow into the top or a free neighbour; otherwise a new chunk is allocated, the
 * payload copied and the old chunk freed. A system-mapped chunk cannot be resized. */
void *igArenaMemoryPool::igArena_realloc(void *oldmem, unsigned int bytes)
{
    igArenaState *state;
    unsigned int nb;
    igArenaChunk *oldp;
    unsigned int oldsize;
    igArenaChunk *newp;
    unsigned int newsize;
    char *newmem;
    igArenaChunk *next;
    igArenaChunk *remainder;
    unsigned int remainderSize;
    unsigned int copysize;
    unsigned int ncopies;
    unsigned int *s;
    unsigned int *d;
    unsigned int oldHeader;
    unsigned int newHeader;
    bool keepHeader;
    int prevInUse;
    if (testHeapIntegrityCheckLevel(kHeavyChecking)) {
        igArenaCheckMallocState check(this);
    }
    state = _arenaState;
    nb = 0;
    keepHeader = false;
    if (oldmem == 0) {
        return igArena_malloc(bytes);
    }
    if (REQUEST_OUT_OF_RANGE(bytes)) {
        if (allocationFailure(bytes, 1) == 0) {
            return 0;
        }
    } else {
        unsigned int smallest = _smallestChunkSize;
        nb = (bytes + headerBytesFor(bytes, (unsigned int)_poolIndex >> 1) + MALLOC_ALIGN_MASK) & ~MALLOC_ALIGN_MASK;
        if (nb < smallest) {
            nb = smallest;
        }
    }
    for (;;) {
        oldp = mem2chunk(oldmem);
        oldsize = chunksize(oldp);
        oldHeader = oldp->extended == 0 ? 4 : 12;
        prevInUse = prev_inuse(oldp);
        newHeader = headerBytesFor(bytes, (unsigned int)_poolIndex >> 1);
        if (newHeader < oldHeader) {
            keepHeader = true;
            nb += oldHeader - newHeader;
            newHeader = oldHeader;
        }
        IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckInUseChunk(oldp));
        if (!chunk_is_mmapped(oldp)) {
            if (oldsize >= nb) {
                if (oldsize - nb < MINSIZE) {
                    if (newHeader != oldHeader) {
                        memmove((char *)oldp + newHeader, (char *)oldp + oldHeader, bytes);
                        set_head(this, oldp, bytes, oldsize, 0);
                        oldp->prevInUse = prevInUse;
                        return chunk2mem(oldp);
                    }
                    setChunkPayload(oldp, bytes, oldsize);
                    return chunk2mem(oldp);
                }
                newp = oldp;
                newsize = oldsize;
            } else {
                next = chunk_at_offset(oldp, oldsize);
                if (next == state->top && (newsize = oldsize + chunksize(next)) >= nb + MINSIZE) {
                    if (newHeader != oldHeader) {
                        memmove((char *)oldp + newHeader, (char *)oldp + oldHeader, oldp->getSize());
                    }
                    set_head(this, oldp, bytes, nb, 0);
                    oldp->prevInUse = prevInUse;
                    state->top = chunk_at_offset(oldp, nb);
                    set_head(this, state->top, (unsigned int)-1, newsize - nb, 0);
                    state->top->prevInUse = 1;
                    return chunk2mem(oldp);
                } else if (next != state->top && !inuse(next) && (newsize = oldsize + chunksize(next)) >= nb) {
                    newp = oldp;
                    unlink_chunk(next);
                } else {
                    newmem = (char *)igArena_malloc(bytes);
                    if (newmem == 0) {
                        return 0;
                    }
                    newp = mem2chunk(newmem);
                    newsize = chunksize(newp);
                    prevInUse = prev_inuse(oldp);
                    if (newp == next) {
                        IG_MEMORY_POOL_CHECK_HEAVY(igArenaDoCheckMallocState());
                        newsize += oldsize;
                        newp = oldp;
                    } else {
                        copysize = oldsize - 4;
                        s = (unsigned int *)oldmem;
                        d = (unsigned int *)newmem;
                        ncopies = copysize / 4;
                        IG_MEMORY_POOL_ASSERT(ncopies >= 3);
                        if (ncopies > 9) {
                            memcpy(d, s, copysize);
                        } else {
                            d[0] = s[0];
                            d[1] = s[1];
                            d[2] = s[2];
                            if (ncopies > 4) {
                                d[3] = s[3];
                                d[4] = s[4];
                                if (ncopies > 6) {
                                    d[5] = s[5];
                                    d[6] = s[6];
                                    if (ncopies > 8) {
                                        d[7] = s[7];
                                        d[8] = s[8];
                                    }
                                }
                            }
                        }
                        igArena_free(oldmem);
                        IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckInUseChunk(newp));
                        return chunk2mem(newp);
                    }
                }
            }
            IG_MEMORY_POOL_ASSERT((igUnsignedInt)(newsize) >= (igUnsignedInt)(nb));
            remainderSize = newsize - nb;
            if (remainderSize == 0) {
                if (newHeader != oldHeader) {
                    memmove((char *)newp + newHeader, (char *)newp + oldHeader, bytes);
                }
                setChunkPayload(newp, bytes, nb);
                chunk_at_offset(newp, chunksize(newp))->prevInUse = 1;
                chunk_at_offset(newp, nb)->prevInUse = 1;
            } else if (remainderSize < MINSIZE) {
                if (newHeader != oldHeader) {
                    memmove((char *)newp + newHeader, (char *)newp + oldHeader, bytes);
                }
                set_head(this, newp, bytes, newsize, 0);
                newp->prevInUse = prevInUse;
                chunk_at_offset(newp, chunksize(newp))->prevInUse = 1;
                IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckInUseChunk(newp));
                return chunk2mem(newp);
            } else {
                if (keepHeader) {
                    setChunkPayload(newp, bytes, nb);
                } else {
                    if (newHeader != oldHeader) {
                        memmove((char *)newp + newHeader, (char *)newp + oldHeader, bytes);
                    }
                    set_head(this, newp, bytes, nb, 0);
                    newp->prevInUse = prevInUse;
                }
                remainder = chunk_at_offset(newp, nb);
                set_head(this, remainder, (unsigned int)-1, remainderSize, 0);
                remainder->prevInUse = 1;
                chunk_at_offset(remainder, remainderSize)->prevInUse = 1;
                igArena_free(chunk2mem(remainder));
            }
            IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckInUseChunk(newp));
            return chunk2mem(newp);
        }
        IG_MEMORY_POOL_CHECK_MODERATE(igArenaDoCheckMallocState());
        if (allocationFailure(bytes, 3) == 0) {
            if (isAssertOnSystemMemoryExhausted()) {
                igSystemMemoryStatistics stats;
                igSystemMemoryManager->getSystemMemoryStatistics(stats);
                IG_MEMORY_POOL_ASSERT_MESSAGE(false, ("igArenaMemoryPool(E104): %s memory exhausted.\nThis pool's (index %d) statistics:\n    Total allocated:                      %u\n    Total freed:                          %u\n    Net allocated:                        %u\n    Net allocated high:                   %u\n    Total allocated with overhead:        %u\n    Total freed with overhead:            %u\n    Net allocated with overhead:          %u\n    Net allocated high with overhead:     %u\n    Total allocation count:               %u\n    Total free count:                     %u\n    Net allocation count:                 %u\n    Net allocation count high:            %u\nThe system pool's statistics:\n    totalSystemMemorySize:                %d\n    allocationSpan:                       %d\n    maximumSpan:                          %d\n    allocatedAndInUse:                    %d\n    allocatedAndAvailable:                %d\n    freeFromTop:                          %d\n", _size != 0 ?"Raw" :"System", _poolIndex,
                                           (unsigned int)getLocalAllocated(), (unsigned int)getLocalFreed(),
                                           (unsigned int)getLocalNetAllocated(), (unsigned int)getLocalNetAllocatedHigh(),
                                           (unsigned int)getLocalAllocatedWithOverhead(), (unsigned int)getLocalFreedWithOverhead(),
                                           (unsigned int)getLocalNetAllocatedWithOverhead(), (unsigned int)getLocalNetAllocatedWithOverheadHigh(),
                                           (unsigned int)getLocalAllocationCount(), (unsigned int)getLocalFreeCount(),
                                           (unsigned int)getLocalNetAllocationCount(), (unsigned int)getLocalNetAllocationCountHigh(),
                                           stats.totalSystemMemorySize, stats.allocationSpan, stats.maximumSpan,
                                           stats.allocatedAndInUse, stats.allocatedAndAvailable, stats.freeFromTop));
            }
            return 0;
        }
    }
}

/* dlmalloc's mEMALIGn: allocates with room to spare, then gives back the part before the aligned
 * address and, when it is big enough to stand as a chunk, the part after the request. */
void *igArenaMemoryPool::igArena_memalign(unsigned int alignment, unsigned int bytes)
{
    unsigned int nb;
    char *m;
    igArenaChunk *p;
    char *brk;
    igArenaChunk *newp;
    unsigned int newsize;
    unsigned int leadsize;
    igArenaChunk *remainder;
    unsigned int remainderSize;
    unsigned int size;
    if (testHeapIntegrityCheckLevel(kHeavyChecking)) {
        igArenaCheckMallocState check(this);
    }
    nb = 0;
    if (alignment <= 8) {
        return igArena_malloc(bytes);
    }
    if (alignment < MINSIZE) {
        alignment = MINSIZE;
    }
    if ((alignment & (alignment - 1)) != 0) {
        unsigned int a = 16;
        while (a < alignment) {
            a <<= 1;
        }
        alignment = a;
    }
    if (REQUEST_OUT_OF_RANGE(bytes)) {
        if (allocationFailure(bytes, 1) == 0) {
            return 0;
        }
    } else {
        nb = (bytes + headerBytesFor(bytes, (unsigned int)_poolIndex >> 1) + MALLOC_ALIGN_MASK) & ~MALLOC_ALIGN_MASK;
        if (nb < _smallestChunkSize) {
            nb = _smallestChunkSize;
        }
    }
    m = (char *)igArena_malloc(nb + alignment + MINSIZE);
    if (m == 0) {
        return 0;
    }
    p = mem2chunk(m);
    size = chunksize(p);
    if ((unsigned int)m % alignment != 0) {
        brk = (char *)(((unsigned int)m + alignment - 1) & -(int)alignment) - headerBytesFor(bytes, (unsigned int)_poolIndex >> 1);
        if ((unsigned int)(brk - (char *)p) < MINSIZE) {
            brk += alignment;
        }
        newp = (igArenaChunk *)brk;
        leadsize = brk - (char *)p;
        newsize = size - leadsize;
        remainderSize = newsize - nb;
        if (remainderSize >= _smallestChunkSize) {
            newsize -= remainderSize;
        } else {
            remainderSize = 0;
        }
        remainder = (igArenaChunk *)(brk + newsize);
        if (chunk_is_mmapped(p)) {
            ((unsigned int *)newp)[-1] = leadsize + prev_size(p);
            set_head(this, newp, (unsigned int)-1, newsize, 1);
            newp->prevInUse = 0;
            return chunk2mem(newp);
        }
        set_head(this, newp, bytes, newsize, 0);
        newp->prevInUse = 1;
        remainder->prevInUse = 1;
        if (remainderSize != 0) {
            set_head(this, remainder, (unsigned int)-1, remainderSize, 0);
            remainder->prevInUse = 1;
            chunk_at_offset(remainder, remainderSize)->prevInUse = 1;
        }
        {
            int used = prev_inuse(p);
            set_head(this, p, (unsigned int)-1, leadsize, 0);
            p->prevInUse = used;
        }
        igArena_free(chunk2mem(p));
        if (remainderSize != 0) {
            igArena_free(chunk2mem(remainder));
        } else {
            IG_PRINTF(("remainder was empty.\n"));
        }
        p = newp;
        IG_MEMORY_POOL_ASSERT_MESSAGE(newsize >= nb && (unsigned int)chunk2mem(p) % alignment == 0, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E64) Corrupted block.", p));
    } else if (!chunk_is_mmapped(p)) {
        if (size >= nb + _smallestChunkSize) {
            remainder = chunk_at_offset(p, nb);
            remainderSize = size - nb;
            set_head(this, remainder, (unsigned int)-1, remainderSize, 0);
            remainder->prevInUse = 1;
            newsize = size - remainderSize;
            setChunkPayload(p, bytes, newsize);
            igArena_free(chunk2mem(remainder));
        } else {
            setChunkPayload(p, bytes, size);
        }
    }
    IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckInUseChunk(p));
    return chunk2mem(p);
}

igResult igArenaMemoryPool::configureFromInfo(igMemoryPoolInfo *memoryPoolInfo)
{
    igResult result;
    result = igMemoryPool::configureFromInfo(memoryPoolInfo);
    const char *options = memoryPoolInfo->getReleaseOptions();
    const char *integrityCheck = memoryPoolInfo->getReleaseChecking();
    const char *messages = memoryPoolInfo->getReleaseMessages();
    if (options != 0) {
        int flags = 0;
        if (strstr(options, "Fill") != 0) {
            flags |= kFillMemory;
        }
        if (strstr(options, "Zero") != 0) {
            flags |= kZeroMemory;
        }
        if (strstr(options, "Sentinels") != 0) {
            flags |= kSentinels;
        }
        if (strstr(options, "Contiguous") != 0) {
            flags |= kContiguous;
        }
        if (strstr(options, "AutoLock") != 0) {
            flags |= kAutoLock;
        }
        if (strstr(options, "SystemMemoryExhausted") != 0) {
            flags |= kAssertOnSystemMemoryExhausted;
        }
        if (strstr(options, "PreSizeReached") != 0) {
            flags |= kAssertOnPreSizeReached;
        }
        if (strstr(options, "MaxSizeReached") != 0) {
            flags |= kAssertOnMaxSizeReached;
        }
        if (this == ArkCore->getInitialMemoryPool() && (flags & kSentinels) != (_poolOptionFlags & kSentinels)) {
            flags ^= kSentinels;
        }
        setPoolOptionFlags(flags);
    }
    if (integrityCheck != 0) {
        int level = _heapIntegrityCheckLevel;
        if (strstr(integrityCheck, "NoChecking") != 0) {
            level = kNoChecking;
        } else if (strstr(integrityCheck, "LightChecking") != 0) {
            level = kLightChecking;
        } else if (strstr(integrityCheck, "ModerateChecking") != 0) {
            level = kModerateChecking;
        } else if (strstr(integrityCheck, "HeavyChecking") != 0) {
            level = kHeavyChecking;
        }
        _heapIntegrityCheckLevel = level;
    }
    if (messages != 0) {
        int level = _messageLevel;
        if (strstr(messages, "NoMessages") != 0) {
            level = kNoMessages;
        } else if (strstr(messages, "ErrorMessages") != 0) {
            level = kErrorMessages;
        } else if (strstr(messages, "WarningMessages") != 0) {
            level = kWarningMessages;
        } else if (strstr(messages, "Notifications") != 0) {
            level = kNotifications;
        }
        _messageLevel = level;
    }
    return result;
}

void igArenaMemoryPool::activate()
{
    if (!_isActive) {
        clearLocalStatistics();
        _systemAllocated = 0;
        _isActive = true;
        _poolPreSized = 0;
        if (_poolOptionFlags & kAutoLock) {
            igResult result = setAutoLockAllocationState(true);
        }
        if (_preSize != 0) {
            free(malloc(0x10));
        }
    }
}

void igArenaMemoryPool::reset()
{
    if (_size != 0) {
        clearLocalStatistics();
        _systemAllocated = 0;
        if (_arenaState != 0) {
            memset(_arenaState, 0, sizeof(igArenaState));
        }
    } else {
        trim(true);
    }
}

void igArenaMemoryPool::deactivate()
{
    if (_isActive) {
        _isActive = false;
        reset();
    }
}

bool igArenaMemoryPool::isActive() const
{
    return _isActive;
}

void *igArenaMemoryPool::getRawMemoryForPool() const
{
    return _rawMemory;
}

igResult igArenaMemoryPool::setRawMemoryForPool(void *rawMemory, long long bytes, bool isAlchemyMemory)
{
    if (!_isActive) {
        _rawMemory = rawMemory;
        _arenaState->rawMemory = rawMemory;
        unsigned long long usable = bytes & 0xFFFFFFFFFFFFFFFCULL;
        _size = usable;
        _isAlchemyMemory = isAlchemyMemory;
        _arenaState->sbrked_mem = (int)usable;
        _arenaState->max_sbrked_mem = (int)usable;
        _arenaState->systemBytes = (int)usable;
        clearLocalStatistics();
        _systemAllocated = 0;
        _updateGlobalStatistics = isAlchemyMemory;
        return g_resultSuccess;
    }
    return g_resultFailure;
}

bool igArenaMemoryPool::usesAlchemyRawMemory()
{
    return _isAlchemyMemory;
}

bool igArenaMemoryPool::usesRawMemory() const
{
    return 0;
}

igResult igArenaMemoryPool::setAutoLockAllocationState(bool autoLock)
{
    setPoolOptionFlags(autoLock ? _poolOptionFlags | kAutoLock : _poolOptionFlags & ~kAutoLock);
    if (autoLock == false) {
        igSmartPointer<igSemaphore> held = _allocationLock;
        _allocationLock = 0;
        if (held != 0) {
            held->obtainResource(true);
            held->deactivate();
        }
    } else if (autoLock == true) {
        if (_allocationLock != 0) {
            return g_resultSuccess;
        }
        igSmartPointer<igSemaphore> created = igSemaphore::_instantiateRefFromPool(getMemoryPool());
        created->activate();
        _allocationLock = created;
    }
    return g_resultSuccess;
}

igResult igArenaMemoryPool::setPoolSize(long long bytes)
{
    return g_resultFailure;
}

long long igArenaMemoryPool::getPoolSize() const
{
    long long size;

    size = _size;
    if (size != 0) {
        return size;
    }
    return _systemAllocated;
}

igResult igArenaMemoryPool::setMaxSize(long long bytes)
{
    unsigned long long size = _size;
    if (size == 0 || bytes <= size) {
        _maxSize = bytes;
        return g_resultSuccess;
    } else {
        return g_resultFailure;
    }
}

long long igArenaMemoryPool::getMaxSize() const
{
    return _maxSize;
}

igResult igArenaMemoryPool::setPreSize(unsigned int bytes)
{
    _preSize = bytes;
    _poolPreSized = 0;
    if (isActive()) {
        free(malloc(0x10));
    }
    return g_resultSuccess;
}

unsigned int igArenaMemoryPool::getPreSize() const
{
    return _preSize;
}

igResult igArenaMemoryPool::setAlignment(unsigned short bytes)
{
    _alignment = bytes;
    return g_resultSuccess;
}

unsigned short igArenaMemoryPool::getAlignment() const
{
    return _alignment;
}

igResult igArenaMemoryPool::setElementSize(unsigned int bytes)
{
    _elementSize = bytes;
    return g_resultSuccess;
}

unsigned int igArenaMemoryPool::getElementSize() const
{
    return _elementSize;
}

long long igArenaMemoryPool::getLargestAvailableAllocationSize() const
{
    return _maxSize - _localNetAllocatedWithOverhead;
}

long long igArenaMemoryPool::getTotalAllocatedSize() const
{
    return _localNetAllocated;
}

long long igArenaMemoryPool::getTotalAllocatedSizeWithOverhead() const
{
    return _localNetAllocatedWithOverhead;
}

long long igArenaMemoryPool::getTotalAllocatedSizeHigh() const
{
    return _localNetAllocatedHigh;
}

long long igArenaMemoryPool::getTotalAllocatedSizeHighWithOverhead() const
{
    return _localNetAllocatedWithOverheadHigh;
}

int igArenaMemoryPool::getArenaCount() const
{
    int blockCount;
    int arenaCount;

    blockCount = _arenaState->blockCount;
    arenaCount = blockCount >> 1;
    if (blockCount < 0) {
        arenaCount = (blockCount + 1) >> 1;
    }
    return arenaCount;
}

int igArenaMemoryPool::getArenaCountHigh() const
{
    return _arenaState->maxBlockPairs;
}

long long igArenaMemoryPool::getTotalArenaSize() const
{
    long long size;

    size = _size;
    if (size != 0) {
        return size;
    }
    return _systemAllocated;
}

long long igArenaMemoryPool::getTotalFreeSize() const
{
    return _maxSize - _localNetAllocatedWithOverhead;
}

void *igArenaMemoryPool::allocElement()
{
    return malloc(_elementSize);
}

void igArenaMemoryPool::lock()
{
    if (_allocationLock != 0) {
        igResult result = _allocationLock->obtainResource(true);
    }
}

void igArenaMemoryPool::unlock()
{
    if (_allocationLock != 0) {
        igResult result = _allocationLock->releaseResource();
    }
}

void *igArenaMemoryPool::unlockAndReturn(void *mem)
{
    if (_allocationLock != 0) {
        igResult result = _allocationLock->releaseResource();
    }
    return mem;
}

void *igArenaMemoryPool::malloc(unsigned int size)
{
    return memoryOperation(0, size, _alignment);
}

void *igArenaMemoryPool::mallocAligned(unsigned int size, unsigned short alignment)
{
    return memoryOperation(0, size, alignment);
}

void *igArenaMemoryPool::calloc(int elementCount, int elementSize)
{
    int size = elementCount * elementSize;
    void *mem = memoryOperation(0, size, _alignment);
    if (mem != 0) {
        if (size != 0) {
            if (isFillMemory() || !isZeroMemory()) {
                memset(mem, 0, size);
            }
        }
    }
    return mem;
}

void *igArenaMemoryPool::callocAligned(int elementCount, int elementSize, unsigned short alignment)
{
    int size = elementCount * elementSize;
    void *mem = memoryOperation(0, size, alignment);
    if (mem != 0) {
        if (size != 0) {
            if (isFillMemory() || !isZeroMemory()) {
                memset(mem, 0, size);
            }
        }
    }
    return mem;
}

void *igArenaMemoryPool::realloc(void *ptr, unsigned int newSize)
{
    return memoryOperation(ptr, newSize, _alignment);
}

void *igArenaMemoryPool::reallocAligned(void *ptr, unsigned int newSize, unsigned short newAlignment)
{
    return memoryOperation(ptr, newSize, newAlignment);
}

/* Gang allocation: one system block carries every requested block. The block starts with its own
 * byte count; each member is a GangRecord followed by a tagged header and the payload. */
igResult igArenaMemoryPool::gangAlloc(int n, unsigned int *size, void **array)
{
    int guard = 0;
    char *block;
    unsigned total;
    unsigned i;
    if (isUseSentinels()) {
        guard = 12;
    }
    total = guard + 4;
    if (_alignment > 8) {
        unsigned short *alignments = (unsigned short *)malloc((unsigned short)n * 2);
        for (i = 0; i < (unsigned short)n; i++) {
            alignments[i] = _alignment;
        }
        igResult result = gangAllocAligned(n, size, array, alignments);
        free(alignments);
        return result;
    }
    {
        for (i = 0; i < (unsigned short)n; i++) {
            unsigned blockSize = guard + size[i];
            unsigned overhead;
            unsigned chunk;
            overhead = headerBytesFor(blockSize, (unsigned)_poolIndex >> 1);
            chunk = (blockSize + overhead + 3) & ~3;
            if (chunk < 4) {
                chunk = 4;
            }
            /* A member's size with its record, set in two steps: the variable then has a register
             * of its own, as in retail. */
            unsigned entry;
            entry = chunk + 12;
            entry = roundUp8(entry);
            total += entry;
        }
    }
    block = 0;
    for (;;) {
        if ((total + (int)_localNetAllocated) <= _maxSize) {
            block = (char *)malloc(total);
            if (block != 0) {
                /* The write position is declared ahead of `first`, which lives on the stack. */
                char *cursor;
                GangRecord *first;
                igArenaChunk *h;
                _localAllocationCount += (unsigned short)n;
                _localNetAllocationCount += (unsigned short)n;
                block += 4;
            if (_localNetAllocationCountHigh < _localNetAllocationCount) {
                    _localNetAllocationCountHigh = _localNetAllocationCount;
                }
                    *(unsigned *)block = total;
                first = (GangRecord *)(block + 4);
                cursor = block + 12;
                first->offset = 0;
                first->count = (unsigned short)n;
                h = (igArenaChunk *)cursor;
                initBlockHeader(this, h, size[0] + guard, 0, true, false);
                array[0] = chunk2mem(h);
                cursor += chunksize(h);
                if (guard != 0) {
                    ((SentinelHead *)array[0])->mark = HEAD_SENTINEL;
                    ((SentinelHead *)array[0])->offset = sizeof(SentinelHead);
                    array[0] = (char *)array[0] + 8;
                    *(unsigned *)((char *)h + chunksize_signed(h) - 4) = TAIL_SENTINEL;
                    cursor += guard;
                }
                for (i = 1; i < (unsigned short)n; i++) {
                    if ((unsigned)cursor & 7) {
                        cursor += 4;
                    }
                    ((GangRecord *)cursor)->offset = cursor - (char *)first;
                    ((GangRecord *)cursor)->count = 0;
                    cursor += 8;
                    h = (igArenaChunk *)cursor;
                    initBlockHeader(this, h, guard + size[i], 0, true, false);
                    array[i] = chunk2mem(h);
                    cursor += chunksize(h);
                    if (guard != 0) {
                        ((SentinelHead *)array[i])->mark = HEAD_SENTINEL;
                        ((SentinelHead *)array[i])->offset = sizeof(SentinelHead);
                        array[i] = (char *)array[i] + 8;
                        *(unsigned *)((char *)h + chunksize_signed(h) - 4) = TAIL_SENTINEL;
                        cursor += guard;
                    }
                }
            }
            break;
        }
        if (allocationFailure(total, 1) == 0) {
            if (isAssertOnMaxSizeReached()) {
                IG_MEMORY_POOL_ASSERT_MESSAGE((total + (int)_localNetAllocated) <= _maxSize, ("igArenaMemoryPool(E98): Maximum memory size limit of %d bytes reached.  %d bytes already allocated.", (unsigned)_maxSize, (int)_localNetAllocated));
            } else {
                IG_MEMORY_POOL_REPORT_NOTIFICATION(("igMallocMemoryPool[%d](E100) - refused request of %d bytes\nPool has already allocated %u bytes of maximum %u bytes\n", _poolIndex, size, (int)_localNetAllocated, (int)_maxSize));
            }
            break;
        }
    }
    if (block == 0) {
        for (i = 0; i < (unsigned short)n; i++) {
            array[i] = 0;
        }
        return g_resultFailure;
    }
    return g_resultSuccess;
}

igResult igArenaMemoryPool::gangAllocAligned(int n, unsigned int *size, void **array, unsigned short *alignment)
{
    return g_resultFailure;
}

void igArenaMemoryPool::gangFree(unsigned int n, void **array)
{
    GangRecord *record = gangRecord(mem2chunk(*array));
    _localFreeCount += record->count;
    _localNetAllocationCount -= n;
    /* matching construct: one subtraction from an address, one from a pointer; both on pointers are one instruction less */
    free((unsigned int *)((int)record - 4) - 1);
}

/* Allocates a block straight from the system allocator on the pool's behalf. The block always takes
 * the 12-byte header, with `extraMarked` set to tell it from an arena chunk. */
void *igArenaMemoryPool::selfContiguousMalloc(unsigned int size)
{
    char *result;
    int guard;
    lock();
    guard = 0;
    result = 0;
    if (isUseSentinels()) {
        guard = 12;
    }
    for (;;) {
        if ((size + (int)_localNetAllocated) <= _maxSize) {
            igArenaChunk *h;
            unsigned total = size + guard;
            h = (igArenaChunk *)igSystemMemoryManager->systemMalloc(guard + (size + 12));
            if (h != 0) {
                initBlockHeader(this, h, total, 0, false, true);
                if (_size == 0 && _updateStatistics != 0) {
                    updateUserStatistics(size, chunksize(h), 1);
                }
                result = chunk2mem(h);
                if (isFillMemory()) {
                    memset(result, 0xCD, chunksize(h) - chunkHeaderBytes(h) - guard);
                } else if (isZeroMemory()) {
                    memset(result, 0, chunksize(h) - chunkHeaderBytes(h) - guard);
                }
                if (guard != 0) {
                    ((SentinelHead *)result)->mark = HEAD_SENTINEL;
                    ((SentinelHead *)result)->offset = sizeof(SentinelHead);
                    result += 8;
                    *(unsigned *)((char *)h + chunksize_signed(h) - 4) = TAIL_SENTINEL;
                }
            } else {
                IG_MEMORY_POOL_REPORT_NOTIFICATION(("igArenaMemoryPool[%d](E82) - malloc failed on request of %d bytes\n", _poolIndex, size));
            }
            break;
        }
        if (allocationFailure(size, 1) == 0) {
            if (isAssertOnMaxSizeReached()) {
                IG_MEMORY_POOL_ASSERT_MESSAGE((size + (int)_localNetAllocated) <= _maxSize, ("igArenaMemoryPool(E99): Maximum memory size limit of %d bytes reached.  %d bytes already allocated.", (int)_maxSize, (int)_localNetAllocated));
            } else {
                IG_MEMORY_POOL_REPORT_NOTIFICATION(("igMallocMemoryPool[%d](E83) - refused request of %d bytes\nPool has already allocated %u bytes of maximum %u bytes\n", _poolIndex, size, (int)_localNetAllocated, (int)_maxSize));
            }
            break;
        }
    }
    return unlockAndReturn(result);
}

int igArenaMemoryPool::_instanceCount;

void igArenaMemoryPool::bootstrapInit()
{
    igMemoryPool::bootstrapInit();
    _refAndMemPool._both = 0;
    _refAndMemPool._either._refCount = 1;
    _refAndMemPool._either._memPoolIndex = 0;
    _arenaState = (igArenaState *)igSystemMemoryManager->systemMalloc(sizeof(igArenaState));
    if (_arenaState == 0) {
        IG_REPORT_ALWAYS(ERROR, ("Unable to allocate memory for arena state."));
    }
    memset(_arenaState, 0, sizeof(igArenaState));
    _rawMemory = 0;
    _isAlchemyMemory = false;
    _systemAllocated = 0;
    clearLocalStatistics();
    _maxSize = 0xFFFFFFFFFFFFFFFFULL;
    _size = 0;
    _preSize = 0;
    _alignment = 1;
    _eventTracker = 0;
    _isActive = false;
    _instanceCount++;
    _allocationLock = 0;
    _poolIndex = 0;
    _heapIntegrityCheckLevel = kNoChecking;
    _messageLevel = kErrorMessages;
    _poolOptionFlags = _defaultPoolOptionFlags & ~kAutoLock;
    _poolPreSized = 0;
    _smallestChunkSize = 16;
    if (_arenaState->blocks == 0) {
        _arenaState->blocks = (igArenaChunk **)igSystemMemoryManager->systemCalloc(0x200, 4);
        if (_arenaState->blocks == 0) {
            IG_REPORT_ALWAYS(ERROR, ("Unable to allocate memory for arena state."));
        }
        _arenaState->blockCapacity = 0x200;
        _arenaState->blockCount = 0;
        _arenaState->maxBlockPairs = 0;
        _arenaState->lowestAddress = (char *)-1;
        _arenaState->highestAddress = 0;
    }
}
}
}

unsigned int g_igArenaMemoryPool_shutdownNetAllocated;
unsigned int g_igArenaMemoryPool_shutdownNetAllocatedWithOverhead;

namespace Gap {
namespace Core {

void igArenaMemoryPool::bootstrapReset()
{
    const char *name;
    igArenaState *state;
    igArenaChunk **blocks;

    if (_size == 0) {
        consolidate();
    }
    if ((int)_localNetAllocated != 0) {
        name = igGetMemoryPoolName(this);
        checkHeap();
        IG_MEMORY_POOL_REPORT_NOTIFICATION(("igArenaMemoryPool[%s index %d](E84) being reset with outstanding memory blocks of %d bytes.\n", name ? name : "", _poolIndex, (int)getLocalNetAllocated()));
        displayOutstandingAllocations();
    } else if (_localNetAllocationCount != 0) {
        name = igGetMemoryPoolName(this);
        IG_MEMORY_POOL_REPORT_NOTIFICATION(("igArenaMemoryPool[%s index %d](E85) being reset with %d outstanding allocations.\n", name ? name : "", _poolIndex, (int)getLocalNetAllocationCount()));
        displayOutstandingAllocations();
    }
    int inhibit = (_poolOptionFlags & kInhibitArenaCountMessage) != 0;
    if (!inhibit && getArenaCountHigh() > 1U) {
        name = igGetMemoryPoolName(this);
        IG_MEMORY_POOL_REPORT_NOTIFICATION(("igArenaMemoryPool[%s index %d](E115) used a high of %d arenas.  This might mean system memory is fragmenting.\n", name ? name : "", _poolIndex, getArenaCountHigh()));
    }
    g_igArenaMemoryPool_shutdownNetAllocated += (int)_localNetAllocated;
    g_igArenaMemoryPool_shutdownNetAllocatedWithOverhead += (int)_localNetAllocatedWithOverhead;
    if (_size == 0) {
        trim(false);
    }
    state = _arenaState;
    if (state != 0) {
        blocks = state->blocks;
        if (blocks != 0) {
            igSystemMemoryManager->systemFree(blocks);
            _arenaState->blockCapacity = 0;
            _arenaState->blockCount = 0;
            _arenaState->maxBlockPairs = 0;
        }
        igSystemMemoryManager->systemFree((void *)_arenaState);
        _arenaState = 0;
    }
    _arenaState = 0;
    _instanceCount -= 1;
}

igArenaMemoryPool::igArenaMemoryPool()
{
}

igArenaMemoryPool::igArenaMemoryPool(bool boot) : igMemoryPool(boot)
{
    new (this, 0) igArenaMemoryPool;
}

igArenaMemoryPool::igArenaMemoryPool(const igArenaMemoryPool &other) : igMemoryPool(other)
{
}

void igArenaMemoryPool::__bootstrapDestruct()
{
    bootstrapReset();
    igMemoryPool::__bootstrapDestruct();
}

void igArenaMemoryPool::free(void *mem)
{
    memoryOperation(mem, -1, _alignment);
}

bool igArenaMemoryPool::contains(const void *mem) const
{
    char *block = (char *)mem;
    igArenaChunk *chunk;
    unsigned int offset;
    if (block == 0) {
        return false;
    }
    if (((SentinelHead *)block)[-1].mark == HEAD_SENTINEL) {
        offset = ((SentinelHead *)block)[-1].offset;
        if (offset < 0x100011) {
            block = block - offset;
        } else {
            return false;
        }
    }
    chunk = mem2chunk(block);
    if (chunk == 0) {
        return false;
    }
    return getMemoryPoolByIndex(chunk->getMemoryPoolIndex()) == this;
}

bool igArenaMemoryPool::implementsGetMemorySize() const
{
    return 1;
}

unsigned int igArenaMemoryPool::getMemorySize(const void *mem) const
{
    char *block = (char *)mem;
    unsigned int offset;
    igArenaChunk *chunk;
    if (((SentinelHead *)block)[-1].mark == HEAD_SENTINEL) {
        offset = ((SentinelHead *)block)[-1].offset;
        block = block - offset;
        chunk = mem2chunk(block);
        if (chunk == 0) {
            return 0;
        }
        return chunk->getSize() - (offset + 4);
    }
    chunk = mem2chunk(block);
    if (chunk == 0) {
        return 0;
    }
    return chunk->getSize();
}

void igArenaMemoryPool::setPoolOptionFlags(int flags)
{
    if ((flags & 1) != (_poolOptionFlags & 1)) {
        if (isActive()) {
            IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::setPoolOptionFlags(E111): You are not allowed to change the kSentinels flag on an activated pool."));
            return;
        }
    }
    _poolOptionFlags = flags;
}

igEventTracker *igArenaMemoryPool::getEventTracker()
{
    return _eventTracker;
}

void igArenaMemoryPool::setEventTracker(igEventTracker *eventTracker)
{
    if (eventTracker == 0 || eventTracker->getMemoryPool() != this) {
        _eventTracker = eventTracker;
    }
}

void igArenaMemoryPool::dump(unsigned int bytesPerGrouping, unsigned int groupingsPerLine, unsigned int digitsOfAddr, const char *filename)
{

}

int igArenaMemoryPool::getMemoryPoolIndex()
{
    return _poolIndex;
}

void igArenaMemoryPool::setMemoryPoolIndex(int index)
{
    _poolIndex = index;
    if (_poolIndex >= 0x40) {
        _smallestChunkSize = 0x18;
    } else {
        _smallestChunkSize = 0x10;
    }
}

igResult igArenaMemoryPool::setContainingMemoryPool(const void *mem, igMemoryPool *pool)
{
    int targetIndex = pool->getMemoryPoolIndex();
    igArenaChunk *chunk;
    int poolIndex;
    if (canHoldPoolIndex(targetIndex)) {
        if (((SentinelHead *)mem)[-1].mark == HEAD_SENTINEL) {
            unsigned int offset = ((SentinelHead *)mem)[-1].offset;
            if (offset < 0x100011) {
                mem = (char *)mem - offset;
            } else {
                return g_resultFailure;
            }
        }
        chunk = mem2chunk(mem);
        poolIndex = pool->getMemoryPoolIndex() >> 1;
        chunk->poolLow = poolIndex;
        if (chunk->extended == 1) {
            chunk->poolHigh = poolIndex >> 5;
        }
        return g_resultSuccess;
    }
    return g_resultFailure;
}

bool igArenaMemoryPool::isReassignable(igMemoryPool *pool)
{
    int targetIndex = pool->getMemoryPoolIndex();
    if (canHoldPoolIndex(targetIndex)) {
        return true;
    }
    return false;
}

int igArenaMemoryPool::getMemoryBlockMemoryPoolIndex(const void *mem)
{
    char *block = (char *)mem;
    igArenaChunk *chunk;
    unsigned int offset;
    if (block == 0) {
        return -1;
    }
    if (((SentinelHead *)block)[-1].mark == HEAD_SENTINEL) {
        offset = ((SentinelHead *)block)[-1].offset;
        if (offset < 0x100011) {
            block = block - offset;
        } else {
            return -1;
        }
    }
    chunk = mem2chunk(block);
    if (chunk == 0) {
        return -1;
    }
    return chunk->getMemoryPoolIndex();
}

void igArenaMemoryPool::userAllocateFields(bool allocatePersistentFields)
{
    _arenaState = (igArenaState *)igSystemMemoryManager->systemMalloc(sizeof(igArenaState));
    memset(_arenaState, 0, sizeof(igArenaState));
    if (_arenaState->blocks == 0) {
        _arenaState->blocks = (igArenaChunk **)igSystemMemoryManager->systemCalloc(0x200, 4);
        if (_arenaState->blocks == 0) {
            IG_REPORT_ALWAYS(ERROR, ("Unable to allocate memory for arena state."));
        }
        _arenaState->blockCapacity = 0x200;
        _arenaState->blockCount = 0;
        _arenaState->maxBlockPairs = 0;
        _arenaState->lowestAddress = (char *)-1;
        _arenaState->highestAddress = 0;
    }
    _instanceCount += 1;
    igObject::userAllocateFields(allocatePersistentFields);
}

void igArenaMemoryPool::userDeallocateFields()
{
    bootstrapReset();
    igObject::userDeallocateFields();
}

void igArenaMemoryPool::userResetFields(bool resetPersistent)
{
    igObject::userResetFields(resetPersistent);
    _poolOptionFlags = _defaultPoolOptionFlags;
}

igArenaMemoryPool::igMemoryTriggerCheckCallback igArenaMemoryPool::_triggerCheckCallback = igArenaTriggerCheck;

/* The arena pool's allocate / reallocate / free core: size -1 frees `block`; otherwise the block is
 * (re)allocated from the arena, with the out-of-memory hook given a chance to make room before the
 * maximum size refuses the request. With the sentinel option every block carries a head sentinel
 * after `headBytes` of padding (the padding's size is kept in the word before it) and a tail
 * sentinel in the last word of its chunk. */
void *igArenaMemoryPool::memoryOperation(void *oldMem, int newSize, unsigned short alignment)
{
    int newBytes;
    int total;
    bool moved;
    /* matching construct: the first value is never used; without it the stack slots of three of these change places
     * (initialising all of them here leaves two instructions swapped) */
    int oldHeadBytes = 0;
    int oldSize;
    int oldBytes;
    int sentinelBytes;
    int oldSentinelBytes;
    int headBytes;
    igArenaChunk *h;
    char *result;
    char *fresh;
    igArenaChunk *newHeader;

    oldSize = 0;
    oldBytes = 0;
    oldHeadBytes = 0;
    sentinelBytes = 0;
    oldSentinelBytes = 0;
    headBytes = 0;
    h = 0;
    moved = false;
    _memoryOperationOrdinal++;
    if (isAssertOnMemoryOperation()) {
        IG_MEMORY_POOL_REPORT_WARNING(("igArenaMemoryPool(E110): Assert-on-memory-operation is in effect and %s was requested.", (newSize == -1 && oldMem == 0) ?"a deallocation" :"an allocation"));
        if (allocationFailure(newSize, 4) == 0) {
            return 0;
        }
    }
    lock();
    if (_alignment > alignment) {
        alignment = _alignment;
    }
    if (alignment < 8u) {
        alignment = 8;
    }
    if (isUseSentinels()) {
        headBytes = alignment;
        sentinelBytes = headBytes + 4;
        oldHeadBytes = headBytes;
        oldSentinelBytes = sentinelBytes;
    }
    for (;;) {
        if (newSize == -1) {
            result = 0;
            if (oldMem != 0) {
                if (sentinelBytes != 0) {
                    if (((SentinelHead *)oldMem)[-1].mark == HEAD_SENTINEL) {
                        oldHeadBytes = ((SentinelHead *)oldMem)[-1].offset;
                        oldMem = (char *)oldMem - oldHeadBytes;
                        oldSentinelBytes = oldHeadBytes + 4;
                        h = mem2chunk(oldMem);
                        unsigned *tail = tailSentinel(h);
                        if (*tail != TAIL_SENTINEL) {
                            IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::free(E88): Bad tail sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", (unsigned)oldMem + 8u, TAIL_SENTINEL, *tail));
                        }
                    } else {
                        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::free(E89): Bad head sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", oldMem, HEAD_SENTINEL, ((SentinelHead *)oldMem)[-1].mark));
                    }
                } else if (((SentinelHead *)oldMem)[-1].mark == HEAD_SENTINEL) {
                    oldHeadBytes = ((SentinelHead *)oldMem)[-1].offset;
                    if (oldHeadBytes > 0x100010) {
                        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::free(E107): Bad head sentinel off.  Offset 0x%x.", (unsigned)oldMem + 8u, oldHeadBytes));
                        unlock();
                        return 0;
                    }
                    oldMem = (char *)oldMem - oldHeadBytes;
                    oldSentinelBytes = oldHeadBytes + 4;
                    h = mem2chunk(oldMem);
                    unsigned *tail = tailSentinel(h);
                    if (*tail != TAIL_SENTINEL) {
                        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::free(E108): Bad tail sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", (unsigned)oldMem + 8u, TAIL_SENTINEL, *tail));
                    }
                } else {
                    h = mem2chunk(oldMem);
                }
            } else {
                unlock();
                return 0;
            }
            if (h != 0) {
                oldSize = h->getSize() - oldSentinelBytes;
                oldBytes = chunksize(h);
                IG_MEMORY_TRIGGER_CHECK(this, kDeallocation, oldMem, oldSize);
                if (_poolIndex != h->getMemoryPoolIndex()) {
                    IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::free(E112): Attempt to free user block 0x%08x from pool[%d] with pool[%d].", oldMem, h->getMemoryPoolIndex(), _poolIndex));
                }
                if (isFillMemory()) {
                    memset(oldMem, 0xFD, oldBytes - chunkHeaderBytes(h));
                }
                if (chunkIsExternal(h)) {
                    igSystemMemoryManager->systemFree(h);
                    if (_size == 0) {
                        if (_updateStatistics) {
                            updateUserStatistics(oldSize, oldBytes, 0);
                        }
                    }
                } else if (h->gangMember) {
                    GangRecord *record = gangRecord(mem2chunk(oldMem));
                    GangRecord *first = record;
                    unsigned short offset = record->offset;
                    if (offset) {
                        first = (GangRecord *)((char *)record - offset);
                    }
                    if (first->count == 0) {
                        IG_MEMORY_POOL_REPORT_NOTIFICATION(("free() call on gang alloced memory that was already free (0x%08x)", oldMem));
                    }
                    _localFreeCount++;
                    _localNetAllocationCount--;
                    if (--first->count == 0) {
                        unsigned *gang = (unsigned *)first - 1;
                        if (_updateStatistics) {
                            updateUserStatistics(*gang, *gang + 4, 0);
                        }
                        igArena_free(gang - 1);
                    }
                } else {
                    if (_updateStatistics) {
                        updateUserStatistics(oldSize, oldBytes, 0);
                    }
                    igArena_free(oldMem);
                }
            } else {
                IG_MEMORY_POOL_REPORT_NOTIFICATION(("igArenaMemoryPool::free(E90) - Invalid memory block 0x%x.\n", _poolIndex, oldMem));
            }
            break;
        }
        if ((unsigned int)(newSize + (int)_localNetAllocated) > _maxSize) {
            IG_MEMORY_TRIGGER_CHECK(this, kAllocation, 0, newSize);
            if (allocationFailure(newSize, 1) != 0) {
                continue;
            }
            if (isAssertOnMaxSizeReached()) {
                IG_MEMORY_POOL_ASSERT_MESSAGE((unsigned int)(newSize + (int)_localNetAllocated) <= _maxSize, ("igArenaMemoryPool(E101): Maximum memory size limit of %d bytes reached.  %d bytes already allocated.", (int)_maxSize, (int)_localNetAllocated));
            } else {
                IG_MEMORY_POOL_REPORT_NOTIFICATION(("igArenaMemoryPool::memoryOperation[%d](E91) - Operation refused request of %d bytes\nPool has already allocated %u bytes of maximum %u bytes\n", _poolIndex, newSize, (int)_localNetAllocated, (int)_maxSize));
            }
            result = 0;
            break;
        }
        total = newSize + sentinelBytes;
        if (oldMem != 0) {
            if (sentinelBytes != 0) {
                if (((SentinelHead *)oldMem)[-1].mark == HEAD_SENTINEL) {
                    oldHeadBytes = ((SentinelHead *)oldMem)[-1].offset;
                    oldMem = (char *)oldMem - oldHeadBytes;
                    oldSentinelBytes = oldHeadBytes + 4;
                    h = mem2chunk(oldMem);
                    unsigned *tail = tailSentinel(h);
                    if (*tail != TAIL_SENTINEL) {
                        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::realloc(E92): Bad tail sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", (char *)oldMem + oldHeadBytes, TAIL_SENTINEL, *tail));
                    }
                } else {
                    h = mem2chunk(oldMem);
                    if (getMemoryPoolByIndex(h->getMemoryPoolIndex()) != this) {
                        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::realloc(E109): Invalid memory block header.  Address 0x%x.", oldMem));
                        unlock();
                        return 0;
                    }
                }
            } else {
                h = mem2chunk(oldMem);
            }
            if (_poolIndex != h->getMemoryPoolIndex()) {
                IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::free(E113): Attempt to free user block 0x%08x from pool[%d] with pool[%d].", oldMem, h->getMemoryPoolIndex(), _poolIndex));
            }
            oldSize = h->getSize() - oldSentinelBytes;
            oldBytes = chunksize(h);
            IG_MEMORY_TRIGGER_CHECK(this, kReallocation, oldMem, oldSize);
            if ((alignment <= 8u || oldSize >= newSize) && oldSentinelBytes == sentinelBytes && (unsigned)oldMem % alignment == 0) {
                fresh = (char *)igArena_realloc(oldMem, total);
            } else {
                fresh = (char *)igArena_memalign(alignment, total);
                moved = true;
            }
            IG_MEMORY_TRIGGER_CHECK(this, kReallocation, fresh, newSize);
        } else if (alignment > 8u) {
            IG_MEMORY_TRIGGER_CHECK(this, kAllocation, 0, newSize);
            fresh = (char *)igArena_memalign(alignment, total);
            IG_MEMORY_TRIGGER_CHECK(this, kAllocation, fresh, newSize);
        } else {
            IG_MEMORY_TRIGGER_CHECK(this, kAllocation, 0, newSize);
            fresh = (char *)igArena_malloc(total);
            IG_MEMORY_TRIGGER_CHECK(this, kAllocation, fresh, newSize);
        }
        if (fresh != 0) {
            newHeader = mem2chunk(fresh);
            newBytes = chunksize(newHeader);
            IG_MEMORY_POOL_ASSERT_MESSAGE(total == newHeader->getSize(), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E65) Software error - unexpected block size.", newHeader));
            if (oldMem != 0) {
                if (moved) {
                    memcpy(fresh + headBytes, (char *)oldMem + oldHeadBytes, oldSize > newSize ? newSize : oldSize);
                    if (isFillMemory()) {
                        memset(oldMem, 0xFD, oldBytes - chunkHeaderBytes(h));
                    }
                    if (chunkIsExternal(h)) {
                        if (_size == 0 && _updateStatistics) {
                            updateUserStatistics(oldSize, oldBytes, 0);
                        }
                        igSystemMemoryManager->systemFree(h);
                    } else {
                        if (_updateStatistics) {
                            updateUserStatistics(oldSize, oldBytes, 0);
                        }
                        igArena_free(oldMem);
                    }
                } else if (_updateStatistics) {
                    updateUserStatistics(oldSize, oldBytes, 0);
                }
            }
            if (sentinelBytes != 0) {
                *(unsigned int *)(fresh + (headBytes - 4)) = HEAD_SENTINEL;
                *(int *)(fresh + (headBytes - 8)) = headBytes;
                fresh += headBytes;
                *(unsigned *)((char *)newHeader + newBytes - 4) = TAIL_SENTINEL;
            }
            if (_updateStatistics) {
                updateUserStatistics(newSize, newBytes, 1);
            }
            result = fresh;
        } else {
            IG_MEMORY_POOL_REPORT_NOTIFICATION(("igArenaMemoryPool::memoryOperation[%d](E94) - Operation failed on request of %d bytes\n", _poolIndex, newSize));
            result = 0;
        }
        if (result != 0 && oldMem == 0) {
            if (isFillMemory()) {
                memset(result, 0xCD, newSize);
            } else if (isZeroMemory()) {
                memset(result, 0, newSize);
            }
        }
        break;
    }
    return unlockAndReturn(result);
}

void *igArenaMemoryPool::arenaAllocate(void *addressHint, int size)
{
    char *blockEnd;
    char *block;

    if (_size != 0) {
        return (void *)-1U;
    }
    block = (char *)igSystemMemoryManager->systemAllocate(addressHint, size);
    if (block != (char *)-1) {
        _systemAllocated = _systemAllocated + size;
        if (block < _arenaState->lowestAddress) {
            _arenaState->lowestAddress = block;
        }
        blockEnd = block + size;
        if (_arenaState->highestAddress < blockEnd) {
            _arenaState->highestAddress = blockEnd;
        }
    }
    return block;
}

igResult igArenaMemoryPool::arenaDeallocate(void *address, int size)
{
    if (_size != 0) {
        return g_resultFailure;
    }
    long long released = (long long)size;
    if ((unsigned long long)released < _systemAllocated) {
        _systemAllocated = _systemAllocated - released;
    } else {
        _systemAllocated = 0;
    }
    return igSystemMemoryManager->systemDeallocate(address, size);
}

void *igArenaMemoryPool::arenaTop()
{
    return igSystemMemoryManager->getSystemTop();
}

void igArenaMemoryPool::setPrivateArenaState()
{

}

const void *igArenaMemoryPool::getLowestAddress() const
{
    if (_rawMemory != 0) {
        return _rawMemory;
    }
    return _arenaState->lowestAddress;
}

const void *igArenaMemoryPool::getHighestAddress() const
{
    if (_rawMemory != 0) {
        return (char *)_rawMemory + (int)_size;
    }
    return _arenaState->highestAddress;
}
}
}
