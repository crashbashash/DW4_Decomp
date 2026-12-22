namespace Gap {
namespace Core {

int igVirtualCFuncMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    int consumed;

    consumed = 0;
    sscanf(strVal, "0x%08x%n", (int *)dstMem, &consumed);
    return consumed;
}

igStringRef igVirtualCFuncMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    char buffer[1024];

    sprintf(buffer, (const char *)&text_0x_08x[0], *(const int *)srcMem);
    return igStringRef(buffer);
}

unsigned short igVirtualCFuncMetaField::computeSize()
{
    return 4;
}

void igVirtualCFuncMetaField::resetByValue(igObject *src)
{
    if (src != 0) {
        int offset = *(int *)_default;
        char *vtable = *(char **)((char *)src + ArkCore->getVTableOffset());
        setFromMemory(src, vtable + offset);
    }
}

void igVirtualCFuncMetaField::resetByReference(igObject *src)
{
    if (src != 0) {
        int offset = *(int *)_default;
        char *vtable = *(char **)((char *)src + ArkCore->getVTableOffset());
        setFromMemory(src, vtable + offset);
    }
}

int igVirtualCFuncMetaField::computeRequiredAlignment()
{
    return 4;
}
}
}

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
    for (i = 1; i < 96; i++) {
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
}
}



namespace Gap {
namespace Core {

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
    maxFastBin = (state->max_fast >> 3) - 2;
    for (i = 0; i < 10; ++i) {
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
            IG_MEMORY_POOL_ASSERT_MESSAGE((chunksize(p) >> 3) - 2 == i, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E41) Corrupted control structure - chunk doesn't belong in this bin.", p));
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
    for (i = 1; i < 96; ++i) {
        b = bin_at(state, i);
        if (i >= 2) {
            binbit = state->binmap[i >> 5] & (1 << (i & 0x1f));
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
                idx = size < 256 ? size >> 3 : largebin_index(size);
                IG_MEMORY_POOL_ASSERT_MESSAGE(idx == i, IG_MEMORY_POOL_BLOCK_ERROR_MESSAGE("(E46) Corrupted block or free block list - bin block wrong size.", p));
                if (size >= 256) {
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
}
}
