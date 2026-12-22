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
void igArenaMemoryPool_CheckTriggerEvent(igArenaMemoryPool *pool, int event, int address, int size) {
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
            if (g_igArenaMemoryPool_defaultMessageLevel < 4) {
                IG_REPORT_ALWAYS(NOTICE, ((const char *)"Arena trigger event(%s) address(0x%08x) size(0x%x) ord(%d) evt(%d) flags(0x%x).",
                                        g_arenaTriggerEventNames[event], address, size, g_arenaOperationOrdinal, eventCount, matched));
            }
        }
    }
}

static inline int isFreeChunk(TaggedBlockHeader *h) { if (h->big == 1) { return h->extraUsed; } return 0; }


/* dlmalloc's malloc_init_state: empties the bins, sets the tuning defaults and, when the pool was
 * given raw memory, makes all of it the top chunk. */
void igArenaMemoryPool_InitMallocState(igArenaMemoryPoolView *self) {
    ArenaState *state = self->_arenaState;
    unsigned long long size = self->_size;
    int i;
    int r;
    char *base;
    SystemAllocator_EnsureCreated();
    for (i = 1; i < 96; i++) {
        TaggedBlockHeader *bin = &state->bins[i].header;
        chunkLinks(bin)->forward = bin;
        chunkLinks(bin)->back = bin;
    }
    state->topPad = 0;
    state->mmapLimit = 0;
    state->mmapThreshold = 0x40000;
    state->trimThreshold = 0x40000;
    state->flags |= 1;
    state->maxFast = (75 < self->_smallestChunkSize ? self->_smallestChunkSize : 72) | (state->maxFast & 3);
    if (size != 0) {
        base = (char *)self->getRawMemoryForPool();
        if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && base == 0 && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool(E1): Raw memory size set, but no memory"));
        }
        if (((unsigned int)base & 7) != 4) {
            char *unaligned = base;
            base = (char *)((((unsigned int)base + 7) & ~7) + 4);
            size -= base - unaligned;
        }
        if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && size <= self->_smallestChunkSize && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool(E2): Raw memory pool size too small.  Must be bigger than %d bytes.", self->_smallestChunkSize));
        }
        state->top = (TaggedBlockHeader *)base;
        initChunkHeader(self, state->top, (unsigned int)-1, (int)size, 0);
        state->top->used = 1;
    } else {
        state->top = &state->bins[1].header;
    }
    state->pageSize = g_activeSystemAllocator->GetPageSize();
}


void igArenaMemoryPool_CheckChunk(igArenaMemoryPoolView *self, TaggedBlockHeader *h) {
    ArenaState *state;
    unsigned int size;
    int r;
    char *high;
    char *low;
    unsigned int total;
    state = self->_arenaState;
    size = h->size;
    if (h->big == 1) {
        size += h->sizeHigh << 19;
    }
    size = (size + 3) & ~3;
    total = size + (h->words + 1) * 4;
    high = self->getHighestAddress();
    low = self->getLowestAddress();
    if (isFreeChunk(h) == 0) {
        if (h != state->top) {
            if (state->flags & 1) {
                if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && (char *)h < low && self->_messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, self);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", h,"(E3) Below used address range", low));
                }
                if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && high < (char *)h + total && self->_messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, self);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", h,"(E4) Above used address range", state->top));
                }
            }
        } else {
            if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && total < ((self->_smallestChunkSize + 7) & ~7) && self->_messageLevel > 0) {
                Memory_PrintPoolStatistics(0, self);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", h,"(E5) Block size less than", (self->_smallestChunkSize + 7) & ~7));
            }
            if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && !h->used && self->_messageLevel > 0) {
                Memory_PrintPoolStatistics(0, self);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", h,"(E6) Corrupted header"));
            }
        }
    } else if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && isFreeChunk(h) != 0 && self->_messageLevel > 0) {
        Memory_PrintPoolStatistics(0, self);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", h,"(E10) Corrupted header"));
    }
}


/* dlmalloc's do_check_free_chunk: a free chunk is not in use, its footer repeats its size, its
 * neighbours are in use and its list links point back at it. */
