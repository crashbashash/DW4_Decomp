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
        char *vtable = *(char **)((char *)src + g_objectSystem->vtableProbeOffset);
        setFromMemory(src, vtable + offset);
    }
}

void igVirtualCFuncMetaField::resetByReference(igObject *src)
{
    if (src != 0) {
        int offset = *(int *)_default;
        char *vtable = *(char **)((char *)src + g_objectSystem->vtableProbeOffset);
        setFromMemory(src, vtable + offset);
    }
}

int igVirtualCFuncMetaField::computeRequiredAlignment()
{
    return 4;
}
}
}

/* By event bit: 1 allocates, 2 frees, 4 reallocates. */
char *g_arenaTriggerEventNames[8] = { "None", "Alloc", "Free", "", "Realloc", "", "", "" };
int g_arenaTriggerEventMask = 7;
int g_arenaTriggerPoolIndex = -1;
int g_arenaTriggerAddress = -1;
int g_arenaTriggerSize = -1;
int g_arenaTriggerOrdinal = -1;
int g_arenaTriggerEventCount = -1;
int g_arenaOperationOrdinal;
int g_arenaTriggerConditions;

/* The arena's allocation trigger, called on every operation while the trigger is armed. Each armed condition that
 * holds sets one bit (pool, address, size, operation ordinal, event-tracker count); when every bit the trigger asks
 * for is set, the installed handler runs, or else the event is reported. */
void igArenaMemoryPool_CheckTriggerEvent(igArenaMemoryPoolView *pool, int event, int address, int size) {
    int matched;
    int eventCount;

    if (g_arenaTriggerConditions != 0 && (matched = 0, eventCount = -1, (g_arenaTriggerEventMask & event) != 0)) {
        if (g_arenaTriggerPoolIndex == pool->_poolIndex) {
            matched |= 1;
        }
        if (address == g_arenaTriggerAddress) {
            matched |= 2;
        }
        if (size == g_arenaTriggerSize) {
            matched |= 4;
        }
        if (g_arenaOperationOrdinal == g_arenaTriggerOrdinal) {
            matched |= 8;
        }
        if (g_arenaTriggerEventCount != -1) {
            int tracker = (int)((igMemoryPoolView *)pool)->getEventTracker();
            if (tracker != 0) {
                eventCount = igEventTracker_GetCount((int *)tracker);
                if (eventCount == g_arenaTriggerEventCount) {
                    matched |= 0x10;
                }
            }
        }
        if (matched != 0 && g_arenaTriggerConditions == (g_arenaTriggerConditions & matched)) {
            if (g_arenaTriggerHandler[0] != 0) {
                g_arenaTriggerHandler[0](pool, event, address, size, g_arenaOperationOrdinal, eventCount, matched);
                return;
            }
            if (Gap::Core::igArenaMemoryPool::_defaultMessageLevel < 4) {
                IG_REPORT_ALWAYS(NOTICE, ((const char *)"Arena trigger event(%s) address(0x%08x) size(0x%x) ord(%d) evt(%d) flags(0x%x).",
                                        g_arenaTriggerEventNames[event], address, size, g_arenaOperationOrdinal, eventCount, matched));
            }
        }
    }
}

static inline int isFreeChunk(igArenaChunk *h) { if (h->big == 1) { return h->extraUsed; } return 0; }


namespace Gap {
namespace Core {

/* dlmalloc's malloc_init_state: empties the bins, sets the tuning defaults and, when the pool was
 * given raw memory, makes all of it the top chunk. */
/* dlmalloc's malloc_init_state: empties the bins, sets the tuning defaults and, when the pool was
 * given raw memory, makes all of it the top chunk. */
void igArenaMemoryPool::igArenaInitState()
{
    igArenaState *state = _arenaState;
    unsigned long long size = _size;
    int i;
    int r;
    char *base;
    SystemAllocator_EnsureCreated();
    for (i = 1; i < 96; i++) {
        igArenaChunk *bin = &state->bins[i].header;
        chunkLinks(bin)->forward = bin;
        chunkLinks(bin)->back = bin;
    }
    state->topPad = 0;
    state->mmapLimit = 0;
    state->mmapThreshold = 0x40000;
    state->trimThreshold = 0x40000;
    state->flags |= 1;
    state->maxFast = (75 < _smallestChunkSize ? _smallestChunkSize : 72) | (state->maxFast & 3);
    if (size != 0) {
        base = (char *)getRawMemoryForPool();
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && base == 0 && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool(E1): Raw memory size set, but no memory"));
        }
        if (((unsigned int)base & 7) != 4) {
            char *unaligned = base;
            base = (char *)((((unsigned int)base + 7) & ~7) + 4);
            size -= base - unaligned;
        }
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && size <= _smallestChunkSize && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool(E2): Raw memory pool size too small.  Must be bigger than %d bytes.", _smallestChunkSize));
        }
        state->top = (igArenaChunk *)base;
        initChunkHeader(this, state->top, (unsigned int)-1, (int)size, 0);
        state->top->used = 1;
    } else {
        state->top = &state->bins[1].header;
    }
    state->pageSize = g_activeSystemAllocator->GetPageSize();
}


