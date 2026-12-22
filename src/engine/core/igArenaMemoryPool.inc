#include "src/engine/core/igArenaChunk.h"

/* igArenaMemoryPool::_poolPreSized: whether the system memory of the pool's pre-size is still to be taken, was taken with
 * the last request, or is used up. */
enum { PRESIZE_PENDING, PRESIZE_TAKEN, PRESIZE_EXCEEDED };

/* The list of the stretches of system memory is made with room for this many, a start or an end each. */
#define FIRST_BLOCK_CAPACITY 512

/* By EAllocationTypeFlag. */
static const char *allocationTypeNames[8] = { "None", "Alloc", "Free", "", "Realloc", "", "", "" };

namespace Gap {
namespace Core {
int igArenaMemoryPool::_checkAllocationType = kAllocationTypeAny;
int igArenaMemoryPool::_checkPoolIndex = -1;
void *igArenaMemoryPool::_checkAddress = (void *)-1;
int igArenaMemoryPool::_checkSize = -1;
int igArenaMemoryPool::_checkOrdinal = -1;
int igArenaMemoryPool::_checkEventTrackerOrdinal = -1;
int igArenaMemoryPool::_memoryOperationOrdinal;
int igArenaMemoryPool::_checkTriggerFlags;
igArenaMemoryPool::igMemoryTriggerHandlerCallback igArenaMemoryPool::_triggerHandlerCallback;
int igArenaMemoryPool::_defaultHeapIntegrityCheckLevel;

/* The default trigger check: a memory event of a type that is looked for, for which every condition that is set in
 * _checkTriggerFlags holds, goes to the handler, or is reported when there is none. */
void igArenaTriggerCheck(igArenaMemoryPool *pool, int allocationFlags, void *address, int size)
{
    if (igArenaMemoryPool::_checkTriggerFlags == 0) {
        return;
    }
    int triggerFlags = 0; /* the conditions that hold */
    int eventTrackerOrdinal = -1;
    if ((igArenaMemoryPool::_checkAllocationType & allocationFlags) != 0) {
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
            if (igArenaMemoryPool::_defaultMessageLevel <= igArenaMemoryPool::kNotifications) { /* every level there is */
                IG_REPORT_ALWAYS(NOTICE, ("Arena trigger event(%s) address(0x%08x) size(0x%x) ord(%d) evt(%d) flags(0x%x).",
                                          allocationTypeNames[allocationFlags], address, size, igArenaMemoryPool::_memoryOperationOrdinal, eventTrackerOrdinal, triggerFlags));
            }
        }
    }
}

/* dlmalloc's malloc_init_state: empties the bins, sets the tuning defaults and, when the pool was
 * given raw memory, makes all of it the top chunk. That starts 4 bytes after a multiple of 8, so that the
 * memory behind a header of one word lies on one. */
void igArenaMemoryPool::igArenaInitState()
{
    igArenaState *state = _arenaState;
    unsigned long long size = _size;
    Gap::Core::igSystemMemoryStartup();
    for (int i = 1; i < NBINS; i++) {
        igArenaChunk *bin = bin_at(state, i);
        chunkLinks(bin)->fd = bin;
        chunkLinks(bin)->bk = bin;
    }
    state->top_pad = DEFAULT_TOP_PAD;
    state->n_mmaps_max = DEFAULT_MMAP_MAX;
    state->mmap_threshold = DEFAULT_MMAP_THRESHOLD;
    state->trim_threshold = DEFAULT_TRIM_THRESHOLD;
    set_contiguous(state);
    set_max_fast(state, DEFAULT_MXFAST);
    if (size != 0) {
        char *base = (char *)getRawMemoryForPool();
        IG_MEMORY_POOL_ASSERT_MESSAGE(base != 0, ("igArenaMemoryPool(E1): Raw memory size set, but no memory"));
        if (((unsigned int)base & MALLOC_ALIGN_MASK) != SHORT_HEADER_BYTES) {
            char *unaligned = base;
            base = (char *)((((unsigned int)base + MALLOC_ALIGN_MASK) & ~MALLOC_ALIGN_MASK) + SHORT_HEADER_BYTES);
            size -= base - unaligned;
        }
        IG_MEMORY_POOL_ASSERT_MESSAGE(size > _smallestChunkSize, ("igArenaMemoryPool(E2): Raw memory pool size too small.  Must be bigger than %d bytes.", _smallestChunkSize));
        state->top = (igArenaChunk *)base;
        set_head(this, state->top, (unsigned int)-1, (int)size, 0);
        state->top->prevInUse = 1;
    } else {
        state->top = initial_top(state);
    }
    state->pagesize = igSystemMemoryManager->getPageSize();
}

void igArenaMemoryPool::igArenaDoCheckChunk(igArenaChunk *p)
{
    igArenaState *state = _arenaState;
    unsigned int total = chunksize(p);
    char *high = (char *)getHighestAddress();
    char *low = (char *)getLowestAddress();
    if (chunk_is_mmapped(p) == 0) {
        if (p != state->top) {
            if (contiguous(state)) {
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
 * neighbours are in use and its list links point back at it.
 * What is smaller than any chunk can only be a fencepost, a header alone. */
void igArenaMemoryPool::igArenaDoCheckFreeChunk(igArenaChunk *p)
{
    igArenaState *state;
    state = _arenaState;
    unsigned int total = chunksize(p);
    igArenaChunk *next = chunk_at_offset(p, total);
    igArenaDoCheckChunk(p);
    unsigned int size = p->size;
    int extended = p->extended;
    if (testHeapIntegrityCheckLevel(kLightChecking) && testMessageLevel(kErrorMessages)) {
        /* The chunk's end as chunksize finds it: the memory rounded up to a word, and the words of the header. */
        if (extended == 1) {
            size += p->sizeHigh << SHORT_SIZE_BITS;
        }
        size = (size + 3) & ~3;
        if (chunk_at_offset(p, size + (p->words + 1) * 4)->prevInUse) {
            IG_MEMORY_POOL_REPORT_ERROR(IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E11) This block should be marked as free but it's not.", p));
        }
    }
    IG_MEMORY_POOL_ASSERT_MESSAGE(chunk_is_mmapped(p) == 0, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E12) Corrupted header", p));
    if (total >= MINSIZE) {
        IG_MEMORY_POOL_ASSERT_MESSAGE((total & MALLOC_ALIGN_MASK) == 0, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E13) Chunk size not aligned", p, total));
        IG_MEMORY_POOL_ASSERT_MESSAGE(((int)chunkLinks(p) & MALLOC_ALIGN_MASK) == 0, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E14) Misaligned, possibly corrupted header.", p));
        IG_MEMORY_POOL_ASSERT_MESSAGE(total == prev_size(next), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E15) Footer size doesn't match, possible corruption", p, total));
        IG_MEMORY_POOL_ASSERT_MESSAGE(p->prevInUse, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E16) Block may be corrupted - not consolidated.", p));
        IG_MEMORY_POOL_ASSERT_MESSAGE(!(next != state->top && !inuse(next)), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E17) Subsequent block may be corrupted - not consolidated.", p));
        IG_MEMORY_POOL_ASSERT_MESSAGE(!(chunkLinks(p)->fd == 0 || chunkLinks(chunkLinks(p)->fd)->bk != p), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E18) Corrupted free list forward link.", p));
        IG_MEMORY_POOL_ASSERT_MESSAGE(!(chunkLinks(p)->bk == 0 || chunkLinks(chunkLinks(p)->bk)->fd != p), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E19) Corrupted free list back link.", p));
    } else {
        IG_MEMORY_POOL_ASSERT_MESSAGE(total == SHORT_HEADER_BYTES, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E20) Invalid marker size, possible corruption", p, total));
    }
}

/* dlmalloc's do_check_inuse_chunk. Each failed check prints the pool statistics and reports a notice; answering
 * the notice with 2 silences that check for the rest of the run. */
void igArenaMemoryPool::igArenaDoCheckInUseChunk(igArenaChunk *p)
{
    igArenaState *state = _arenaState;
    igArenaDoCheckChunk(p);
    if (chunk_is_mmapped(p) != 0) {
        return;
    }
    IG_MEMORY_POOL_ASSERT_MESSAGE(inuse(p), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E21) This block should be marked as in use but it's not.", p));
    igArenaChunk *next = chunk_at_offset(p, chunksize(p));
    if (!p->prevInUse) {
        igArenaChunk *prev = (igArenaChunk *)((char *)p - ((int *)p)[-1]);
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

/* dlmalloc's do_check_remalloced_chunk: that a chunk just handed out lies in the arena, is aligned, and is neither smaller
 * than the request nor larger by a chunk that could have been split off. The names are dlmalloc's: `p` is the chunk and
 * `s` the bytes it was taken for, its header included. */
void igArenaMemoryPool::igArenaDoCheckRemallocedChunk(igArenaChunk *p, unsigned int s)
{
    igArenaState *state = _arenaState;
    unsigned int total = chunksize(p);
    char *high = (char *)getHighestAddress();
    char *low = (char *)getLowestAddress();
    if (chunk_is_mmapped(p) == 0) {
        if (p != state->top) {
            if (contiguous(state)) {
                IG_MEMORY_POOL_ASSERT_MESSAGE((char *)p >= low, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E25) Below used address range", p, low));
                IG_MEMORY_POOL_ASSERT_MESSAGE(high >= (char *)p + total, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E26) Above used address range", p, high));
            }
        } else {
            IG_MEMORY_POOL_ASSERT_MESSAGE(total >= MINSIZE, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E27) Block size less than", p, MINSIZE));
            IG_MEMORY_POOL_ASSERT_MESSAGE(p->prevInUse, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E28) Corrupted header", p));
        }
    } else {
        /* A chunk that the system mapped on its own is always an error here: the arena makes none.
         * matching construct: the cast keeps the second test of `extended` in the code. */
        IG_MEMORY_POOL_ASSERT_MESSAGE(chunk_is_mmapped((igArenaChunk *)p) == 0, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E32) Corrupted header", p));
    }
    IG_MEMORY_POOL_ASSERT_MESSAGE(total >= MINSIZE, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E33) Block size too small - possible corruption", p, total));
    IG_MEMORY_POOL_ASSERT_MESSAGE(!((int)(chunk2mem(p)) & MALLOC_ALIGN_MASK), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E34) Block not aligned properly", p));
    IG_MEMORY_POOL_ASSERT_MESSAGE((int)(total - s) >= 0, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E35) Block size bad - possible corruption", p, total));
    IG_MEMORY_POOL_ASSERT_MESSAGE((int)(total - (s + MINSIZE)) < 0, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE_ADDRESS("(E36) Block size bad - possible corruption", p, total));
}

/* dlmalloc's do_check_malloced_chunk: checks a chunk `p` that is about to be handed out for a request of `s` bytes. The chunk
 * before it must be in use, since free neighbours are joined. */
void igArenaMemoryPool::igArenaDoCheckMallocedChunk(igArenaChunk *p, unsigned int s)
{
    igArenaDoCheckRemallocedChunk(p, s);
    IG_MEMORY_POOL_ASSERT_MESSAGE(p->prevInUse, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E37) Corrupted header", p));
}

/* dlmalloc's do_check_malloc_state: walks every fast bin and every bin, checking each chunk, that
 * it sits in the right bin, and that the bin map and the fast-chunk flag agree with what is there.
 * The names are dlmalloc's: `b` is a bin, `p` a chunk in it, `q` the chunks that lie behind `p` in memory. */
void igArenaMemoryPool::igArenaDoCheckMallocState()
{
    unsigned int i;
    igArenaChunk *p;
    igArenaChunk *q;
    igArenaChunk *b;
    unsigned int size;
    igArenaState *state = _arenaState;
    int empty;
    unsigned int total = 0;
    /* dlmalloc's two compile-time asserts, on the size type and on the alignment being a power of
     * two: neither can fail, but the integrity level they test is still read here. */
    IG_MEMORY_POOL_ASSERT(sizeof(unsigned int) <= sizeof(char *));
    IG_MEMORY_POOL_ASSERT((8 & (8 - 1)) == 0);
    if (state->top == 0 || state->top == initial_top(state)) {
        return;
    }
    IG_MEMORY_POOL_ASSERT_MESSAGE((state->pagesize & (state->pagesize - 1)) == 0, IG_MEMORY_POOL_ERROR_MESSAGE("(E38) Corrupted control structure - page size bad."));
    IG_MEMORY_POOL_ASSERT_MESSAGE(get_max_fast(state) <= request2size(MAX_FAST_SIZE), IG_MEMORY_POOL_ERROR_MESSAGE("(E39) Corrupted control structure - bad _maxFastBinSize."));
    unsigned int maxFastBin = fastbin_index(state->max_fast);
    for (i = 0; i < NFASTBINS; ++i) {
        p = state->fastbins[i];
        if (i > maxFastBin) {
            IG_MEMORY_POOL_ASSERT_MESSAGE(p == 0, IG_MEMORY_POOL_ERROR_MESSAGE("(E40) Corrupted control structure - all bins past _maxFastBinSize are not empty."));
        }
        if (p != 0) {
            IG_MEMORY_POOL_ASSERT_QUICK_BLOCK_CHECK(p, "igArenaDoCheckMallocState(E95)");
        }
        while (p != 0) {
            igArenaDoCheckInUseChunk(p);
            total += chunksize(p);
            IG_MEMORY_POOL_ASSERT_MESSAGE(fastbin_index(chunksize(p)) == i, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E41) Corrupted control structure - chunk doesn't belong in this bin.", p));
            igArenaChunk *next = chunkLinks(p)->fd;
            if (next != 0) {
                IG_MEMORY_POOL_ASSERT_MESSAGE(IG_MEMORY_POOL_QUICK_BLOCK_CHECK(next), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E96) Corrupted free block link in block.", p));
            }
            p = next;
        }
    }
    if (total != 0) {
        IG_MEMORY_POOL_ASSERT_MESSAGE(have_fastchunks(state), IG_MEMORY_POOL_ERROR_MESSAGE("(E42) Corrupted control structure - expected some fast chunks."));
    } else if (!have_fastchunks(state)) {
        IG_MEMORY_POOL_ASSERT_MESSAGE(total == 0, IG_MEMORY_POOL_ERROR_MESSAGE("(E43) Corrupted control structure - not expecting any fast chunks."));
    }
    for (i = 1; i < NBINS; ++i) {
        b = bin_at(state, i);
        if (i >= 2) {
            unsigned int binbit = get_binmap(state, i);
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
                unsigned int idx = bin_index(size);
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

/* Keeps the list of the stretches of system memory, start and end of each, after the system gave (`size` above 0) or got
 * back (below 0) memory at `address`. New memory is added to the last stretch when it follows it, and starts a stretch of
 * its own when it does not. Memory given back lies at a stretch's end, which moves down to `address`; a stretch with
 * nothing left leaves the list. */
void igArenaMemoryPool::arenaBlockManagement(void *address, int size)
{
    igArenaState *state;
    int i;
    void *top;
    bool found = false;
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
            }
            if (size < 0 && start == top) {
                int count = state->blockCount;
                int next = i + 2;
                if (next < count) {
                    memcpy(block, &state->blocks[next], (count - next) * sizeof(igArenaChunk *));
                }
                state->blockCount -= 2;
            } else if (size < 0 || block[1] < top) {
                *end = (igArenaChunk *)top;
            }
            found = true;
            if (_heapIntegrityCheckLevel < kModerateChecking) {
                break;
            }
        }
        /* New memory can follow the last stretch only. */
        if (size > 0) {
            break;
        }
    }
    if (!found && size >= 0) {
        int capacity = state->blockCapacity;
        if (state->blockCount >= capacity) {
            void *blocks;
            int newCapacity = capacity + 2;
            if (newCapacity == 0) {
                newCapacity = FIRST_BLOCK_CAPACITY;
            }
            blocks = igSystemMemoryManager->systemRealloc(state->blocks, newCapacity * sizeof(igArenaChunk *));
            if (blocks != 0) {
                state->blocks = (igArenaChunk **)blocks;
                state->blockCapacity = newCapacity;
            } else {
                IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool(E68): Unable to allocate new block list."));
                return;
            }
        }
        state->blocks[state->blockCount] = (igArenaChunk *)address;
        state->blocks[state->blockCount + 1] = chunk_at_offset(address, size);
        state->blockCount += 2;
        int pairs = state->blockCount / 2;
        if (state->maxBlockPairs < pairs) {
            state->maxBlockPairs = pairs;
        }
    }
}

void igArenaMemoryPool::displayOutstandingAllocations()
{
    igArenaState *state = _arenaState;
    if (state->blockCount == 0 || state->blocks == 0 || state->blockCapacity == 0) {
        return;
    }
    if (state->blockCount < 0 || state->blockCapacity < 0 || state->blockCount > state->blockCapacity) {
        return;
    }
    for (int i = 0; i < state->blockCount; i += 2) {
        igArenaChunk **block = &state->blocks[i];
        displayOutstandingAllocationsBlock(i, block[0], block[1]);
    }
    IG_PRINTF(("\n"));
}

/* What displayOutstandingAllocationsBlock, checkArenaBlock and trimArenaBlock have in common: they walk the chunks of one
 * stretch of system memory from `start` to `end`. The last chunk or two may be the fenceposts that close a stretch off,
 * which are smaller than any chunk; they end the walk well (`ok`). Any other size that leads out of the stretch, or back,
 * is a corrupted header (`bad`). A bug of the original in all three: the "corrupted" message is not given the address it
 * prints. */
/* Walks the chunks of system block `index` from `start` to `end` and prints each chunk still in use
 * (its successor's previous-in-use bit is set); a bad block bound or chunk size stops the walk with a
 * message. */
void igArenaMemoryPool::displayOutstandingAllocationsBlock(int index, igArenaChunk *start, igArenaChunk *end)
{
    igArenaChunk *hi = (igArenaChunk *)getHighestAddress();
    igArenaChunk *lo = (igArenaChunk *)getLowestAddress();
    igArenaChunk *next;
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
        unsigned int bytes = start->size;
        int extended = start->extended;
        if (extended == 1) {
            bytes += start->sizeHigh << SHORT_SIZE_BITS;
        }
        bytes = (bytes + 3) & ~3;
        size = bytes + (start->words + 1) * 4;
        int min = _smallestChunkSize;
        next = chunk_at_offset(start, size);
        if (size < min) {
            if ((char *)end - (char *)start <= min) {
                ok = true;
                break;
            }
            if (next->getSize() < min) {
                if ((char *)end - (char *)next <= min * 2) {
                    ok = true;
                    break;
                }
            }
            goto bad;
        }
        if (next > end || next < start) {
            goto bad;
        }
        if (next != end && next->prevInUse) {
            char *allocation = (char *)start + (extended == 0 ? SHORT_HEADER_BYTES : LONG_HEADER_BYTES);
            IG_PRINTF(("    Outstanding allocation at 0x%08x size %d\n", allocation, extended == 0 ? start->size : start->size + (start->sizeHigh << SHORT_SIZE_BITS), bytes));
        }
        start = next;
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
    int i;
    int written = 0;
    int count = metaEnum->getEnumCount();
    *buffer = 0;
    i = 0;
    int room = size - 1;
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
    buffer[size - 1] = 0;
    return buffer;
}

namespace Gap {
namespace Core {
void igArenaMemoryPool::displayPoolStatistics(const char *label)
{
    char flagsText[256];
    char heapCheckText[64];
    char messageLevelText[64];
    igMemoryPool::displayPoolStatistics((char *)label);
    int named = ArkCore->getMetaEnums() != 0;
    char *messageLevel = named ? igMetaEnum_GetValueName(messageLevelText, 64, _messageLevel, getMessageLevelMetaEnum()) : (char *)"";
    char *heapCheck = named ? igMetaEnum_GetValueName(heapCheckText, 64, _heapIntegrityCheckLevel, getHeapIntegrityCheckLevelMetaEnum()) : (char *)"";
    char *flags = named ? igMetaEnum_GetNamesByMask(flagsText, 256, _poolOptionFlags, getArenaMemoryPoolFlagsMetaEnum()) : (char *)"";
    IG_PRINTF(("    Pre size:                             %d\n    Raw size:                             %d\n    Raw address:                          0x%08x\n    Lowest address:                       0x%08x\n    Highest address:                      0x%08x\n    Arena count:                          %d\n    Arena count high:                     %d\n    Pool index:                           %d\n    Pool flags:                           %s\n    Check level:                          %s\n    Message Level:                        %s\n", getPreSize(), (int)getPoolSize(), getRawMemoryForPool(), getLowestAddress(), getHighestAddress(),
                 getArenaCount(), getArenaCountHigh(), getMemoryPoolIndex(), flags, heapCheck, messageLevel));
}

/* Add one memory-dump region per arena block (blocks holds start/end pairs), sorted into `memoryMap`. */
void igArenaMemoryPool::loadPoolMemoryMap(igPointerList *memoryMap)
{
    char annotation[140];
    igArenaState *arena = _arenaState;

    if (isActive()) {
        int i = 0;
        if (arena->blockCount) {
            while (i < arena->blockCount) {
                const char *poolName = igGetMemoryPoolName(this);
                sprintf(annotation, "Pool %d of %d tot 0x%06x", i / 2 + 1, arena->blockCount / 2, (int)getPoolSize());
                igMemoryMapItem *created = new igMemoryMapItem;
                igMemoryMapItem *entry = created;
                created->_start = (int)arena->blocks[i];
                igArenaChunk **block = i + arena->blocks;
                entry->_size = (char *)block[1] - (char *)block[0];
                entry->setAnnotation(annotation);
                entry->setPoolName(poolName);
                memoryMap->sortedAdd(entry, igMemoryMapItemCompareFunction);
                i += 2;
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
    igResult result = checkArena();
    igArenaDoCheckMallocState();
    return result;
}

igResult igArenaMemoryPool::checkArena()
{
    igArenaState *arena = _arenaState;
    igResult result;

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
    for (int i = 0; i < arena->blockCount; i += 2) {
        igArenaChunk **block = &arena->blocks[i];
        if (checkArenaBlock(i, block[0], block[1]) == g_resultFailure) {
            result = g_resultFailure;
            break;
        }
    }
    return result;
}

/* Whether the chunks of system block `index` lead from `start` to its end without a corrupted header. */
igResult igArenaMemoryPool::checkArenaBlock(int index, igArenaChunk *start, igArenaChunk *end)
{
    igArenaChunk *hi = (igArenaChunk *)getHighestAddress();
    igArenaChunk *lo = (igArenaChunk *)getLowestAddress();
    igArenaChunk *next;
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
        next = chunk_at_offset(start, size);
        if (size < min) {
            if ((char *)end - (char *)start <= min) {
                ok = true;
                break;
            }
            if (next->getSize() < min) {
                if ((char *)end - (char *)next <= min * 2) {
                    ok = true;
                    break;
                }
            }
            goto bad;
        }
        if (next > end || next < start) {
            goto bad;
        }
        start = next;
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
 * has nothing, the pool is asked to give memory back and the request is retried.
 * `nb` is the chunk's bytes with its header and `brk` where the system's memory begins, both dlmalloc's names; `rb` is
 * the bytes of the request itself. */
void *igArenaMemoryPool::igArenaSystemMalloc(unsigned int nb, unsigned int rb)
{
    igArenaState *state = _arenaState;
    unsigned int pageMask = state->pagesize - 1;
    int tries = 0;
    if (_poolPreSized == PRESIZE_TAKEN && hasPoolOption(_poolOptionFlags, kAssertOnPreSizeReached)) {
        int size;
        IG_MEMORY_POOL_ASSERT_MESSAGE(_poolPreSized == PRESIZE_TAKEN, ("igArenaMemoryPool(E102): Pre size value of %d bytes reached.  %d bytes already allocated.", _preSize, (unsigned int)_localNetAllocated));
        _poolPreSized = PRESIZE_EXCEEDED;
    }
    for (;;) {
        igArenaChunk *oldTop = state->top;
        unsigned int oldSize = chunksize(oldTop);
        if (oldTop == initial_top(state)) {
            oldSize = 0;
        } else {
            IG_MEMORY_POOL_ASSERT_QUICK_BLOCK_CHECK(oldTop, "igArenaSystemMalloc (E66)");
        }
        /* First way: the top grows. */
        char *oldEnd = (char *)oldTop + oldSize;
        char *newEnd = (char *)(((unsigned int)oldTop + nb + MINSIZE + pageMask) & ~pageMask);
        char *newTop = (char *)oldTop + nb;
        int size = newEnd - oldEnd;
        unsigned int preSize = _preSize;
        unsigned int room;
        /* A pool that has not reached its pre-size yet asks for all that is missing of it. */
        if (preSize != 0) {
            if (size + _systemAllocated < preSize) {
                room = preSize - (int)_localNetAllocatedWithOverhead;
                size = (room + pageMask) & ~pageMask;
                _poolPreSized = PRESIZE_TAKEN;
                newEnd = oldEnd + size;
            } else {
                if (_poolPreSized == PRESIZE_PENDING && hasPoolOption(_poolOptionFlags, kAssertOnPreSizeReached)) {
                    IG_MEMORY_POOL_ASSERT_MESSAGE(_poolPreSized == PRESIZE_TAKEN, ("igArenaMemoryPool(E105): Pre size value of %d bytes reached.  %d bytes already allocated.", _preSize, (unsigned int)_localNetAllocated));
                }
                _poolPreSized = PRESIZE_EXCEEDED;
            }
        }
        unsigned int brk = (unsigned int)arenaAllocate(oldEnd, size);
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
        /* Second way: a stretch of its own, wherever the system has one. */
        size = (nb + MINSIZE + 4 + pageMask) & ~pageMask;
        preSize = _preSize;
        if (preSize != 0) {
            if (size + _systemAllocated < preSize) {
                room = preSize - (int)_localNetAllocatedWithOverhead;
                size = (room + pageMask) & ~pageMask;
                _poolPreSized = PRESIZE_TAKEN;
            } else {
                if (_poolPreSized == PRESIZE_PENDING && hasPoolOption(_poolOptionFlags, kAssertOnPreSizeReached)) {
                    IG_MEMORY_POOL_ASSERT_MESSAGE(_poolPreSized == PRESIZE_TAKEN, ("igArenaMemoryPool(E106): Pre size value of %d bytes reached.  %d bytes already allocated.", _preSize, (unsigned int)_localNetAllocated));
                }
                _poolPreSized = PRESIZE_EXCEEDED;
            }
        }
        brk = (unsigned int)arenaAllocate(0, size);
        if (brk != (unsigned int)-1) {
            newEnd = (char *)brk + size;
            /* The chunk starts 4 bytes after a multiple of 8, so that the memory after a one-word header is on one. */
            igArenaChunk *p = (igArenaChunk *)brk;
            if ((brk & MALLOC_ALIGN_MASK) != SHORT_HEADER_BYTES) {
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
            /* The old top's last 8 bytes become two fenceposts, headers of a word each that count as in use, and what is
             * left of it is freed, without trimming it at once. One too small for that is all fenceposts. */
            if ((oldSize & MALLOC_ALIGN_MASK) != 0) {
                oldSize &= ~MALLOC_ALIGN_MASK;
            }
            if (oldSize >= MINSIZE + 8) {
                unsigned int shortened = oldSize - 8;
                set_head_size(oldTop, shortened);
                set_fencepost(chunk_at_offset(oldTop, oldSize - 8));
                chunk_at_offset(oldTop, oldSize - 8)->prevInUse = 1;
                set_fencepost(chunk_at_offset(oldTop, oldSize - 4));
                chunk_at_offset(oldTop, oldSize - 4)->prevInUse = 1;
                unsigned int trimThreshold = state->trim_threshold;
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
        /* The system has nothing: the other pools give back what they can, then the hook is asked. */
        if (tries < 2) {
            tries++;
            if (trimAll(false)) {
                continue;
            }
            if (trimAll(true)) {
                continue;
            }
        }
        if (allocationFailure(rb, kAllocationFailureSystemMemoryExhausted) != 0) {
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
    unsigned int pageSize = state->pagesize;
    if (state->top != initial_top(state) && _size == 0) {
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
            _poolPreSized = PRESIZE_PENDING;
        }
        if (extra > 0) {
            char *released = (char *)state->top + topSize - extra;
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
    igArenaState *state;
    int i;
    state = _arenaState;
    bool trimmed = false;
    consolidate();
    if (_size != 0) {
        return false;
    }
    count = state->blockCount;
    if (count < 0 || (cap = state->blockCapacity) < 0 || count > cap) {
        IG_MEMORY_POOL_REPORT_NOTIFICATION(("igArenaMemoryPool::trim(E76): Arena block list data corrupted."));
        return false;
    }
    for (i = state->blockCount - 2; i >= 0; i -= 2) {
        if (trimArenaBlock(i, state->blocks[i], state->blocks[i + 1]) == g_resultSuccess) {
            if (i < state->blockCount - 2) {
                memcpy(state->blocks + i, state->blocks + (i + 2), (state->blockCount - (i + 2)) * sizeof(igArenaChunk *));
            }
            trimmed = true;
            state->blocks[state->blockCount - 1] = 0;
            state->blocks[state->blockCount - 2] = 0;
            state->blockCount -= 2;
        }
    }
    igArenaSystemTrim(state->top_pad, evenPresized);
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
    igArenaChunk *next;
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
        next = chunk_at_offset(walk, size);
        if (walk == top) {
            walk = next;
            break;
        }
        int min = _smallestChunkSize;
        if (size < min) {
            if ((char *)end - (char *)walk <= min) {
                ok = true;
                break;
            }
            if (next->getSize() < min) {
                if ((char *)end - (char *)next <= min * 2) {
                    ok = true;
                    break;
                }
            }
            goto bad;
        }
        if (next->prevInUse) {
            inUse++;
        }
        if (next > end || next < walk) {
            goto bad;
        }
        walk = next;
        count++;
    }
    if (walk != end && !ok) {
bad:
        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::trimArenaBlock(E81): The block at 0x%x at block index %d chunk index %d has an invalid chunk size 0x%x.  Arena start is 0x%x, end is 0x%x", walk, index, count, size, start, end));
        return g_resultFailure;
    }
    if (inUse == 0) {
        trimFreeBlockRange(start, end);
reset:
        if (top >= start && top < end) {
            _arenaState->top = initial_top(_arenaState);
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
    igArenaChunk *chunk;
    for (i = 1; i < NBINS; i++, bin = next_bin(bin)) {
        chunk = chunkLinks(bin)->bk;
        while (chunk != bin) {
            if (chunk >= start && chunk < end) {
                igArenaChunk *previous = chunkLinks(chunk)->fd;
                chunk = chunkLinks(chunk)->bk;
                chunkLinks(previous)->bk = chunk;
                chunkLinks(chunk)->fd = previous;
            } else {
                chunk = chunkLinks(chunk)->bk;
            }
        }
    }
    chunk = state->last_remainder;
    if (chunk != 0 && chunk >= start && chunk < end) {
        state->last_remainder = 0;
    }
    return g_resultSuccess;
}

/* dlmalloc's mALLOc: a fast bin or small bin of the exact size, then the unsorted list (binning what
 * does not fit), the request's large bin, the next non-empty bin by the bin map, and last the top
 * chunk. A pool with the top-only option goes straight to the top. When the top is too small, a pool
 * on raw memory, or one not pre-sized, consolidates the fast bins and tries once more before the
 * system is asked.
 * The names are dlmalloc's, some of which retail's messages show: `nb` is the chunk's bytes for the request with
 * its header, `victim` the chunk looked at, `bck` and `fwd` the ones before and after a place in a bin's list. */
void *igArenaMemoryPool::igArena_malloc(unsigned int bytes)
{
    igArenaChunk *victim;
    unsigned int size;
    int victimIndex;
    igArenaChunk *remainder;
    unsigned int remainderSize;
    if (testHeapIntegrityCheckLevel(kHeavyChecking)) {
        igArenaCheckMallocState check(this);
    }
    igArenaState *state = _arenaState;
    int attempt = 1;
    unsigned int nb = 0;
    if (REQUEST_OUT_OF_RANGE(bytes)) {
        if (allocationFailure(bytes, kAllocationFailureMaxSizeExceeded) == 0) {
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
        /* A fast bin's first chunk. */
        if (nb <= state->max_fast) {
            igArenaChunk **fb = &state->fastbins[fastbin_index(nb)];
            if ((victim = *fb) != 0) {
                *fb = chunkLinks(victim)->fd;
                setChunkPayload(victim, bytes, nb);
                IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckRemallocedChunk(victim, nb));
                return chunk2mem(victim);
            }
        }
        /* A small bin's oldest chunk, which fits exactly. */
        unsigned int idx;
        igArenaChunk *bin;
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
        /* The unsorted chunks, oldest first: the last remainder is split for small requests, an exact fit is taken, all others
         * go to their bins; a large bin is kept in order of size, the largest first. */
        igArenaChunk *bck;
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
            igArenaChunk *fwd;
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
        /* The smallest chunk of the request's own large bin that is large enough. */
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
                        set_only_unsorted(state, remainder);
                        IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckMallocedChunk(victim, nb));
                        return chunk2mem(victim);
                    }
                }
            }
        }
        /* The next larger bin that has a chunk, found by the bin map; any chunk there is large enough. */
        ++idx;
        bin = bin_at(state, idx);
        unsigned int block; /* without a value here: a jump to use_top must not pass one */
        unsigned int map;
        unsigned int bit;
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
                    set_only_unsorted(state, remainder);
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
        if (_size != 0 || _poolPreSized == PRESIZE_PENDING) {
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
 * fast bins and trims the top.
 * The names are dlmalloc's: `p` is the chunk, `fb` its fast bin, `bck` and `fwd` the ones it goes between in the unsorted
 * list, whose head is `bck`. */
void igArenaMemoryPool::igArena_free(void *mem)
{
    if (testHeapIntegrityCheckLevel(kHeavyChecking)) {
        igArenaCheckMallocState check(this);
    }
    igArenaState *state = _arenaState;
    if (mem != 0) {
        igArenaChunk *p = mem2chunk(mem);
        unsigned int size = chunksize(p);
        IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckInUseChunk(p));
        if (size <= state->max_fast) {
            set_fastchunks(state);
            igArenaChunk **fb = &state->fastbins[fastbin_index(size)];
            setForwardLink(p, *fb);
            *fb = p;
        } else if (!chunk_is_mmapped(p)) {
            set_anychunks(state);
            igArenaChunk *nextchunk = chunk_at_offset(p, size);
            unsigned int nextsize = chunksize(nextchunk);
            if (!p->prevInUse) {
                unsigned int prevsize = prev_size(p);
                size += prevsize;
                p = (igArenaChunk *)((char *)p - prevsize);
                unlink_chunk(p);
            }
            if (nextchunk != state->top) {
                int nextinuse = chunk_at_offset(nextchunk, nextsize)->prevInUse;
                nextchunk->prevInUse = 0;
                if (!nextinuse) {
                    unlink_chunk(nextchunk);
                    size += nextsize;
                }
                set_head(this, p, (unsigned int)-1, size, 0);
                p->prevInUse = 1;
                set_foot(p, size);
                igArenaChunk *bck = unsorted_chunks(state);
                igArenaChunk *fwd = chunkLinks(bck)->fd;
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
 * initialised instead.
 * The names are dlmalloc's: `fb` is a fast bin and `maxfb` the last, `p` the chunk and `nextp` the next one in its bin. */
void igArenaMemoryPool::consolidate()
{
    igArenaState *state;
    igArenaChunk **fb;
    igArenaChunk **maxfb;
    igArenaChunk *p;
    unsigned int size;
    igArenaChunk *nextp;
    if (testHeapIntegrityCheckLevel(kHeavyChecking)) {
        igArenaCheckMallocState check(this);
    }
    state = _arenaState;
    if (state->max_fast != 0) {
        clear_fastchunks(state);
        igArenaChunk *unsortedBin = unsorted_chunks(state);
        maxfb = &state->fastbins[fastbin_index(state->max_fast)];
        fb = &state->fastbins[0];
        do {
            if ((p = *fb) != 0) {
                *fb = 0;
                do {
                    IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckInUseChunk(p));
                    nextp = chunkLinks(p)->fd;
                    size = chunksize(p);
                    igArenaChunk *nextchunk = chunk_at_offset(p, size);
                    unsigned int nextsize = chunksize(nextchunk);
                    if (!p->prevInUse) {
                        unsigned int prevsize = prev_size(p);
                        size += prevsize;
                        p = (igArenaChunk *)((char *)p - prevsize);
                        unlink_chunk(p);
                    }
                    if (nextchunk != state->top) {
                        int nextinuse = chunk_at_offset(nextchunk, nextsize)->prevInUse;
                        nextchunk->prevInUse = 0;
                        if (!nextinuse) {
                            size += nextsize;
                            unlink_chunk(nextchunk);
                        }
                        igArenaChunk *firstUnsorted = chunkLinks(unsortedBin)->fd;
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
 * payload copied and the old chunk freed. A system-mapped chunk cannot be resized.
 * The names are dlmalloc's, some of which retail's messages show: `nb` is the chunk's bytes for the request with
 * its header, `oldp` and `newp` the chunk before and after, `s` and `d` what the copy reads and writes,
 * `ncopies` its words. */
void *igArenaMemoryPool::igArena_realloc(void *oldmem, unsigned int bytes)
{
    igArenaChunk *newp;
    unsigned int newsize;
    igArenaChunk *next;
    unsigned int copysize;
    unsigned int ncopies;
    unsigned int newHeader;
    if (testHeapIntegrityCheckLevel(kHeavyChecking)) {
        igArenaCheckMallocState check(this);
    }
    igArenaState *state = _arenaState;
    unsigned int nb = 0;
    bool keepHeader = false;
    if (oldmem == 0) {
        return igArena_malloc(bytes);
    }
    if (REQUEST_OUT_OF_RANGE(bytes)) {
        if (allocationFailure(bytes, kAllocationFailureMaxSizeExceeded) == 0) {
            return 0;
        }
    } else {
        unsigned int smallest = _smallestChunkSize;
        nb = (bytes + headerBytesFor(bytes, (unsigned int)_poolIndex >> 1) + MALLOC_ALIGN_MASK) & ~MALLOC_ALIGN_MASK;
        if (nb < smallest) {
            nb = smallest;
        }
    }
    /* Only a system-mapped chunk comes to a second round: it cannot be resized, and the failure handler may ask to try
     * again. Every other way returns in the first. */
    for (;;) {
        igArenaChunk *oldp = mem2chunk(oldmem);
        unsigned int oldsize = chunksize(oldp);
        unsigned int oldHeader = oldp->extended == 0 ? SHORT_HEADER_BYTES : LONG_HEADER_BYTES;
        int prevInUse = prev_inuse(oldp);
        newHeader = headerBytesFor(bytes, (unsigned int)_poolIndex >> 1);
        if (newHeader < oldHeader) {
            keepHeader = true;
            nb += oldHeader - newHeader;
            newHeader = oldHeader;
        }
        IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckInUseChunk(oldp));
        unsigned int *s;
        unsigned int *d;
        if (!chunk_is_mmapped(oldp)) {
            /* The chunk is large enough: what is left over is split off below, if it makes a chunk. */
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
                /* It is too small: it grows into the top or into a free chunk after it, or moves. */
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
                    char *newmem = (char *)igArena_malloc(bytes);
                    if (newmem == 0) {
                        return 0;
                    }
                    newp = mem2chunk(newmem);
                    newsize = chunksize(newp);
                    prevInUse = prev_inuse(oldp);
                    /* The new chunk may turn out to be the one right after; then the two are one and nothing is copied. */
                    if (newp == next) {
                        IG_MEMORY_POOL_CHECK_HEAVY(igArenaDoCheckMallocState());
                        newsize += oldsize;
                        newp = oldp;
                    } else {
                        /* dlmalloc's copy by hand for up to nine words. */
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
            /* In place: nothing left over, too little for a chunk of its own, or a remainder that is freed. */
            unsigned int remainderSize = newsize - nb;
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
                igArenaChunk *remainder = chunk_at_offset(newp, nb);
                set_head(this, remainder, (unsigned int)-1, remainderSize, 0);
                remainder->prevInUse = 1;
                chunk_at_offset(remainder, remainderSize)->prevInUse = 1;
                igArena_free(chunk2mem(remainder));
            }
            IG_MEMORY_POOL_CHECK_LIGHT(igArenaDoCheckInUseChunk(newp));
            return chunk2mem(newp);
        }
        IG_MEMORY_POOL_CHECK_MODERATE(igArenaDoCheckMallocState());
        if (allocationFailure(bytes, kAllocationFailureSystemMemoryExhausted) == 0) {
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
 * address and, when it is big enough to stand as a chunk, the part after the request.
 * The names are dlmalloc's, some of which retail's messages show: `nb` is the chunk's bytes for the request with
 * its header, `m` the memory first got and `p` its chunk, `brk` where the aligned chunk begins, `newp` that chunk. */
void *igArenaMemoryPool::igArena_memalign(unsigned int alignment, unsigned int bytes)
{
    igArenaChunk *p;
    igArenaChunk *newp;
    unsigned int newsize;
    igArenaChunk *remainder;
    unsigned int remainderSize;
    if (testHeapIntegrityCheckLevel(kHeavyChecking)) {
        igArenaCheckMallocState check(this);
    }
    unsigned int nb = 0;
    if (alignment <= MALLOC_ALIGNMENT) { /* as every block has */
        return igArena_malloc(bytes);
    }
    if (alignment < MINSIZE) {
        alignment = MINSIZE;
    }
    /* Not a power of two: the next one. */
    if ((alignment & (alignment - 1)) != 0) {
        unsigned int power = MALLOC_ALIGNMENT * 2;
        while (power < alignment) {
            power <<= 1;
        }
        alignment = power;
    }
    if (REQUEST_OUT_OF_RANGE(bytes)) {
        if (allocationFailure(bytes, kAllocationFailureMaxSizeExceeded) == 0) {
            return 0;
        }
    } else {
        nb = (bytes + headerBytesFor(bytes, (unsigned int)_poolIndex >> 1) + MALLOC_ALIGN_MASK) & ~MALLOC_ALIGN_MASK;
        if (nb < _smallestChunkSize) {
            nb = _smallestChunkSize;
        }
    }
    /* Room for the alignment, and for a chunk before the aligned address, which must be large enough to be freed. */
    char *m = (char *)igArena_malloc(nb + alignment + MINSIZE);
    if (m == 0) {
        return 0;
    }
    p = mem2chunk(m);
    unsigned int size = chunksize(p);
    if ((unsigned int)m % alignment != 0) {
        /* The aligned chunk begins a header before the aligned address, and one step later if what is left before it
         * could not stand as a chunk. */
        char *brk = (char *)(((unsigned int)m + alignment - 1) & -(int)alignment) - headerBytesFor(bytes, (unsigned int)_poolIndex >> 1);
        if ((unsigned int)(brk - (char *)p) < MINSIZE) {
            brk += alignment;
        }
        newp = (igArenaChunk *)brk;
        /* The chunk is now three: `leadsize` bytes before, the aligned one, and the remainder if it is large enough. */
        unsigned int leadsize = brk - (char *)p;
        newsize = size - leadsize;
        remainderSize = newsize - nb;
        if (remainderSize >= _smallestChunkSize) {
            newsize -= remainderSize;
        } else {
            remainderSize = 0;
        }
        remainder = (igArenaChunk *)(brk + newsize);
        /* Of a system-mapped chunk nothing can be freed; the part before is noted in the word before the header. */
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
        /* The part before becomes a chunk of its own and is freed, then the remainder. */
        int used = prev_inuse(p);
        set_head(this, p, (unsigned int)-1, leadsize, 0);
        p->prevInUse = used;
        igArena_free(chunk2mem(p));
        if (remainderSize != 0) {
            igArena_free(chunk2mem(remainder));
        } else {
            IG_PRINTF(("remainder was empty.\n"));
        }
        p = newp;
        IG_MEMORY_POOL_ASSERT_MESSAGE(newsize >= nb && (unsigned int)chunk2mem(p) % alignment == 0, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E64) Corrupted block.", p));
    } else if (!chunk_is_mmapped(p)) {
        /* The memory happened to be aligned: only what is behind the request goes back. */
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
        HeapIntegrityCheckLevel level = _heapIntegrityCheckLevel;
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
        MessageLevel level = _messageLevel;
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

/* Makes the pool ready for use. One with a pre-size takes that memory from the system now: the first allocation does it,
 * so a small block is allocated and freed. */
void igArenaMemoryPool::activate()
{
    if (!_isActive) {
        clearLocalStatistics();
        _systemAllocated = 0;
        _isActive = true;
        _poolPreSized = PRESIZE_PENDING;
        if (_poolOptionFlags & kAutoLock) {
            igResult result = setAutoLockAllocationState(true);
        }
        if (_preSize != 0) {
            free(malloc(16));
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
        unsigned long long usable = bytes & ~3ULL;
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
    long long size = _size;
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
    }
    return g_resultFailure;
}

long long igArenaMemoryPool::getMaxSize() const
{
    return _maxSize;
}

/* Sets how much system memory the pool takes at its first allocation. An active pool takes it now: a small block is
 * allocated and freed again. */
igResult igArenaMemoryPool::setPreSize(unsigned int bytes)
{
    _preSize = bytes;
    _poolPreSized = PRESIZE_PENDING;
    if (isActive()) {
        free(malloc(16));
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

/* The stretches of system memory the arena has: its list of blocks holds two entries for each, start and end. */
int igArenaMemoryPool::getArenaCount() const
{
    return _arenaState->blockCount / 2;
}

int igArenaMemoryPool::getArenaCountHigh() const
{
    return _arenaState->maxBlockPairs;
}

long long igArenaMemoryPool::getTotalArenaSize() const
{
    long long size = _size;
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

/* Allocates `n` blocks of the given sizes as one gang (GangRecord) and stores their addresses in `array`, or null in all
 * of them. It adds up what the members take, gets one block for all, and writes each member's record, header and
 * sentinels. More than 8 bytes of alignment would need gangAllocAligned, which always fails here.
 * A bug of the original: with sentinels the write position moves on by them twice, since the chunk's size has them in it
 * already, but the sum counts them once. From three members on the gang can run past its block. */
igResult igArenaMemoryPool::gangAlloc(int n, unsigned int *size, void **array)
{
    int guard = 0;
    unsigned i;
    if (isUseSentinels()) {
        guard = GANG_SENTINEL_BYTES;
    }
    /* The block starts with two words. One is counted here, the other fits into the spare word of the first member, whose
     * record needs no filling up. */
    unsigned total = guard + 4;
    if (_alignment > MALLOC_ALIGNMENT) {
        unsigned short *alignments = (unsigned short *)malloc((unsigned short)n * 2);
        for (i = 0; i < (unsigned short)n; i++) {
            alignments[i] = _alignment;
        }
        igResult result = gangAllocAligned(n, size, array, alignments);
        free(alignments);
        return result;
    }
    for (i = 0; i < (unsigned short)n; i++) {
        unsigned blockSize = guard + size[i];
        unsigned overhead = headerBytesFor(blockSize, (unsigned)_poolIndex >> 1);
        /* rounded up to a word */
        unsigned chunk = (blockSize + overhead + 3) & ~3;
        if (chunk < 4) {
            chunk = 4;
        }
        /* A member's size with its record, set in two steps: the variable then has a register
         * of its own, as in retail. */
        unsigned entry = chunk + GANG_MEMBER_OVERHEAD;
        entry = roundUp8(entry);
        total += entry;
    }
    char *block = 0;
    for (;;) {
        if (total + (int)_localNetAllocated <= _maxSize) {
            block = (char *)malloc(total);
            if (block != 0) {
                /* The write position is declared ahead of `first`, which lives on the stack. */
                char *cursor;
                GangRecord *first;
                igArenaChunk *h;
                _localAllocationCount += (unsigned short)n;
                _localNetAllocationCount += (unsigned short)n;
                block += 4; /* over the unused word */
                if (_localNetAllocationCountHigh < _localNetAllocationCount) {
                    _localNetAllocationCountHigh = _localNetAllocationCount;
                }
                *(unsigned *)block = total; /* the word with the byte count; the members follow */
                first = (GangRecord *)(block + 4);
                cursor = block + 4 + GANG_RECORD_BYTES;
                /* The first member. */
                first->offset = 0;
                first->count = (unsigned short)n;
                h = (igArenaChunk *)cursor;
                initBlockHeader(this, h, size[0] + guard, 0, true, false);
                array[0] = chunk2mem(h);
                cursor += chunksize(h);
                if (guard != 0) {
                    setGangSentinels(h, array[0]);
                    cursor += guard;
                }
                /* The others, each with its record on a multiple of 8. */
                for (i = 1; i < (unsigned short)n; i++) {
                    if ((unsigned)cursor & MALLOC_ALIGN_MASK) {
                        cursor += 4;
                    }
                    ((GangRecord *)cursor)->offset = cursor - (char *)first;
                    ((GangRecord *)cursor)->count = 0;
                    cursor += GANG_RECORD_BYTES;
                    h = (igArenaChunk *)cursor;
                    initBlockHeader(this, h, guard + size[i], 0, true, false);
                    array[i] = chunk2mem(h);
                    cursor += chunksize(h);
                    if (guard != 0) {
                        setGangSentinels(h, array[i]);
                        cursor += guard;
                    }
                }
            }
            break;
        }
        if (allocationFailure(total, kAllocationFailureMaxSizeExceeded) == 0) {
            if (isAssertOnMaxSizeReached()) {
                IG_MEMORY_POOL_ASSERT_MESSAGE((total + (int)_localNetAllocated) <= _maxSize, ("igArenaMemoryPool(E98): Maximum memory size limit of %d bytes reached.  %d bytes already allocated.", (unsigned)_maxSize, (int)_localNetAllocated));
            } else {
                /* A bug of the original: it prints the address of the sizes, not the request's size */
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

/* Frees a whole gang at once, the counterpart of gangAlloc: `array` has the addresses of its `n` members, and only the
 * first is needed, since all members lie in one block. The way to the block's start goes backwards: from the first
 * member's memory to its header, to its gang record, over the word with the gang's byte count and over the unused word
 * before that. The record has the number of members that were not freed one by one before. */
void igArenaMemoryPool::gangFree(unsigned int n, void **array)
{
    GangRecord *record = gangRecord(mem2chunk(*array));
    _localFreeCount += record->count;
    _localNetAllocationCount -= n;
    unsigned int *total = (unsigned int *)record - 1; /* the word with the gang's byte count */
    /* matching construct: subtracted from the address; from the pointer it is one instruction less */
    free((void *)((int)total - 4)); /* the unused word, with which the block begins */
}

/* Allocates a block straight from the system allocator on the pool's behalf. The block always takes
 * the 12-byte header, marked external to tell it from an arena chunk. With the sentinel option it gets them like a gang's
 * member, without padding for an alignment. */
void *igArenaMemoryPool::selfContiguousMalloc(unsigned int size)
{
    lock();
    int guard = 0;
    char *result = 0;
    if (isUseSentinels()) {
        guard = GANG_SENTINEL_BYTES;
    }
    for (;;) {
        if (size + (int)_localNetAllocated <= _maxSize) {
            igArenaChunk *chunk;
            unsigned total = size + guard;
            chunk = (igArenaChunk *)igSystemMemoryManager->systemMalloc(guard + (size + LONG_HEADER_BYTES));
            if (chunk != 0) {
                initBlockHeader(this, chunk, total, 0, false, true);
                if (_size == 0 && _updateStatistics) {
                    updateUserStatistics(size, chunksize(chunk), 1);
                }
                result = chunk2mem(chunk);
                if (isFillMemory()) {
                    memset(result, kNewMemoryFill, chunksize(chunk) - chunkHeaderBytes(chunk) - guard);
                } else if (isZeroMemory()) {
                    memset(result, 0, chunksize(chunk) - chunkHeaderBytes(chunk) - guard);
                }
                if (guard != 0) {
                    ((SentinelHead *)result)->mark = HEAD_SENTINEL;
                    ((SentinelHead *)result)->offset = sizeof(SentinelHead);
                    result += sizeof(SentinelHead);
                    *(unsigned *)((char *)chunk + chunksize_signed(chunk) - 4) = TAIL_SENTINEL;
                }
            } else {
                IG_MEMORY_POOL_REPORT_NOTIFICATION(("igArenaMemoryPool[%d](E82) - malloc failed on request of %d bytes\n", _poolIndex, size));
            }
            break;
        }
        if (allocationFailure(size, kAllocationFailureMaxSizeExceeded) == 0) {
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
    _maxSize = -1;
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
    _poolPreSized = PRESIZE_PENDING;
    _smallestChunkSize = 16; /* a header and the two links of a free chunk, rounded up to 8 */
    if (_arenaState->blocks == 0) {
        _arenaState->blocks = (igArenaChunk **)igSystemMemoryManager->systemCalloc(FIRST_BLOCK_CAPACITY, sizeof(igArenaChunk *));
        if (_arenaState->blocks == 0) {
            IG_REPORT_ALWAYS(ERROR, ("Unable to allocate memory for arena state."));
        }
        _arenaState->blockCapacity = FIRST_BLOCK_CAPACITY;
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
    if (_size == 0) {
        consolidate();
    }
    if ((int)_localNetAllocated != 0) {
        const char *name = igGetMemoryPoolName(this);
        checkHeap();
        igArenaChunk **blocks;
        IG_MEMORY_POOL_REPORT_NOTIFICATION(("igArenaMemoryPool[%s index %d](E84) being reset with outstanding memory blocks of %d bytes.\n", name ? name : "", _poolIndex, (int)getLocalNetAllocated()));
        displayOutstandingAllocations();
    } else if (_localNetAllocationCount != 0) {
        const char *name = igGetMemoryPoolName(this);
        IG_MEMORY_POOL_REPORT_NOTIFICATION(("igArenaMemoryPool[%s index %d](E85) being reset with %d outstanding allocations.\n", name ? name : "", _poolIndex, (int)getLocalNetAllocationCount()));
        displayOutstandingAllocations();
    }
    int inhibit = (_poolOptionFlags & kInhibitArenaCountMessage) != 0;
    if (!inhibit && getArenaCountHigh() > 1U) {
        const char *name = igGetMemoryPoolName(this);
        IG_MEMORY_POOL_REPORT_NOTIFICATION(("igArenaMemoryPool[%s index %d](E115) used a high of %d arenas.  This might mean system memory is fragmenting.\n", name ? name : "", _poolIndex, getArenaCountHigh()));
    }
    g_igArenaMemoryPool_shutdownNetAllocated += (int)_localNetAllocated;
    g_igArenaMemoryPool_shutdownNetAllocatedWithOverhead += (int)_localNetAllocatedWithOverhead;
    if (_size == 0) {
        trim(false);
    }
    igArenaState *state = _arenaState;
    if (state != 0) {
        igArenaChunk **blocks;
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

/* For a pool made before the object system runs (_instantiateFromPool): after the base's constructor with `boot`, the default
 * constructor runs on the same object. igObject::igObject(bool) does the same. */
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
    if (block == 0) {
        return false;
    }
    if (((SentinelHead *)block)[-1].mark == HEAD_SENTINEL) {
        unsigned int offset;
        offset = ((SentinelHead *)block)[-1].offset;
        if (offset <= MAX_SENTINEL_OFFSET) {
            block = block - offset;
        } else {
            return false;
        }
    }
    igArenaChunk *chunk = mem2chunk(block);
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

/* Half the index stands in each chunk's header. From SHORT_POOL_LIMIT on it needs the 12-byte header, so a chunk that
 * has room for that header and two links is 24 bytes, else 16. */
void igArenaMemoryPool::setMemoryPoolIndex(int index)
{
    _poolIndex = index;
    if (_poolIndex >= SHORT_POOL_LIMIT * 2) {
        _smallestChunkSize = 0x18;
    } else {
        _smallestChunkSize = 0x10;
    }
}

igResult igArenaMemoryPool::setContainingMemoryPool(const void *mem, igMemoryPool *pool)
{
    int targetIndex = pool->getMemoryPoolIndex();
    if (canHoldPoolIndex(targetIndex)) {
        if (((SentinelHead *)mem)[-1].mark == HEAD_SENTINEL) {
            unsigned int offset = ((SentinelHead *)mem)[-1].offset;
            if (offset <= MAX_SENTINEL_OFFSET) {
                mem = (char *)mem - offset;
            } else {
                return g_resultFailure;
            }
        }
        igArenaChunk *chunk = mem2chunk(mem);
        int poolIndex = pool->getMemoryPoolIndex() >> 1;
        chunk->poolLow = poolIndex;
        if (chunk->extended == 1) {
            chunk->poolHigh = poolIndex >> SHORT_POOL_BITS;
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
    if (block == 0) {
        return -1;
    }
    if (((SentinelHead *)block)[-1].mark == HEAD_SENTINEL) {
        unsigned int offset;
        offset = ((SentinelHead *)block)[-1].offset;
        if (offset <= MAX_SENTINEL_OFFSET) {
            block = block - offset;
        } else {
            return -1;
        }
    }
    igArenaChunk *chunk = mem2chunk(block);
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
        _arenaState->blocks = (igArenaChunk **)igSystemMemoryManager->systemCalloc(FIRST_BLOCK_CAPACITY, sizeof(igArenaChunk *));
        if (_arenaState->blocks == 0) {
            IG_REPORT_ALWAYS(ERROR, ("Unable to allocate memory for arena state."));
        }
        _arenaState->blockCapacity = FIRST_BLOCK_CAPACITY;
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
int igArenaMemoryPool::_defaultMessageLevel = 1;
int igArenaMemoryPool::_defaultPoolOptionFlags = 0xc;

/* The arena pool's allocate / reallocate / free core: size -1 frees `oldMem`; otherwise it is
 * (re)allocated from the arena, with the out-of-memory hook given a chance to make room before the
 * maximum size refuses the request. With the sentinel option every block starts with `headBytes` of
 * padding, whose last word is the head sentinel and the word before it the padding's size, and has a
 * tail sentinel in the last word of its chunk. */
void *igArenaMemoryPool::memoryOperation(void *oldMem, int newSize, unsigned short alignment)
{
    int newBytes;
    int total;
    /* matching construct: the first value is never used; without it the stack slots of three of these change places
     * (initialising all of them here leaves two instructions swapped) */
    int oldHeadBytes = 0;
    int oldSize;
    int headBytes;
    igArenaChunk *chunk;
    char *result;

    oldSize = 0;
    int oldBytes = 0;
    oldHeadBytes = 0;
    int sentinelBytes = 0;
    int oldSentinelBytes = 0;
    headBytes = 0;
    chunk = 0;
    bool moved = false;
    _memoryOperationOrdinal++;
    /* A bug of the original: the wrong test; the message calls the freeing of a block "an allocation" */
    if (isAssertOnMemoryOperation()) {
        IG_MEMORY_POOL_REPORT_WARNING(("igArenaMemoryPool(E110): Assert-on-memory-operation is in effect and %s was requested.", (newSize == -1 && oldMem == 0) ? "a deallocation" : "an allocation"));
        if (allocationFailure(newSize, kAllocationFailureMemoryOperationInhibited) == 0) {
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
        /* Free. First the chunk is found behind the sentinels, which a block may have from before the option went off. */
        if (newSize == -1) {
            result = 0;
            if (oldMem != 0) {
                if (sentinelBytes != 0) {
                    if (((SentinelHead *)oldMem)[-1].mark == HEAD_SENTINEL) {
                        oldHeadBytes = ((SentinelHead *)oldMem)[-1].offset;
                        oldMem = (char *)oldMem - oldHeadBytes;
                        oldSentinelBytes = oldHeadBytes + 4;
                        chunk = mem2chunk(oldMem);
                        unsigned *tail = tailSentinel(chunk);
                        if (*tail != TAIL_SENTINEL) {
                            IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::free(E88): Bad tail sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", (unsigned)oldMem + 8u, TAIL_SENTINEL, *tail));
                        }
                    } else {
                        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::free(E89): Bad head sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", oldMem, HEAD_SENTINEL, ((SentinelHead *)oldMem)[-1].mark));
                    }
                } else if (((SentinelHead *)oldMem)[-1].mark == HEAD_SENTINEL) {
                    oldHeadBytes = ((SentinelHead *)oldMem)[-1].offset;
                    if (oldHeadBytes > MAX_SENTINEL_OFFSET) {
                        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::free(E107): Bad head sentinel off.  Offset 0x%x.", (unsigned)oldMem + 8u, oldHeadBytes));
                        unlock();
                        return 0;
                    }
                    oldMem = (char *)oldMem - oldHeadBytes;
                    oldSentinelBytes = oldHeadBytes + 4;
                    chunk = mem2chunk(oldMem);
                    unsigned *tail = tailSentinel(chunk);
                    if (*tail != TAIL_SENTINEL) {
                        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::free(E108): Bad tail sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", (unsigned)oldMem + 8u, TAIL_SENTINEL, *tail));
                    }
                } else {
                    chunk = mem2chunk(oldMem);
                }
            } else {
                unlock();
                return 0;
            }
            if (chunk != 0) {
                oldSize = chunk->getSize() - oldSentinelBytes;
                oldBytes = chunksize(chunk);
                IG_MEMORY_TRIGGER_CHECK(this, kDeallocation, oldMem, oldSize);
                if (_poolIndex != chunk->getMemoryPoolIndex()) {
                    IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::free(E112): Attempt to free user block 0x%08x from pool[%d] with pool[%d].", oldMem, chunk->getMemoryPoolIndex(), _poolIndex));
                }
                if (isFillMemory()) {
                    memset(oldMem, kFreedMemoryFill, oldBytes - chunkHeaderBytes(chunk));
                }
                /* The block goes back to where it came from: the system, a gang, which goes when its last member does, or the arena. */
                if (chunkIsExternal(chunk)) {
                    igSystemMemoryManager->systemFree(chunk);
                    if (_size == 0) {
                        if (_updateStatistics) {
                            updateUserStatistics(oldSize, oldBytes, 0);
                        }
                    }
                } else if (chunk->gangMember) {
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
                /* A bug of the original: the address printed is the pool's index */
                IG_MEMORY_POOL_REPORT_NOTIFICATION(("igArenaMemoryPool::free(E90) - Invalid memory block 0x%x.\n", _poolIndex, oldMem));
            }
            break;
        }
        /* Over the pool's limit: the hook may make room, then all is tried again. */
        if ((unsigned int)(newSize + (int)_localNetAllocated) > _maxSize) {
            IG_MEMORY_TRIGGER_CHECK(this, kAllocation, 0, newSize);
            if (allocationFailure(newSize, kAllocationFailureMaxSizeExceeded) != 0) {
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
        /* The new block: an old one is resized in place, or by a new one when its alignment or its sentinels do not fit. */
        total = newSize + sentinelBytes;
        char *fresh;
        if (oldMem != 0) {
            if (sentinelBytes != 0) {
                if (((SentinelHead *)oldMem)[-1].mark == HEAD_SENTINEL) {
                    oldHeadBytes = ((SentinelHead *)oldMem)[-1].offset;
                    oldMem = (char *)oldMem - oldHeadBytes;
                    oldSentinelBytes = oldHeadBytes + 4;
                    chunk = mem2chunk(oldMem);
                    unsigned *tail = tailSentinel(chunk);
                    if (*tail != TAIL_SENTINEL) {
                        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::realloc(E92): Bad tail sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", (char *)oldMem + oldHeadBytes, TAIL_SENTINEL, *tail));
                    }
                } else {
                    chunk = mem2chunk(oldMem);
                    if (getMemoryPoolByIndex(chunk->getMemoryPoolIndex()) != this) {
                        IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::realloc(E109): Invalid memory block header.  Address 0x%x.", oldMem));
                        unlock();
                        return 0;
                    }
                }
            } else {
                chunk = mem2chunk(oldMem);
            }
            if (_poolIndex != chunk->getMemoryPoolIndex()) {
                IG_MEMORY_POOL_REPORT_ERROR(("igArenaMemoryPool::free(E113): Attempt to free user block 0x%08x from pool[%d] with pool[%d].", oldMem, chunk->getMemoryPoolIndex(), _poolIndex));
            }
            oldSize = chunk->getSize() - oldSentinelBytes;
            oldBytes = chunksize(chunk);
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
            igArenaChunk *newHeader = mem2chunk(fresh);
            newBytes = chunksize(newHeader);
            IG_MEMORY_POOL_ASSERT_MESSAGE(total == newHeader->getSize(), IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E65) Software error - unexpected block size.", newHeader));
            /* A block that moved is copied and the old one freed; the others only change the statistics. */
            if (oldMem != 0) {
                if (moved) {
                    memcpy(fresh + headBytes, (char *)oldMem + oldHeadBytes, oldSize > newSize ? newSize : oldSize);
                    if (isFillMemory()) {
                        memset(oldMem, kFreedMemoryFill, oldBytes - chunkHeaderBytes(chunk));
                    }
                    if (chunkIsExternal(chunk)) {
                        if (_size == 0 && _updateStatistics) {
                            updateUserStatistics(oldSize, oldBytes, 0);
                        }
                        igSystemMemoryManager->systemFree(chunk);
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
                memset(result, kNewMemoryFill, newSize);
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
    if (_size != 0) {
        return (void *)-1U;
    }
    char *block = (char *)igSystemMemoryManager->systemAllocate(addressHint, size);
    if (block != (char *)-1) {
        _systemAllocated = _systemAllocated + size;
        if (block < _arenaState->lowestAddress) {
            _arenaState->lowestAddress = block;
        }
        char *blockEnd = block + size;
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

/* The later kit (alchemy-kit_202309) describes it as the way for a derived pool to get an arena state of its own without raw
 * memory. Here it does nothing, and nothing in the game calls it. */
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