void igArenaMemoryPool_CheckFreeChunk(igArenaMemoryPoolView *self, TaggedBlockHeader *h) {
    ArenaState *state;
    TaggedBlockHeader *next;
    unsigned int total;
    unsigned int size;
    int big;
    int r;
    state = self->_arenaState;
    total = chunkBytes(h);
    next = (TaggedBlockHeader *)((char *)h + total);
    igArenaMemoryPool_CheckChunk(self, h);
    size = h->size;
    big = h->big;
    if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0) {
        if (big == 1) {
            size += h->sizeHigh << 19;
        }
        size = (size + 3) & ~3;
        if (((TaggedBlockHeader *)((char *)h + (size + (h->words + 1) * 4)))->used && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", h,"(E11) This block should be marked as free but it's not."));
        }
    }
    if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && isFreeChunk(h) != 0 && self->_messageLevel > 0) {
        Memory_PrintPoolStatistics(0, self);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", h,"(E12) Corrupted header"));
    }
    if (total >= ((self->_smallestChunkSize + 7) & ~7)) {
        if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && (total & 7) != 0 && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", h,"(E13) Chunk size not aligned", total));
        }
        if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && ((int)chunkLinks(h) & 7) != 0 && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", h,"(E14) Misaligned, possibly corrupted header."));
        }
        if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && total != ((unsigned int *)next)[-1] && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", h,"(E15) Footer size doesn't match, possible corruption", total));
        }
        if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && !h->used && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", h,"(E16) Block may be corrupted - not consolidated."));
        }
        if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && next != state->top && !((TaggedBlockHeader *)((char *)next + chunkBytes(next)))->used && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", h,"(E17) Subsequent block may be corrupted - not consolidated."));
        }
        if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && (chunkLinks(h)->forward == 0 || chunkLinks(chunkLinks(h)->forward)->back != h) && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", h,"(E18) Corrupted free list forward link."));
        }
        if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && (chunkLinks(h)->back == 0 || chunkLinks(chunkLinks(h)->back)->forward != h) && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", h,"(E19) Corrupted free list back link."));
        }
    } else {
        if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && total != 4 && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", h,"(E20) Invalid marker size, possible corruption", total));
        }
    }
}


/* dlmalloc's do_check_inuse_chunk. Each failed check prints the pool statistics and reports a notice; answering
 * the notice with 2 silences that check for the rest of the run. */
void igArenaMemoryPool_CheckInUseChunk(igArenaMemoryPoolView *self, TaggedBlockHeader *h) {
    ArenaState *state;
    TaggedBlockHeader *next;
    TaggedBlockHeader *prev;
    int r;
    state = self->_arenaState;
    igArenaMemoryPool_CheckChunk(self, h);
    if (isFreeChunk(h) != 0) {
        return;
    }
    if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && !((TaggedBlockHeader *)((char *)h + chunkBytes(h)))->used && self->_messageLevel > 0) {
        Memory_PrintPoolStatistics(0, self);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", h,"(E21) This block should be marked as in use but it's not."));
    }
    next = (TaggedBlockHeader *)((char *)h + chunkBytes(h));
    if (!h->used) {
        prev = (TaggedBlockHeader *)((char *)h - ((int *)h)[-1]);
        if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && (TaggedBlockHeader *)((char *)prev + chunkBytes(prev)) != h && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", h,"(E22) Corrupted free list."));
        }
        igArenaMemoryPool_CheckFreeChunk(self, prev);
    }
    if (next == state->top) {
        if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && !next->used && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", h,"(E23) This block should be marked as in use but it's not."));
        }
        if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && chunkBytes(next) < ((self->_smallestChunkSize + 7) & ~7) && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", h,"(E24) Block size too small, possible corruption", chunkBytes(next)));
        }
    } else if (!((TaggedBlockHeader *)((char *)next + chunkBytes(next)))->used) {
        igArenaMemoryPool_CheckFreeChunk(self, next);
    }
}

static inline int isFreeChunk2(TaggedBlockHeader *h) { if (((TaggedBlockHeader *)h)->big == 1) { return h->extraUsed; } return 0; }