void igArenaMemoryPool::igArenaDoCheckChunk(igArenaChunk *p)
{
    igArenaState *state;
    unsigned int size;
    int r;
    char *high;
    char *low;
    unsigned int total;
    state = _arenaState;
    size = p->size;
    if (p->big == 1) {
        size += p->sizeHigh << 19;
    }
    size = (size + 3) & ~3;
    total = size + (p->words + 1) * 4;
    high = (char *)getHighestAddress();
    low = (char *)getLowestAddress();
    if (isFreeChunk(p) == 0) {
        if (p != state->top) {
            if (state->flags & 1) {
                if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && (char *)p < low && _messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, this);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", p,"(E3) Below used address range", low));
                }
                if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && high < (char *)p + total && _messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, this);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", p,"(E4) Above used address range", state->top));
                }
            }
        } else {
            if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && total < ((_smallestChunkSize + 7) & ~7) && _messageLevel > 0) {
                Memory_PrintPoolStatistics(0, this);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", p,"(E5) Block size less than", (_smallestChunkSize + 7) & ~7));
            }
            if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !p->used && _messageLevel > 0) {
                Memory_PrintPoolStatistics(0, this);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E6) Corrupted header"));
            }
        }
    } else if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && isFreeChunk(p) != 0 && _messageLevel > 0) {
        Memory_PrintPoolStatistics(0, this);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E10) Corrupted header"));
    }
}


/* dlmalloc's do_check_free_chunk: a free chunk is not in use, its footer repeats its size, its
 * neighbours are in use and its list links point back at it. */
/* dlmalloc's do_check_free_chunk: a free chunk is not in use, its footer repeats its size, its
 * neighbours are in use and its list links point back at it. */
void igArenaMemoryPool::igArenaDoCheckFreeChunk(igArenaChunk *p)
{
    igArenaState *state;
    igArenaChunk *next;
    unsigned int total;
    unsigned int size;
    int big;
    int r;
    state = _arenaState;
    total = chunkBytes(p);
    next = (igArenaChunk *)((char *)p + total);
    igArenaDoCheckChunk(p);
    size = p->size;
    big = p->big;
    if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0) {
        if (big == 1) {
            size += p->sizeHigh << 19;
        }
        size = (size + 3) & ~3;
        if (((igArenaChunk *)((char *)p + (size + (p->words + 1) * 4)))->used && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E11) This block should be marked as free but it's not."));
        }
    }
    if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && isFreeChunk(p) != 0 && _messageLevel > 0) {
        Memory_PrintPoolStatistics(0, this);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E12) Corrupted header"));
    }
    if (total >= ((_smallestChunkSize + 7) & ~7)) {
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && (total & 7) != 0 && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", p,"(E13) Chunk size not aligned", total));
        }
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && ((int)chunkLinks(p) & 7) != 0 && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E14) Misaligned, possibly corrupted header."));
        }
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && total != ((unsigned int *)next)[-1] && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", p,"(E15) Footer size doesn't match, possible corruption", total));
        }
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !p->used && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E16) Block may be corrupted - not consolidated."));
        }
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && next != state->top && !((igArenaChunk *)((char *)next + chunkBytes(next)))->used && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E17) Subsequent block may be corrupted - not consolidated."));
        }
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && (chunkLinks(p)->forward == 0 || chunkLinks(chunkLinks(p)->forward)->back != p) && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E18) Corrupted free list forward link."));
        }
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && (chunkLinks(p)->back == 0 || chunkLinks(chunkLinks(p)->back)->forward != p) && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E19) Corrupted free list back link."));
        }
    } else {
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && total != 4 && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", p,"(E20) Invalid marker size, possible corruption", total));
        }
    }
}


/* dlmalloc's do_check_inuse_chunk. Each failed check prints the pool statistics and reports a notice; answering
 * the notice with 2 silences that check for the rest of the run. */
/* dlmalloc's do_check_inuse_chunk. Each failed check prints the pool statistics and reports a notice; answering
 * the notice with 2 silences that check for the rest of the run. */