void igArenaMemoryPool_CheckBlock(igArenaMemoryPoolView *self, TaggedBlockHeader *h, int requested) {
    ArenaState *state;
    unsigned int size;
    int r;
    char *high;
    char *low;
    unsigned int total;
    state = self->_arenaState;
    size = h->size;
    if (h->big == 1) {
        size += h->sizeHigh << 19;
    }
    size = (size + 3) & ~3;
    total = size + (h->words + 1) * 4;
    high = self->getHighestAddress();
    low = self->getLowestAddress();
    if (isFreeChunk(h) == 0) {
        if (h != state->top) {
            if (state->flags & 1) {
                if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && (char *)h < low && self->_messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, self);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", h,"(E25) Below used address range", low));
                }
                if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && high < (char *)h + total && self->_messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, self);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", h,"(E26) Above used address range", high));
                }
            }
        } else {
            if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && total < ((self->_smallestChunkSize + 7) & ~7) && self->_messageLevel > 0) {
                Memory_PrintPoolStatistics(0, self);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", h,"(E27) Block size less than", (self->_smallestChunkSize + 7) & ~7));
            }
            if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && !h->used && self->_messageLevel > 0) {
                Memory_PrintPoolStatistics(0, self);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", h,"(E28) Corrupted header"));
            }
        }
    } else if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && isFreeChunk2(h) != 0 && self->_messageLevel > 0) {
        Memory_PrintPoolStatistics(0, self);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", h,"(E32) Corrupted header"));
    }
    if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && total < ((self->_smallestChunkSize + 7) & ~7) && self->_messageLevel > 0) {
        Memory_PrintPoolStatistics(0, self);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", h,"(E33) Block size too small - possible corruption", total));
    }
    if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && ((int)((char *)h + (h->big == 0 ? 4 : 12)) & 7) && self->_messageLevel > 0) {
        Memory_PrintPoolStatistics(0, self);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", h,"(E34) Block not aligned properly"));
    }
    if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && (int)(total - requested) < 0 && self->_messageLevel > 0) {
        Memory_PrintPoolStatistics(0, self);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", h,"(E35) Block size bad - possible corruption", total));
    }
    if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && (int)(total - (requested + ((self->_smallestChunkSize + 7) & ~7))) >= 0 && self->_messageLevel > 0) {
        Memory_PrintPoolStatistics(0, self);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s: 0x%x", h,"(E36) Block size bad - possible corruption", total));
    }
}


void igArenaMemoryPool_CheckInUseBlock(void *pool, unsigned char *chunk, int requested) {
    int messageLevel;
    int answer;

    igArenaMemoryPool_CheckBlock((igArenaMemoryPoolView *)pool, (TaggedBlockHeader *)chunk, requested);
    if (((igArenaMemoryPoolView *)pool)->_heapIntegrityCheckLevel > 0) {
        messageLevel = ((igArenaMemoryPoolView *)pool)->_messageLevel;
        if ((messageLevel > 0) && !(*chunk & 1) && (messageLevel > 0)) {
            Memory_PrintPoolStatistics(0, pool);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", chunk, "(E37) Corrupted header"));
        }
    }
}



/* dlmalloc's do_check_malloc_state: walks every fast bin and every bin, checking each chunk, that
 * it sits in the right bin, and that the bin map and the fast-chunk flag agree with what is there. */