void igArenaMemoryPool::igArenaDoCheckInUseChunk(igArenaChunk *p)
{
    igArenaState *state;
    igArenaChunk *next;
    igArenaChunk *prev;
    int r;
    state = _arenaState;
    igArenaDoCheckChunk(p);
    if (isFreeChunk(p) != 0) {
        return;
    }
    if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !((igArenaChunk *)((char *)p + chunkBytes(p)))->used && _messageLevel > 0) {
        Memory_PrintPoolStatistics(0, this);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E21) This block should be marked as in use but it's not."));
    }
    next = (igArenaChunk *)((char *)p + chunkBytes(p));
    if (!p->used) {
        prev = (igArenaChunk *)((char *)p - ((int *)p)[-1]);
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && (igArenaChunk *)((char *)prev + chunkBytes(prev)) != p && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E22) Corrupted free list."));
        }
        igArenaDoCheckFreeChunk(prev);
    }
    if (next == state->top) {
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !next->used && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E23) This block should be marked as in use but it's not."));
        }
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && chunkBytes(next) < ((_smallestChunkSize + 7) & ~7) && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", p,"(E24) Block size too small, possible corruption", chunkBytes(next)));
        }
    } else if (!((igArenaChunk *)((char *)next + chunkBytes(next)))->used) {
        igArenaDoCheckFreeChunk(next);
    }
}
}
}

static inline int isFreeChunk2(igArenaChunk *h) { if (((igArenaChunk *)h)->big == 1) { return h->extraUsed; } return 0; }


namespace Gap {
namespace Core {

void igArenaMemoryPool::igArenaDoCheckRemallocedChunk(igArenaChunk *p, int s)
{
    igArenaState *state;
    unsigned int size;
    int r;
    char *high;
    char *low;
    unsigned int total;
    state = _arenaState;
    size = p->size;
    if (p->big == 1) {
        size += p->sizeHigh << 19;
    }
    size = (size + 3) & ~3;
    total = size + (p->words + 1) * 4;
    high = (char *)getHighestAddress();
    low = (char *)getLowestAddress();
    if (isFreeChunk(p) == 0) {
        if (p != state->top) {
            if (state->flags & 1) {
                if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && (char *)p < low && _messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, this);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", p,"(E25) Below used address range", low));
                }
                if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && high < (char *)p + total && _messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, this);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", p,"(E26) Above used address range", high));
                }
            }
        } else {
            if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && total < ((_smallestChunkSize + 7) & ~7) && _messageLevel > 0) {
                Memory_PrintPoolStatistics(0, this);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", p,"(E27) Block size less than", (_smallestChunkSize + 7) & ~7));
            }
            if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !p->used && _messageLevel > 0) {
                Memory_PrintPoolStatistics(0, this);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E28) Corrupted header"));
            }
        }
    } else if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && isFreeChunk2(p) != 0 && _messageLevel > 0) {
        Memory_PrintPoolStatistics(0, this);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E32) Corrupted header"));
    }
    if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && total < ((_smallestChunkSize + 7) & ~7) && _messageLevel > 0) {
        Memory_PrintPoolStatistics(0, this);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", p,"(E33) Block size too small - possible corruption", total));
    }
    if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && ((int)((char *)p + (p->big == 0 ? 4 : 12)) & 7) && _messageLevel > 0) {
        Memory_PrintPoolStatistics(0, this);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E34) Block not aligned properly"));
    }
    if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && (int)(total - s) < 0 && _messageLevel > 0) {
        Memory_PrintPoolStatistics(0, this);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", p,"(E35) Block size bad - possible corruption", total));
    }
    if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && (int)(total - (s + ((_smallestChunkSize + 7) & ~7))) >= 0 && _messageLevel > 0) {
        Memory_PrintPoolStatistics(0, this);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", p,"(E36) Block size bad - possible corruption", total));
    }
}


void igArenaMemoryPool::igArenaDoCheckMallocedChunk(igArenaChunk *p, int s)
{
    int messageLevel;
    int answer;

    igArenaDoCheckRemallocedChunk((igArenaChunk *)(unsigned char *)p, s);
    if (_heapIntegrityCheckLevel > 0) {
        messageLevel = _messageLevel;
        if ((messageLevel > 0) && !(*(unsigned char *)p & 1) && (messageLevel > 0)) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", (unsigned char *)p, "(E37) Corrupted header"));
        }
    }
}