void igArenaMemoryPool_CheckMallocState(igArenaMemoryPoolView *self) {
    unsigned int i;
    TaggedBlockHeader *p;
    TaggedBlockHeader *q;
    unsigned int idx;
    TaggedBlockHeader *b;
    unsigned int binbit;
    unsigned int size;
    unsigned int maxFastBin;
    ArenaState *state = self->_arenaState;
    int empty;
    int r;
    unsigned int total = 0;
    /* dlmalloc's two compile-time asserts, on the size type and on the alignment being a power of
     * two: neither can fail, but the integrity level they test is still read here. */
    if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && !(sizeof(unsigned int) <= sizeof(char *)) && self->_messageLevel > 0) {
        Memory_PrintPoolStatistics(0, self);
    }
    if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && !((8 & (8 - 1)) == 0) && self->_messageLevel > 0) {
        Memory_PrintPoolStatistics(0, self);
    }
    if (state->top == 0 || state->top == &state->bins[1].header) {
        return;
    }
    if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && (state->pageSize & (state->pageSize - 1)) != 0 && self->_messageLevel > 0) {
        Memory_PrintPoolStatistics(0, self);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: %s","(E38) Corrupted control structure - page size bad."));
    }
    if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && !((state->maxFast & ~3) <= (91 < self->_smallestChunkSize ? self->_smallestChunkSize : 88)) && self->_messageLevel > 0) {
        Memory_PrintPoolStatistics(0, self);
        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: %s","(E39) Corrupted control structure - bad _maxFastBinSize."));
    }
    maxFastBin = (state->maxFast >> 3) - 2;
    for (i = 0; i < 10; ++i) {
        p = state->fastBins[i];
        if (i > maxFastBin) {
            if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && p != 0 && self->_messageLevel > 0) {
                Memory_PrintPoolStatistics(0, self);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: %s","(E40) Corrupted control structure - all bins past _maxFastBinSize are not empty."));
            }
        }
        if (p != 0) {
            if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && !IS_ARENA_CHUNK(self, p) && self->_messageLevel > 0) {
                Memory_PrintPoolStatistics(0, self);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::%s - Possibly corrupt memory block at: 0x%x","igArenaDoCheckMallocState(E95)", p));
            }
        }
        while (p != 0) {
            TaggedBlockHeader *next;
            igArenaMemoryPool_CheckInUseChunk(self, p);
            total += chunkBytes(p);
            if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && (chunkBytes(p) >> 3) - 2 != i && self->_messageLevel > 0) {
                Memory_PrintPoolStatistics(0, self);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E41) Corrupted control structure - chunk doesn't belong in this bin."));
            }
            next = chunkLinks(p)->forward;
            if (next != 0) {
                if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && !IS_ARENA_CHUNK(self, next) && self->_messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, self);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E96) Corrupted free block link in block."));
                }
            }
            p = next;
        }
    }
    if (total != 0) {
        if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && !(state->maxFast & 2) && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: %s","(E42) Corrupted control structure - expected some fast chunks."));
        }
    } else if (!(state->maxFast & 2)) {
        if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && total != 0 && self->_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, self);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: %s","(E43) Corrupted control structure - not expecting any fast chunks."));
        }
    }
    for (i = 1; i < 96; ++i) {
        b = &state->bins[i].header;
        if (i >= 2) {
            binbit = state->binMap[i >> 5] & (1 << (i & 0x1f));
            empty = chunkLinks(b)->back == b;
            if (!binbit) {
                if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && !empty && self->_messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, self);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: %s","(E44) Corrupted control structure - bin should have been empty."));
                }
            } else if (!empty) {
                if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && !binbit && self->_messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, self);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: %s","(E45) Corrupted control structure - bin used bit should have been set."));
                }
            }
        }
        for (p = chunkLinks(b)->back; p != b; p = chunkLinks(p)->back) {
            igArenaMemoryPool_CheckFreeChunk(self, p);
            size = chunkBytes(p);
            total += size;
            if (i >= 2) {
                idx = size < 256 ? size >> 3 : largeBinIndex(size);
                if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && idx != i && self->_messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, self);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E46) Corrupted block or free block list - bin block wrong size."));
                }
                if (size >= 256) {
                    if (self->_heapIntegrityCheckLevel > 0 && self->_messageLevel > 0 && !(chunkLinks(p)->back == b || chunkBytes(chunkLinks(p)->back) >= chunkBytes(p)) && self->_messageLevel > 0) {
                        Memory_PrintPoolStatistics(0, self);
                        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E47) Corrupted block or free block list - bad links or block size."));
                    }
                }
            }
            for (q = (TaggedBlockHeader *)((char *)p + chunkBytes(p)); q != state->top && ((TaggedBlockHeader *)((char *)q + chunkBytes(q)))->used && chunkBytes(q) >= ((self->_smallestChunkSize + 7) & ~7); q = (TaggedBlockHeader *)((char *)q + chunkBytes(q))) {
                igArenaMemoryPool_CheckInUseChunk(self, q);
            }
        }
    }
    if (self->_heapIntegrityCheckLevel > 0) {
        igArenaMemoryPool_CheckChunk(self, state->top);
    }
}