/* dlmalloc's do_check_malloc_state: walks every fast bin and every bin, checking each chunk, that
 * it sits in the right bin, and that the bin map and the fast-chunk flag agree with what is there. */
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
    int r;
    unsigned int total = 0;
    /* dlmalloc's two compile-time asserts, on the size type and on the alignment being a power of
     * two: neither can fail, but the integrity level they test is still read here. */
    if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !(sizeof(unsigned int) <= sizeof(char *)) && _messageLevel > 0) {
        Memory_PrintPoolStatistics(0, this);
    }
    if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !((8 & (8 - 1)) == 0) && _messageLevel > 0) {
        Memory_PrintPoolStatistics(0, this);
    }
    if (state->top == 0 || state->top == &state->bins[1].header) {
        return;
    }
    if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && (state->pageSize & (state->pageSize - 1)) != 0 && _messageLevel > 0) {
        Memory_PrintPoolStatistics(0, this);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: %s","(E38) Corrupted control structure - page size bad."));
    }
    if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !((state->maxFast & ~3) <= (91 < _smallestChunkSize ? _smallestChunkSize : 88)) && _messageLevel > 0) {
        Memory_PrintPoolStatistics(0, this);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: %s","(E39) Corrupted control structure - bad _maxFastBinSize."));
    }
    maxFastBin = (state->maxFast >> 3) - 2;
    for (i = 0; i < 10; ++i) {
        p = state->fastBins[i];
        if (i > maxFastBin) {
            if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && p != 0 && _messageLevel > 0) {
                Memory_PrintPoolStatistics(0, this);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: %s","(E40) Corrupted control structure - all bins past _maxFastBinSize are not empty."));
            }
        }
        if (p != 0) {
            if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !IS_ARENA_CHUNK(this, p) && _messageLevel > 0) {
                Memory_PrintPoolStatistics(0, this);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::%s - Possibly corrupt memory block at: 0x%x","igArenaDoCheckMallocState(E95)", p));
            }
        }
        while (p != 0) {
            igArenaChunk *next;
            igArenaDoCheckInUseChunk(p);
            total += chunkBytes(p);
            if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && (chunkBytes(p) >> 3) - 2 != i && _messageLevel > 0) {
                Memory_PrintPoolStatistics(0, this);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E41) Corrupted control structure - chunk doesn't belong in this bin."));
            }
            next = chunkLinks(p)->forward;
            if (next != 0) {
                if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !IS_ARENA_CHUNK(this, next) && _messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, this);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E96) Corrupted free block link in block."));
                }
            }
            p = next;
        }
    }
    if (total != 0) {
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !(state->maxFast & 2) && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: %s","(E42) Corrupted control structure - expected some fast chunks."));
        }
    } else if (!(state->maxFast & 2)) {
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && total != 0 && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: %s","(E43) Corrupted control structure - not expecting any fast chunks."));
        }
    }
    for (i = 1; i < 96; ++i) {
        b = &state->bins[i].header;
        if (i >= 2) {
            binbit = state->binMap[i >> 5] & (1 << (i & 0x1f));
            empty = chunkLinks(b)->back == b;
            if (!binbit) {
                if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !empty && _messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, this);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: %s","(E44) Corrupted control structure - bin should have been empty."));
                }
            } else if (!empty) {
                if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !binbit && _messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, this);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: %s","(E45) Corrupted control structure - bin used bit should have been set."));
                }
            }
        }
        for (p = chunkLinks(b)->back; p != b; p = chunkLinks(p)->back) {
            igArenaDoCheckFreeChunk(p);
            size = chunkBytes(p);
            total += size;
            if (i >= 2) {
                idx = size < 256 ? size >> 3 : largeBinIndex(size);
                if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && idx != i && _messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, this);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E46) Corrupted block or free block list - bin block wrong size."));
                }
                if (size >= 256) {
                    if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !(chunkLinks(p)->back == b || chunkBytes(chunkLinks(p)->back) >= chunkBytes(p)) && _messageLevel > 0) {
                        Memory_PrintPoolStatistics(0, this);
                        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E47) Corrupted block or free block list - bad links or block size."));
                    }
                }
            }
            for (q = (igArenaChunk *)((char *)p + chunkBytes(p)); q != state->top && ((igArenaChunk *)((char *)q + chunkBytes(q)))->used && chunkBytes(q) >= ((_smallestChunkSize + 7) & ~7); q = (igArenaChunk *)((char *)q + chunkBytes(q))) {
                igArenaDoCheckInUseChunk(q);
            }
        }
    }
    if (_heapIntegrityCheckLevel > 0) {
        igArenaDoCheckChunk(state->top);
    }
}
}
}
