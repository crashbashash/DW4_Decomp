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
    named = g_objectSystem->metaEnumList != 0;
    messageLevel = named ? igMetaEnum_GetValueName(messageLevelText, 64, _messageLevel, (int)getMessageLevelMetaEnum()) : (char *)"";
    heapCheck = named ? igMetaEnum_GetValueName(heapCheckText, 64, _heapIntegrityCheckLevel, (int)getHeapIntegrityCheckLevelMetaEnum()) : (char *)"";
    flags = named ? igMetaEnum_GetNamesByMask(flagsText, 256, _poolOptionFlags, (int)getArenaMemoryPoolFlagsMetaEnum()) : (char *)"";
    igReport_Printf("    Pre size:                             %d\n    Raw size:                             %d\n    Raw address:                          0x%08x\n    Lowest address:                       0x%08x\n    Highest address:                      0x%08x\n    Arena count:                          %d\n    Arena count high:                     %d\n    Pool index:                           %d\n    Pool flags:                           %s\n    Check level:                          %s\n    Message Level:                        %s\n", getPreSize(), (int)getPoolSize(), getRawMemoryForPool(), getLowestAddress(), getHighestAddress(),
                 getArenaCount(), getArenaCountHigh(), getMemoryPoolIndex(), flags, heapCheck, messageLevel);
    igReport_Flush();
}

/* Add one memory-dump region per arena block (blocks holds start/end pairs), sorted into `list`. */
void igArenaMemoryPool::loadPoolMemoryMap(igPointerList *memoryMap)
{
    char annotation[140];
    igArenaState *arena = _arenaState;
    int i;
    const char *poolName;
    DumpRegion *entry;
    DumpRegion *created;
    int *block;

    if (isActive()) {
        i = 0;
        if (arena->blockCount) {
            while (i < arena->blockCount) {
                poolName = (const char *)Memory_GetPoolName((int)this);
                sprintf(annotation,"Pool %d of %d tot 0x%06x", i / 2 + 1, arena->blockCount / 2, (long long)(int)getPoolSize());
                created = DumpRegion_Allocate(sizeof(DumpRegion));
                if (created != 0) {
                    created = DumpRegion_Init(created);
                }
                entry = created;
                created->start = arena->blocks[i];
                block = i + arena->blocks;
                entry->size = block[1] - block[0];
                DumpRegion_SetAnnotation(entry, annotation);
                DumpRegion_SetPoolName(entry, poolName);
                List_InsertWords((::igDataList *)memoryMap, List_LowerBound((::igDataList *)memoryMap, &entry, (Cmp)DumpRegion_CompareStart), 1, &entry);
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
    int r;

    result = g_resultSuccess;
    if (arena->blockCount == 0) {
        return g_resultSuccess;
    }
    if (arena->blocks == 0 || arena->blockCapacity == 0) {
        if (_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::checkHeap(E69): No arena block list."));
        }
        result = g_resultFailure;
    }
    if (arena->blockCount < 0 || arena->blockCapacity < 0 || arena->blockCount > arena->blockCapacity) {
        if (_messageLevel >= 3) {
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::checkHeap(E70): Arena block list data corrupted."));
        }
        return g_resultFailure;
    }
    for (i = 0; i < arena->blockCount; i += 2) {
        int *p = &arena->blocks[i];
        if (checkArenaBlock(i, (char *)p[0], (char *)p[1]) == g_resultFailure) {
            result = g_resultFailure;
            break;
        }
    }
    return result;
}


igResult igArenaMemoryPool::checkArenaBlock(int index, char *start, char *end)
{
    char *hi = (char *)getHighestAddress();
    char *lo = (char *)getLowestAddress();
    /* Declared with the walk's other pointers, ahead of the flag: `n` and `ok` are the two values kept in
     * argument registers, and the later-numbered one, `ok`, takes a0. */
    igArenaChunk *n;
    unsigned int size = 0;
    int count = 0;
    bool ok = false;
    if (start < lo || hi < start) {
        if (_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::checkHeap(E71): At index %d, block (0x%x) is not in a valid range (0x%x-0x%x).", index, start, lo, hi));
        }
        return g_resultFailure;
    }
    if (end < lo || hi < end) {
        if (_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::checkHeap(E72): At index %d, block end (0x%x) is not in a valid range (0x%x-0x%x).", index, end, lo, hi));
        }
        return g_resultFailure;
    }
    if (end < start) {
        if (_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::checkHeap(E73): At index %d, the end block (0x%x) is less than the start block (0x%x).", index, end, start));
        }
        return g_resultFailure;
    }
    if (!((igArenaChunk *)start)->used) {
        if (_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::checkHeap(E74): Arena (0x%x) corrupted.  First block should have had previous in use bit set."));
        }
        return g_resultFailure;
    }
    while (start < end) {
        igArenaChunk *h = (igArenaChunk *)start;
        unsigned int sz = h->size;
        if (h->big == 1) {
            sz += h->sizeHigh << 19;
        }
        sz = (sz + 3) & ~3;
        size = sz + (h->words + 1) * 4;
        int min = _smallestChunkSize;
        n = (igArenaChunk *)(start + size);
        if (size < min) {
            if (end - start <= min) {
                ok = true;
                break;
            }
            unsigned int nsz;
            if (n->big == 0) {
                nsz = n->size;
            } else {
                nsz = n->size + (n->sizeHigh << 19);
            }
            if (nsz < min) {
                if (end - (char *)n <= min * 2) {
                    ok = true;
                    break;
                }
            }
            goto bad;
        }
        if ((char *)n > end || (char *)n < start) {
            goto bad;
        }
        start = (char *)n;
        count++;
    }
    if (start != end && !ok) {
bad:
        if (_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::checkHeap(E75): The block at 0x%x at block index %d chunk index %d has an invalid chunk size 0x%x.", start, index, count, size));
        }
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
    int r;
    state = _arenaState;
    pageMask = state->pageSize - 1;
    tries = 0;
    if (_poolPreSized == 1 && hasPoolOption(_poolOptionFlags, 0x40)) {
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !(_poolPreSized == 1) && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool(E102): Pre size value of %d bytes reached.  %d bytes already allocated.", _preSize, (unsigned int)_localNetAllocated));
        }
        _poolPreSized = 2;
    }
    for (;;) {
        oldTop = state->top;
        oldSize = chunkBytes(oldTop);
        if (oldTop == &state->bins[1].header) {
            oldSize = 0;
        } else if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !IS_ARENA_CHUNK(this, oldTop) && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::%s - Possibly corrupt memory block at: 0x%x","igArenaSystemMalloc (E66)", oldTop));
        }
        oldEnd = (char *)oldTop + oldSize;
        newEnd = (char *)(((unsigned int)oldTop + nb + ((_smallestChunkSize + 7) & ~7) + pageMask) & ~pageMask);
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
                if (_poolPreSized == 0 && hasPoolOption(_poolOptionFlags, 0x40)) {
                    if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !(_poolPreSized == 1) && _messageLevel > 0) {
                        Memory_PrintPoolStatistics(0, this);
                        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool(E105): Pre size value of %d bytes reached.  %d bytes already allocated.", _preSize, (unsigned int)_localNetAllocated));
                    }
                }
                _poolPreSized = 2;
            }
        }
        brk = (unsigned int)arenaAllocate(oldEnd, size);
        if (brk != (unsigned int)-1) {
            state->top = (igArenaChunk *)newTop;
            initChunkHeader(this, state->top, (unsigned int)-1, newEnd - newTop, 0);
            state->top->used = 1;
            arenaBlockManagement(oldEnd, size);
            initChunkHeader(this, oldTop, rb, nb, 0);
            oldTop->used = 1;
            if (_heapIntegrityCheckLevel > 0) {
                igArenaDoCheckMallocedChunk(oldTop, nb);
            }
            return chunkMemory(oldTop);
        }
        size = (nb + ((_smallestChunkSize + 7) & ~7) + 4 + pageMask) & ~pageMask;
        preSize = _preSize;
        if (preSize != 0) {
            if (size + _systemAllocated < preSize) {
                room = preSize - (int)_localNetAllocatedWithOverhead;
                size = (room + pageMask) & ~pageMask;
                _poolPreSized = 1;
            } else {
                if (_poolPreSized == 0 && hasPoolOption(_poolOptionFlags, 0x40)) {
                    if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !(_poolPreSized == 1) && _messageLevel > 0) {
                        Memory_PrintPoolStatistics(0, this);
                        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool(E106): Pre size value of %d bytes reached.  %d bytes already allocated.", _preSize, (unsigned int)_localNetAllocated));
                    }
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
            initChunkHeader(this, state->top, (unsigned int)-1, newEnd - newTop, 0);
            state->top->used = 1;
            arenaBlockManagement((char *)p, newEnd - (char *)p);
            initChunkHeader(this, p, rb, nb, 0);
            p->used = 1;
            if (_heapIntegrityCheckLevel > 0) {
                igArenaDoCheckMallocedChunk(p, nb);
            }
            if ((oldSize & 7) != 0) {
                oldSize &= ~7;
            }
            if (oldSize >= ((_smallestChunkSize + 7) & ~7) + 8) {
                unsigned int trimThreshold;
                unsigned int shortened = oldSize - 8;
                setChunkBytes(oldTop, shortened);
                initFencepost((igArenaChunk *)((char *)oldTop + (oldSize - 8)));
                ((igArenaChunk *)((char *)oldTop + (oldSize - 8)))->used = 1;
                initFencepost((igArenaChunk *)((char *)oldTop + (oldSize - 4)));
                ((igArenaChunk *)((char *)oldTop + (oldSize - 4)))->used = 1;
                trimThreshold = state->trimThreshold;
                state->trimThreshold = (unsigned int)-1;
                igArena_free(chunkMemory(oldTop));
                state->trimThreshold = trimThreshold;
            } else if (oldSize != 0) {
                initFencepost(oldTop);
                oldTop->used = 1;
                initFencepost(chunkAtOffset(oldTop, 4));
                chunkAtOffset(oldTop, 4)->used = 1;
            }
            return chunkMemory(p);
        }
        if (tries < 2) {
            tries++;
            if (trimAll(0)) {
                continue;
            }
            if (trimAll(1)) {
                continue;
            }
        }
        if (allocationFailure(rb, 3) != 0) {
            continue;
        }
        if (isAssertOnSystemMemoryExhausted()) {
            SystemMemoryStatistics stats;
            g_activeSystemAllocator->GetStatistics(&stats);
            Memory_PrintPoolStatistics(0, this);
            if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && _messageLevel > 0) {
                Memory_PrintPoolStatistics(0, this);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool(E103): %s memory exhausted.\nThis pool's (index %d) statistics:\n    Total allocated:                      %u\n    Total freed:                          %u\n    Net allocated:                        %u\n    Net allocated high:                   %u\n    Total allocated with overhead:        %u\n    Total freed with overhead:            %u\n    Net allocated with overhead:          %u\n    Net allocated high with overhead:     %u\n    Total allocation count:               %u\n    Total free count:                     %u\n    Net allocation count:                 %u\n    Net allocation count high:            %u\nThe system pool's statistics:\n    totalSystemMemorySize:                %d\n    allocationSpan:                       %d\n    maximumSpan:                          %d\n    allocatedAndInUse:                    %d\n    allocatedAndAvailable:                %d\n    freeFromTop:                          %d\n", _size != 0 ?"Raw" :"System", _poolIndex,
                                       (unsigned int)getLocalAllocated(), (unsigned int)getLocalFreed(), (unsigned int)getLocalNetAllocated(),
                                       (unsigned int)getLocalNetAllocatedHigh(), (unsigned int)getLocalAllocatedWithOverhead(),
                                       (unsigned int)getLocalFreedWithOverhead(), (unsigned int)getLocalNetAllocatedWithOverhead(),
                                       (unsigned int)getLocalNetAllocatedWithOverheadHigh(), (unsigned int)getLocalAllocationCount(),
                                       (unsigned int)getLocalFreeCount(), (unsigned int)getLocalNetAllocationCount(),
                                       (unsigned int)getLocalNetAllocationCountHigh(), stats.totalSystemMemorySize,
                                       stats.allocationSpan, stats.maximumSpan, stats.allocatedAndInUse,
                                       stats.allocatedAndAvailable, stats.freeFromTop));
            }
        }
        return 0;
    }
}

/* dlmalloc's sYSTRIm: gives the pages at the end of the top chunk back to the system, keeping `pad`
 * bytes and, unless forced, the pool's pre-size. */
int igArenaMemoryPool::igArenaSystemTrim(unsigned int pad, int evenPresized)
{
    igArenaState *state = _arenaState;
    unsigned int topSize;
    int extra;
    char *released;
    unsigned int pageSize = state->pageSize;
    if (state->top != &state->bins[1].header && _size == 0) {
        igArenaChunk *top = state->top;
        unsigned int payload = alignedPayloadSize(top);
        topSize = payload + (top->words + 1) * 4;
        extra = ((topSize - pad - ((_smallestChunkSize + 7) & ~7) + (pageSize - 1)) / pageSize - 1) * pageSize;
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
            state->sbrkedMem -= extra;
            initChunkHeader(this, state->top, (unsigned int)-1, topSize - extra, 0);
            state->top->used = 1;
            arenaBlockManagement(released, -extra);
            if (_heapIntegrityCheckLevel >= 2) {
                igArenaDoCheckMallocState();
            }
            return 1;
        }
    }
    return 0;
}


bool igArenaMemoryPool::trim(int pad)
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
        if (_messageLevel >= 3) {
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::trim(E76): Arena block list data corrupted."));
        }
        return false;
    }
    for (i = a->blockCount - 2; i >= 0; i -= 2) {
        if (trimArenaBlock(i, (char *)a->blocks[i], (char *)a->blocks[i + 1]) == g_resultSuccess) {
            if (i < a->blockCount - 2) {
                memcpy(a->blocks + i, a->blocks + (i + 2), (a->blockCount - (i + 2)) * 4);
            }
            trimmed = true;
            a->blocks[a->blockCount - 1] = 0;
            a->blocks[a->blockCount - 2] = 0;
            a->blockCount = a->blockCount - 2;
        }
    }
    igArenaSystemTrim(a->topPad, pad);
    return trimmed;
}


/* Walks one system block of the arena. When every chunk in it is free it unlinks them, moves the top
 * pointer off the block if it was there, and gives the block's pages back to the system. */
igResult igArenaMemoryPool::trimArenaBlock(int index, char *start, char *end)
{
    char *top = (char *)_arenaState->top;
    char *walk = start;
    char *hi = (char *)getHighestAddress();
    char *lo = (char *)getLowestAddress();
    igArenaChunk *n;
    unsigned int size = 0;
    int count = 0;
    int inUse = 0;
    bool ok = false;
    if (start < lo || hi < start) {
        if (_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::trimArenaBlock(E77): At index %d, block (0x%x) is not in a valid range (0x%x-0x%x).", index, start, lo, hi));
        }
        return g_resultFailure;
    }
    if (end < lo || hi < end) {
        if (_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::trimArenaBlock(E78): At index %d, block end (0x%x) is not in a valid range (0x%x-0x%x).", index, end, lo, hi));
        }
        return g_resultFailure;
    }
    if (end < start) {
        if (_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::trimArenaBlock(E79): At index %d, the end block (0x%x) is less than the start block (0x%x).", index, end, start));
        }
        return g_resultFailure;
    }
    if (!((igArenaChunk *)start)->used) {
        if (_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::trimArenaBlock(E80): Arena (0x%x) corrupted.  First block should have had previous in use bit set."));
        }
        return g_resultFailure;
    }
    /* A block that starts at the top chunk has nothing to walk: straight to the release. */
    if (start == top) {
        goto reset;
    }
    while (walk < end) {
        igArenaChunk *h = (igArenaChunk *)walk;
        unsigned int sz = h->size;
        if (h->big == 1) {
            sz += h->sizeHigh << 19;
        }
        sz = (sz + 3) & ~3;
        size = sz + (h->words + 1) * 4;
        n = (igArenaChunk *)(walk + size);
        if (walk == top) {
            walk = (char *)n;
            break;
        }
        int min = _smallestChunkSize;
        if (size < min) {
            if (end - walk <= min) {
                ok = true;
                break;
            }
            unsigned int nsz;
            if (n->big == 0) {
                nsz = n->size;
            } else {
                nsz = n->size + (n->sizeHigh << 19);
            }
            if (nsz < min) {
                if (end - (char *)n <= min * 2) {
                    ok = true;
                    break;
                }
            }
            goto bad;
        }
        if (n->used) {
            inUse++;
        }
        if ((char *)n > end || (char *)n < walk) {
            goto bad;
        }
        walk = (char *)n;
        count++;
    }
    if (walk != end && !ok) {
bad:
        if (_messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::trimArenaBlock(E81): The block at 0x%x at block index %d chunk index %d has an invalid chunk size 0x%x.  Arena start is 0x%x, end is 0x%x", walk, index, count, size, start, end));
        }
        return g_resultFailure;
    }
    if (inUse == 0) {
        {
            igResult removed = trimFreeBlockRange((unsigned int)start, (unsigned int)end);
        }
reset:
        if (top >= start && top < end) {
            igArenaState *state = _arenaState;
            state->top = &state->bins[1].header;
        }
        unsigned int pageMask = g_activeSystemAllocator->GetPageSize() - 1;
        start = (char *)((unsigned int)start & ~pageMask);
        end = (char *)(~pageMask & (unsigned int)(end + pageMask));
        arenaDeallocate(start, end - start);
        return g_resultSuccess;
    }
    return g_resultFailure;
}

igResult igArenaMemoryPool::trimFreeBlockRange(unsigned int start, unsigned int end)
{
    igArenaState *state;
    int i;
    char *head;
    unsigned int cur;
    int prev;
    state = _arenaState;
    head = (char *)&state->bins[1];
    for (i = 1; i < 96; i++, head += 20) {
        cur = NEXT(head);
        while (cur != (unsigned)head) {
            if (cur >= start && cur < end) {
                prev = PREV(cur);
                cur = NEXT(cur);
                NEXT(prev) = cur;
                PREV(cur) = prev;
            } else {
                cur = NEXT(cur);
            }
        }
    }
    cur = (unsigned int)state->lastRemainder;
    if (cur != 0 && cur >= start && cur < end) {
        state->lastRemainder = 0;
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
    int r;
    if (_heapIntegrityCheckLevel >= 3) {
        ArenaHeapCheck check(this);
    }
    state = _arenaState;
    attempt = 1;
    nb = 0;
    if (bytes >= (unsigned int)-32) {
        if (allocationFailure(bytes, attempt) == 0) {
            return 0;
        }
    } else {
        unsigned int smallest = _smallestChunkSize;
        nb = (bytes + headerBytesFor(bytes, (unsigned int)_poolIndex >> 1) + 7) & ~7;
        if (nb < smallest) {
            nb = smallest;
        }
    }
    for (;;) {
        if (hasPoolOption(_poolOptionFlags, 0x10)) {
            goto use_top;
        }
        if (!(state->maxFast & 1)) {
            if (state->maxFast == 0) {
                consolidate();
            }
            goto use_top;
        }
        if (nb <= state->maxFast) {
            fb = &state->fastBins[(nb >> 3) - 2];
            if ((victim = *fb) != 0) {
                *fb = chunkLinks(victim)->forward;
                setChunkPayload(victim, bytes, nb);
                if (_heapIntegrityCheckLevel > 0) {
                    igArenaDoCheckRemallocedChunk(victim, nb);
                }
                return chunkMemory(victim);
            }
        }
        if (nb < 256) {
            idx = nb >> 3;
            bin = &state->bins[idx].header;
            if ((victim = chunkLinks(bin)->back) != bin) {
                setChunkPayload(victim, bytes, nb);
                igArenaChunk *previous = chunkLinks(victim)->back;
                ((igArenaChunk *)((char *)victim + nb))->used = 1;
                chunkLinks(bin)->back = previous;
                chunkLinks(previous)->forward = bin;
                if (_heapIntegrityCheckLevel > 0) {
                    igArenaDoCheckMallocedChunk(victim, nb);
                }
                return chunkMemory(victim);
            }
        } else {
            idx = largeBinIndex(nb);
            if (state->maxFast & 2) {
                consolidate();
            }
        }
        while ((victim = chunkLinks(&state->bins[1].header)->back) != &state->bins[1].header) {
            igArenaChunk *previous = chunkLinks(victim)->back;
            size = chunkBytes(victim);
            if (nb < 256 && previous == &state->bins[1].header && victim == state->lastRemainder && size > nb + ((_smallestChunkSize + 7) & ~7)) {
                remainderSize = size - nb;
                remainder = (igArenaChunk *)((char *)victim + nb);
                initChunkHeader(this, victim, bytes, nb, 0);
                victim->used = 1;
                initChunkHeader(this, remainder, (unsigned int)-1, remainderSize, 0);
                remainder->used = 1;
                *(unsigned int *)((char *)remainder + chunkBytes(remainder) - 4) = remainderSize;
                chunkLinks(&state->bins[1].header)->back = remainder;
                chunkLinks(&state->bins[1].header)->forward = remainder;
                state->lastRemainder = remainder;
                chunkLinks(remainder)->back = &state->bins[1].header;
                chunkLinks(remainder)->forward = &state->bins[1].header;
                if (_heapIntegrityCheckLevel > 0) {
                    igArenaDoCheckMallocedChunk(victim, nb);
                }
                return chunkMemory(victim);
            }
            chunkLinks(&state->bins[1].header)->back = previous;
            chunkLinks(previous)->forward = &state->bins[1].header;
            if (size == nb) {
                ((igArenaChunk *)((char *)victim + size))->used = 1;
                setChunkPayload(victim, bytes, size);
                if (_heapIntegrityCheckLevel > 0) {
                    igArenaDoCheckMallocedChunk(victim, nb);
                }
                return chunkMemory(victim);
            }
            if (size < 256) {
                victimIndex = size >> 3;
                bck = &state->bins[victimIndex].header;
                fwd = chunkLinks(bck)->forward;
            } else {
                victimIndex = largeBinIndex(size);
                bck = &state->bins[victimIndex].header;
                fwd = chunkLinks(bck)->forward;
                if (fwd != bck) {
                    if (size < chunkBytes(chunkLinks(bck)->back)) {
                        fwd = bck;
                        bck = chunkLinks(bck)->back;
                    } else if (size >= 256) {
                        size |= 1;
                        while (size < chunkBytes(fwd)) {
                            fwd = chunkLinks(fwd)->forward;
                        }
                        bck = chunkLinks(fwd)->back;
                    }
                }
            }
            state->binMap[victimIndex >> 5] |= 1 << (victimIndex & 31);
            chunkLinks(victim)->back = bck;
            chunkLinks(victim)->forward = fwd;
            chunkLinks(fwd)->back = victim;
            chunkLinks(bck)->forward = victim;
        }
        if (nb >= 256) {
            bin = &state->bins[idx].header;
            for (victim = chunkLinks(bin)->back; victim != bin; victim = chunkLinks(victim)->back) {
                size = chunkBytes(victim);
                if (size >= nb) {
                    remainderSize = size - nb;
                    unlinkChunk(victim);
                    if (remainderSize < ((_smallestChunkSize + 7) & ~7)) {
                        ((igArenaChunk *)((char *)victim + size))->used = 1;
                        setChunkPayload(victim, bytes, size);
                        if (_heapIntegrityCheckLevel > 0) {
                            igArenaDoCheckMallocedChunk(victim, size);
                        }
                        return chunkMemory(victim);
                    } else {
                        remainder = (igArenaChunk *)((char *)victim + nb);
                        initChunkHeader(this, victim, bytes, nb, 0);
                        victim->used = 1;
                        initChunkHeader(this, remainder, (unsigned int)-1, remainderSize, 0);
                        remainder->used = 1;
                        *(unsigned int *)((char *)remainder + chunkBytes(remainder) - 4) = remainderSize;
                        chunkLinks(&state->bins[1].header)->back = remainder;
                        chunkLinks(&state->bins[1].header)->forward = remainder;
                        chunkLinks(remainder)->back = &state->bins[1].header;
                        chunkLinks(remainder)->forward = &state->bins[1].header;
                        if (_heapIntegrityCheckLevel > 0) {
                            igArenaDoCheckMallocedChunk(victim, nb);
                        }
                        return chunkMemory(victim);
                    }
                }
            }
        }
        ++idx;
        bin = &state->bins[idx].header;
        block = idx >> 5;
        map = state->binMap[block];
        bit = 1 << (idx & 31);
        for (;;) {
            if (bit > map || bit == 0) {
                do {
                    if (++block >= 3) {
                        goto use_top;
                    }
                } while ((map = state->binMap[block]) == 0);
                bin = &state->bins[block << 5].header;
                bit = 1;
            }
            while ((bit & map) == 0) {
                bin = nextBin(bin);
                bit <<= 1;
                if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !(bit != 0) && _messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, this);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: %s","(E59) Corrupted control structure."));
                }
            }
            victim = chunkLinks(bin)->back;
            if (victim == bin) {
                state->binMap[block] = map &= ~bit;
                bin = nextBin(bin);
                bit <<= 1;
            } else {
                size = chunkBytes(victim);
                if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !(size >= nb) && _messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, this);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", victim,"(E60) Corrupted block header."));
                }
                remainderSize = size - nb;
                bck = chunkLinks(victim)->back;
                chunkLinks(bin)->back = bck;
                chunkLinks(bck)->forward = bin;
                if (remainderSize < ((_smallestChunkSize + 7) & ~7)) {
                    ((igArenaChunk *)((char *)victim + size))->used = 1;
                    setChunkPayload(victim, bytes, size);
                    if (_heapIntegrityCheckLevel > 0) {
                        igArenaDoCheckMallocedChunk(victim, size);
                    }
                    return chunkMemory(victim);
                } else {
                    remainder = (igArenaChunk *)((char *)victim + nb);
                    initChunkHeader(this, victim, bytes, nb, 0);
                    victim->used = 1;
                    initChunkHeader(this, remainder, (unsigned int)-1, remainderSize, 0);
                    remainder->used = 1;
                    *(unsigned int *)((char *)remainder + chunkBytes(remainder) - 4) = remainderSize;
                    chunkLinks(&state->bins[1].header)->back = remainder;
                    chunkLinks(&state->bins[1].header)->forward = remainder;
                    chunkLinks(remainder)->back = &state->bins[1].header;
                    chunkLinks(remainder)->forward = &state->bins[1].header;
                    if (nb < 256) {
                        state->lastRemainder = remainder;
                    }
                    if (_heapIntegrityCheckLevel > 0) {
                        igArenaDoCheckMallocedChunk(victim, nb);
                    }
                    return chunkMemory(victim);
                }
            }
        }
    use_top:
        victim = state->top;
        size = chunkBytes(victim);
        if (size >= nb + ((_smallestChunkSize + 7) & ~7)) {
            if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !IS_ARENA_CHUNK(this, state->top) && _messageLevel > 0) {
                Memory_PrintPoolStatistics(0, this);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::%s - Possibly corrupt memory block at: 0x%x","igArena_malloc (E67)", state->top));
            }
            remainderSize = size - nb;
            remainder = (igArenaChunk *)((char *)victim + nb);
            state->top = remainder;
            initChunkHeader(this, victim, bytes, nb, 0);
            victim->used = 1;
            initChunkHeader(this, remainder, (unsigned int)-1, remainderSize, 0);
            remainder->used = 1;
            if (_heapIntegrityCheckLevel > 0) {
                igArenaDoCheckMallocedChunk(victim, nb);
            }
            return chunkMemory(victim);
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
void igArenaMemoryPool::igArena_free(char *mem)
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
    if (_heapIntegrityCheckLevel >= 3) {
        ArenaHeapCheck check(this);
    }
    state = _arenaState;
    if (mem != 0) {
        p = (igArenaChunk *)(mem - 4);
        if (((TaggedTailByte *)(mem - 1))->extended == 1) {
            p = (igArenaChunk *)(mem - 12);
        }
        {
            unsigned int payload = alignedPayloadSize(p);
            size = payload + (p->words + 1) * 4;
        }
        if (_heapIntegrityCheckLevel > 0) {
            igArenaDoCheckInUseChunk(p);
        }
        if (size <= state->maxFast) {
            state->maxFast |= 3;
            fb = &state->fastBins[(size >> 3) - 2];
            setForwardLink(p, *fb);
            *fb = p;
        } else if (!chunkIsMapped(p)) {
            state->maxFast |= 1;
            nextchunk = (igArenaChunk *)((char *)p + size);
            {
                unsigned int payload = alignedPayloadSize(nextchunk);
                nextsize = payload + (nextchunk->words + 1) * 4;
            }
            if (!p->used) {
                prevsize = ((unsigned int *)p)[-1];
                size += prevsize;
                p = (igArenaChunk *)((char *)p - prevsize);
                unlinkChunk(p);
            }
            if (nextchunk != state->top) {
                nextinuse = ((igArenaChunk *)((char *)nextchunk + nextsize))->used;
                nextchunk->used = 0;
                if (!nextinuse) {
                    unlinkChunk(nextchunk);
                    size += nextsize;
                }
                initChunkHeader(this, p, (unsigned int)-1, size, 0);
                p->used = 1;
                {
                    unsigned int payload = alignedPayloadSize(p);
                    *(unsigned int *)((char *)p + (payload + (p->words + 1) * 4) - 4) = size;
                }
                bck = &state->bins[1].header;
                fwd = chunkLinks(bck)->forward;
                chunkLinks(p)->back = bck;
                chunkLinks(p)->forward = fwd;
                chunkLinks(bck)->forward = p;
                chunkLinks(fwd)->back = p;
                if (_heapIntegrityCheckLevel > 0) {
                    igArenaDoCheckFreeChunk(p);
                }
            } else {
                size += nextsize;
                initChunkHeader(this, p, (unsigned int)-1, size, 0);
                p->used = 1;
                state->top = p;
                if (_heapIntegrityCheckLevel > 0) {
                    igArenaDoCheckChunk(p);
                }
            }
            if (size >= 0x20000) {
                if (state->maxFast & 2) {
                    consolidate();
                }
                {
                    igArenaChunk *top = state->top;
                    unsigned int payload = alignedPayloadSize(top);
                    if (payload + (top->words + 1) * 4 >= state->trimThreshold) {
                        igArenaSystemTrim(state->topPad, 0);
                    }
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
    if (_heapIntegrityCheckLevel >= 3) {
        ArenaHeapCheck check(this);
    }
    state = _arenaState;
    if (state->maxFast != 0) {
        state->maxFast &= ~2;
        unsortedBin = &state->bins[1].header;
        maxfb = &state->fastBins[(state->maxFast >> 3) - 2];
        fb = &state->fastBins[0];
        do {
            if ((p = *fb) != 0) {
                *fb = 0;
                do {
                    if (_heapIntegrityCheckLevel > 0) {
                        igArenaDoCheckInUseChunk(p);
                    }
                    nextp = chunkLinks(p)->forward;
                    {
                        unsigned int payload = alignedPayloadSize(p);
                        size = payload + (p->words + 1) * 4;
                    }
                    nextchunk = (igArenaChunk *)((char *)p + size);
                    {
                        unsigned int payload = alignedPayloadSize(nextchunk);
                        nextsize = payload + (nextchunk->words + 1) * 4;
                    }
                    if (!p->used) {
                        prevsize = ((unsigned int *)p)[-1];
                        size += prevsize;
                        p = (igArenaChunk *)((char *)p - prevsize);
                        unlinkChunk(p);
                    }
                    if (nextchunk != state->top) {
                        nextinuse = ((igArenaChunk *)((char *)nextchunk + nextsize))->used;
                        nextchunk->used = 0;
                        if (!nextinuse) {
                            size += nextsize;
                            unlinkChunk(nextchunk);
                        }
                        firstUnsorted = chunkLinks(unsortedBin)->forward;
                        chunkLinks(unsortedBin)->forward = p;
                        chunkLinks(firstUnsorted)->back = p;
                        setChunkBytes(p, size);
                        p->used = 1;
                        chunkLinks(p)->back = unsortedBin;
                        chunkLinks(p)->forward = firstUnsorted;
                        {
                            unsigned int payload = alignedPayloadSize(p);
                            *(unsigned int *)((char *)p + (payload + (p->words + 1) * 4) - 4) = size;
                        }
                    } else {
                        size += nextsize;
                        setChunkBytes(p, size);
                        p->used = 1;
                        state->top = p;
                    }
                } while ((p = nextp) != 0);
            }
        } while (fb++ != maxfb);
    } else {
        igArenaInitState();
        if (_heapIntegrityCheckLevel >= 2) {
            igArenaDoCheckMallocState();
        }
    }
}


/* dlmalloc's rEALLOc, with the header's size taken into account: a request that moves the chunk
 * between the 4-byte and the 12-byte header keeps the larger header when the chunk already has it,
 * and otherwise moves the payload to its new offset. The chunk is resized in place when it is big
 * enough or can grow into the top or a free neighbour; otherwise a new chunk is allocated, the
 * payload copied and the old chunk freed. A system-mapped chunk cannot be resized. */
void *igArenaMemoryPool::igArena_realloc(char *oldmem, unsigned int bytes)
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
    int r;
    if (_heapIntegrityCheckLevel >= 3) {
        ArenaHeapCheck check(this);
    }
    state = _arenaState;
    nb = 0;
    keepHeader = false;
    if (oldmem == 0) {
        return igArena_malloc(bytes);
    }
    if (bytes >= (unsigned int)-32) {
        if (allocationFailure(bytes, 1) == 0) {
            return 0;
        }
    } else {
        unsigned int smallest = _smallestChunkSize;
        nb = (bytes + headerBytesFor(bytes, (unsigned int)_poolIndex >> 1) + 7) & ~7;
        if (nb < smallest) {
            nb = smallest;
        }
    }
    for (;;) {
        oldp = (igArenaChunk *)(oldmem - 4);
        if (((TaggedTailByte *)(oldmem - 1))->extended == 1) {
            oldp = (igArenaChunk *)(oldmem - 12);
        }
        oldsize = chunkBytes(oldp);
        oldHeader = oldp->big == 0 ? 4 : 12;
        prevInUse = chunkUsedBit(oldp);
        newHeader = headerBytesFor(bytes, (unsigned int)_poolIndex >> 1);
        if (newHeader < oldHeader) {
            keepHeader = true;
            nb += oldHeader - newHeader;
            newHeader = oldHeader;
        }
        if (_heapIntegrityCheckLevel > 0) {
            igArenaDoCheckInUseChunk(oldp);
        }
        if (!chunkIsMapped(oldp)) {
            if (oldsize >= nb) {
                if (oldsize - nb < ((_smallestChunkSize + 7) & ~7)) {
                    if (newHeader != oldHeader) {
                        memmove((char *)oldp + newHeader, (char *)oldp + oldHeader, bytes);
                        initChunkHeader(this, oldp, bytes, oldsize, 0);
                        oldp->used = prevInUse;
                        return chunkMemory(oldp);
                    }
                    setChunkPayload(oldp, bytes, oldsize);
                    return chunkMemory(oldp);
                }
                newp = oldp;
                newsize = oldsize;
            } else {
                next = (igArenaChunk *)((char *)oldp + oldsize);
                if (next == state->top && (newsize = oldsize + chunkBytes(next)) >= nb + ((_smallestChunkSize + 7) & ~7)) {
                    if (newHeader != oldHeader) {
                        memmove((char *)oldp + newHeader, (char *)oldp + oldHeader, payloadSize(oldp));
                    }
                    initChunkHeader(this, oldp, bytes, nb, 0);
                    oldp->used = prevInUse;
                    state->top = (igArenaChunk *)((char *)oldp + nb);
                    initChunkHeader(this, state->top, (unsigned int)-1, newsize - nb, 0);
                    state->top->used = 1;
                    return chunkMemory(oldp);
                } else if (next != state->top && !((igArenaChunk *)((char *)next + chunkBytes(next)))->used && (newsize = oldsize + chunkBytes(next)) >= nb) {
                    newp = oldp;
                    unlinkChunk(next);
                } else {
                    newmem = (char *)igArena_malloc(bytes);
                    if (newmem == 0) {
                        return 0;
                    }
                    newp = (igArenaChunk *)(newmem - 4);
                    if (((TaggedTailByte *)(newmem - 1))->extended == 1) {
                        newp = (igArenaChunk *)(newmem - 12);
                    }
                    newsize = chunkBytes(newp);
                    prevInUse = chunkUsedBit(oldp);
                    if (newp == next) {
                        if (_heapIntegrityCheckLevel >= 3) {
                            igArenaDoCheckMallocState();
                        }
                        newsize += oldsize;
                        newp = oldp;
                    } else {
                        copysize = oldsize - 4;
                        s = (unsigned int *)oldmem;
                        d = (unsigned int *)newmem;
                        ncopies = copysize / 4;
                        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !(ncopies >= 3) && _messageLevel > 0) {
                            Memory_PrintPoolStatistics(0, this);
                            IG_REPORT_ALWAYS(NOTICE, ("ncopies >= 3"));
                        }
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
                        if (_heapIntegrityCheckLevel > 0) {
                            igArenaDoCheckInUseChunk(newp);
                        }
                        return chunkMemory(newp);
                    }
                }
            }
            if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !(newsize >= nb) && _messageLevel > 0) {
                Memory_PrintPoolStatistics(0, this);
                IG_REPORT_ALWAYS(NOTICE, ("(igUnsignedInt)(newsize) >= (igUnsignedInt)(nb)"));
            }
            remainderSize = newsize - nb;
            if (remainderSize == 0) {
                if (newHeader != oldHeader) {
                    memmove((char *)newp + newHeader, (char *)newp + oldHeader, bytes);
                }
                setChunkPayload(newp, bytes, nb);
                ((igArenaChunk *)((char *)newp + chunkBytes(newp)))->used = 1;
                ((igArenaChunk *)((char *)newp + nb))->used = 1;
            } else if (remainderSize < ((_smallestChunkSize + 7) & ~7)) {
                if (newHeader != oldHeader) {
                    memmove((char *)newp + newHeader, (char *)newp + oldHeader, bytes);
                }
                initChunkHeader(this, newp, bytes, newsize, 0);
                newp->used = prevInUse;
                ((igArenaChunk *)((char *)newp + chunkBytes(newp)))->used = 1;
                if (_heapIntegrityCheckLevel > 0) {
                    igArenaDoCheckInUseChunk(newp);
                }
                return chunkMemory(newp);
            } else {
                if (keepHeader) {
                    setChunkPayload(newp, bytes, nb);
                } else {
                    if (newHeader != oldHeader) {
                        memmove((char *)newp + newHeader, (char *)newp + oldHeader, bytes);
                    }
                    initChunkHeader(this, newp, bytes, nb, 0);
                    newp->used = prevInUse;
                }
                remainder = (igArenaChunk *)((char *)newp + nb);
                initChunkHeader(this, remainder, (unsigned int)-1, remainderSize, 0);
                remainder->used = 1;
                ((igArenaChunk *)((char *)remainder + remainderSize))->used = 1;
                igArena_free(chunkMemory(remainder));
            }
            if (_heapIntegrityCheckLevel > 0) {
                igArenaDoCheckInUseChunk(newp);
            }
            return chunkMemory(newp);
        }
        if (_heapIntegrityCheckLevel >= 2) {
            igArenaDoCheckMallocState();
        }
        if (allocationFailure(bytes, 3) == 0) {
            if (isAssertOnSystemMemoryExhausted()) {
                SystemMemoryStatistics stats;
                g_activeSystemAllocator->GetStatistics(&stats);
                if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && _messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, this);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool(E104): %s memory exhausted.\nThis pool's (index %d) statistics:\n    Total allocated:                      %u\n    Total freed:                          %u\n    Net allocated:                        %u\n    Net allocated high:                   %u\n    Total allocated with overhead:        %u\n    Total freed with overhead:            %u\n    Net allocated with overhead:          %u\n    Net allocated high with overhead:     %u\n    Total allocation count:               %u\n    Total free count:                     %u\n    Net allocation count:                 %u\n    Net allocation count high:            %u\nThe system pool's statistics:\n    totalSystemMemorySize:                %d\n    allocationSpan:                       %d\n    maximumSpan:                          %d\n    allocatedAndInUse:                    %d\n    allocatedAndAvailable:                %d\n    freeFromTop:                          %d\n", _size != 0 ?"Raw" :"System", _poolIndex,
                                           (unsigned int)getLocalAllocated(), (unsigned int)getLocalFreed(),
                                           (unsigned int)getLocalNetAllocated(), (unsigned int)getLocalNetAllocatedHigh(),
                                           (unsigned int)getLocalAllocatedWithOverhead(), (unsigned int)getLocalFreedWithOverhead(),
                                           (unsigned int)getLocalNetAllocatedWithOverhead(), (unsigned int)getLocalNetAllocatedWithOverheadHigh(),
                                           (unsigned int)getLocalAllocationCount(), (unsigned int)getLocalFreeCount(),
                                           (unsigned int)getLocalNetAllocationCount(), (unsigned int)getLocalNetAllocationCountHigh(),
                                           stats.totalSystemMemorySize, stats.allocationSpan, stats.maximumSpan,
                                           stats.allocatedAndInUse, stats.allocatedAndAvailable, stats.freeFromTop));
                }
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
    int r;
    if (_heapIntegrityCheckLevel >= 3) {
        ArenaHeapCheck check(this);
    }
    nb = 0;
    if (alignment <= 8) {
        return igArena_malloc(bytes);
    }
    if (alignment < ((_smallestChunkSize + 7) & ~7)) {
        alignment = (_smallestChunkSize + 7) & ~7;
    }
    if ((alignment & (alignment - 1)) != 0) {
        unsigned int a = 16;
        while (a < alignment) {
            a <<= 1;
        }
        alignment = a;
    }
    if (bytes >= (unsigned int)-32) {
        if (allocationFailure(bytes, 1) == 0) {
            return 0;
        }
    } else {
        nb = (bytes + headerBytesFor(bytes, (unsigned int)_poolIndex >> 1) + 7) & ~7;
        if (nb < _smallestChunkSize) {
            nb = _smallestChunkSize;
        }
    }
    m = (char *)igArena_malloc(nb + alignment + ((_smallestChunkSize + 7) & ~7));
    if (m == 0) {
        return 0;
    }
    p = (igArenaChunk *)(m - 4);
    if (((TaggedTailByte *)(m - 1))->extended == 1) {
        p = (igArenaChunk *)(m - 12);
    }
    size = chunkBytes(p);
    if ((unsigned int)m % alignment != 0) {
        brk = (char *)(((unsigned int)m + alignment - 1) & -(int)alignment) - headerBytesFor(bytes, (unsigned int)_poolIndex >> 1);
        if ((unsigned int)(brk - (char *)p) < ((_smallestChunkSize + 7) & ~7)) {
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
        if (chunkIsMapped(p)) {
            ((unsigned int *)newp)[-1] = leadsize + ((unsigned int *)p)[-1];
            initChunkHeader(this, newp, (unsigned int)-1, newsize, 1);
            newp->used = 0;
            return chunkMemory(newp);
        }
        initChunkHeader(this, newp, bytes, newsize, 0);
        newp->used = 1;
        remainder->used = 1;
        if (remainderSize != 0) {
            initChunkHeader(this, remainder, (unsigned int)-1, remainderSize, 0);
            remainder->used = 1;
            ((igArenaChunk *)((char *)remainder + remainderSize))->used = 1;
        }
        {
            int used = chunkUsedBit(p);
            initChunkHeader(this, p, (unsigned int)-1, leadsize, 0);
            p->used = used;
        }
        igArena_free(chunkMemory(p));
        if (remainderSize != 0) {
            igArena_free(chunkMemory(remainder));
        } else {
            igReport_Printf("remainder was empty.\n");
            igReport_Flush();
        }
        p = newp;
        if (_heapIntegrityCheckLevel > 0 && _messageLevel > 0 && !(newsize >= nb && (unsigned int)chunkMemory(p) % alignment == 0) && _messageLevel > 0) {
            Memory_PrintPoolStatistics(0, this);
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", p,"(E64) Corrupted block."));
        }
    } else if (!chunkIsMapped(p)) {
        if (size >= nb + _smallestChunkSize) {
            remainder = (igArenaChunk *)((char *)p + nb);
            remainderSize = size - nb;
            initChunkHeader(this, remainder, (unsigned int)-1, remainderSize, 0);
            remainder->used = 1;
            newsize = size - remainderSize;
            setChunkPayload(p, bytes, newsize);
            igArena_free(chunkMemory(remainder));
        } else {
            setChunkPayload(p, bytes, size);
        }
    }
    if (_heapIntegrityCheckLevel > 0) {
        igArenaDoCheckInUseChunk(p);
    }
    return chunkMemory(p);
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
        if (this == g_objectSystem->bootstrapPool && (flags & kSentinels) != (_poolOptionFlags & kSentinels)) {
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
        trim(1);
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
        _arenaState->rawMemory = (int)rawMemory;
        unsigned long long usable = bytes & 0xFFFFFFFFFFFFFFFCULL;
        _size = usable;
        _isAlchemyMemory = isAlchemyMemory;
        _arenaState->sbrkedMem = (int)usable;
        _arenaState->maxSbrkedMem = (int)usable;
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

/* The comparison is written `maxSize <= size`, not `size >= maxSize`, and the store is repeated in both
 * arms. */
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

/* Setter for the pool's _alignment (a 16-bit field at +172). It reports through a status word,
 * always the "succeeded" one. */
/* Status word reported on success; array form keeps the load absolute (lui/lw). */
igResult igArenaMemoryPool::setAlignment(unsigned short bytes)
{
    _alignment = bytes;
    return g_resultSuccess;
}

unsigned short igArenaMemoryPool::getAlignment() const
{
    return _alignment;
}

/* Setter for the pool's _elementSize (+144). It reports through a status word, always the
 * "succeeded" one. */
/* Status word reported on success; array form keeps the load absolute (lui/lw). */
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
        arenaCount = (int) (blockCount + 1) >> 1;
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
        if ((unsigned)(total + (int)_localNetAllocated) <= _maxSize) {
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
                array[0] = (char *)h + (h->big == 0 ? 4 : 12);
                cursor += chunkBytes(h);
                if (guard != 0) {
                    ((unsigned *)array[0])[1] = 0xAAAAAAAF;
                    ((unsigned *)array[0])[0] = 8;
                    array[0] = (char *)array[0] + 8;
                    *(unsigned *)((char *)h + signedChunkBytes(h) - 4) = 0xBBBBBBBF;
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
                    array[i] = (char *)h + (h->big == 0 ? 4 : 12);
                    cursor += chunkBytes(h);
                    if (guard != 0) {
                        ((unsigned *)array[i])[1] = 0xAAAAAAAF;
                        ((unsigned *)array[i])[0] = 8;
                        array[i] = (char *)array[i] + 8;
                        *(unsigned *)((char *)h + signedChunkBytes(h) - 4) = 0xBBBBBBBF;
                        cursor += guard;
                    }
                }
            }
            break;
        }
        if (allocationFailure(total, 1) == 0) {
            if (isAssertOnMaxSizeReached()) {
                if (_heapIntegrityCheckLevel > 0) {
                    if (_messageLevel > 0) {
                        if ((unsigned)(total + (int)_localNetAllocated) > _maxSize && _messageLevel > 0) {
                            Memory_PrintPoolStatistics(0, this);
                            IG_REPORT_ALWAYS(NOTICE, ((const char *)"igArenaMemoryPool(E98): Maximum memory size limit of %d bytes reached.  %d bytes already allocated.", (unsigned)_maxSize, (int)_localNetAllocated));
                        }
                    }
                }
            } else if (_messageLevel >= 3) {
     IG_REPORT_ALWAYS(NOTICE, ((const char *)"igMallocMemoryPool[%d](E100) - refused request of %d bytes\nPool has already allocated %u bytes of maximum %u bytes\n", _poolIndex, size, (int)_localNetAllocated, (int)_maxSize));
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
}
}

static inline char *blockHeader(char *p) {
    char *h = p - sizeof(int);
    if (((TaggedTailByte *)(p - 1))->extended == 1) h = p - 12;
    return h;
}

static inline char *padRecord(char *h) {
    if (((igArenaChunk *)h)->relocated) return h - 10;
    return h - 8;
}

namespace Gap {
namespace Core {

void igArenaMemoryPool::gangFree(unsigned int n, void **array)
{
    char *record = padRecord(blockHeader((char *)*array));
    _localFreeCount += *(unsigned short *)(record + 2);
    _localNetAllocationCount -= n;
    free((char *)((int)record - 4) - 4);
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
        if ((unsigned)(size + (int)_localNetAllocated) <= _maxSize) {
            igArenaChunk *h;
            unsigned total = size + guard;
            h = (igArenaChunk *)g_activeSystemAllocator->Allocate(guard + (size + 12));
            if (h != 0) {
                initBlockHeader(this, h, total, 0, false, true);
                if (_size == 0 && _updateStatistics != 0) {
                    updateUserStatistics(size, chunkBytes(h), 1);
                }
                result = (char *)h + (h->big == 0 ? 4 : 12);
                if (isFillMemory()) {
                    memset(result, 0xCD, chunkBytes(h) - (h->big == 0 ? 4 : 12) - guard);
                } else if (isZeroMemory()) {
                    memset(result, 0, chunkBytes(h) - (h->big == 0 ? 4 : 12) - guard);
                }
                if (guard != 0) {
                    ((unsigned *)result)[1] = 0xAAAAAAAF;
                    ((unsigned *)result)[0] = 8;
                    result += 8;
                    *(unsigned *)((char *)h + signedChunkBytes(h) - 4) = 0xBBBBBBBF;
                }
            } else if (_messageLevel >= 3) {
     IG_REPORT_ALWAYS(NOTICE, ((const char *)"igArenaMemoryPool[%d](E82) - malloc failed on request of %d bytes\n", _poolIndex, size));
 }
            break;
        }
        if (allocationFailure(size, 1) == 0) {
            if (isAssertOnMaxSizeReached()) {
                if (_heapIntegrityCheckLevel > 0) {
                    if (_messageLevel > 0) {
                        if ((unsigned)(size + (int)_localNetAllocated) > _maxSize && _messageLevel > 0) {
                            Memory_PrintPoolStatistics(0, this);
                            IG_REPORT_ALWAYS(NOTICE, ((const char *)"igArenaMemoryPool(E99): Maximum memory size limit of %d bytes reached.  %d bytes already allocated.", (int)_maxSize, (int)_localNetAllocated));
                        }
                    }
                }
            } else if (_messageLevel >= 3) {
     IG_REPORT_ALWAYS(NOTICE, ((const char *)"igMallocMemoryPool[%d](E83) - refused request of %d bytes\nPool has already allocated %u bytes of maximum %u bytes\n", _poolIndex, size, (int)_localNetAllocated, (int)_maxSize));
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
    _arenaState = (igArenaState *)g_activeSystemAllocator->Allocate(sizeof(igArenaState));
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
        _arenaState->blocks = (int *)g_activeSystemAllocator->AllocateAligned(0x200, 4);
        if (_arenaState->blocks == 0) {
            IG_REPORT_ALWAYS(ERROR, ("Unable to allocate memory for arena state."));
        }
        _arenaState->blockCapacity = 0x200;
        _arenaState->blockCount = 0;
        _arenaState->maxBlockPairs = 0;
        _arenaState->lowestAddress = -1;
        _arenaState->highestAddress = 0;
    }
}
}
}

unsigned char g_igArenaMemoryPool_ignoreE84Notice;
unsigned char g_igArenaMemoryPool_ignoreE85Notice;
unsigned char g_igArenaMemoryPool_ignoreE115Notice;
unsigned int g_igArenaMemoryPool_shutdownNetAllocated;
unsigned int g_igArenaMemoryPool_shutdownNetAllocatedWithOverhead;

namespace Gap {
namespace Core {

void igArenaMemoryPool::bootstrapReset()
{
    const char *name;
    int r;
    igArenaState *state;
    int *blocks;

    if (_size == 0) {
        consolidate();
    }
    if ((int)_localNetAllocated != 0) {
        name = ((const char *)Memory_GetPoolName((int)this));
        checkHeap();
        if ((_messageLevel >= 3) && (g_igArenaMemoryPool_ignoreE84Notice == 0)) {
            long long netAllocated = _localNetAllocated;
            name = name ? name : "";
            r = igReportNotice("igArenaMemoryPool[%s index %d](E84) being reset with outstanding memory blocks of %d bytes.\n", name, _poolIndex, (int)netAllocated);
            if ((r != 1) && (r == 2)) {
                g_igArenaMemoryPool_ignoreE84Notice = 1;
            }
        }
        displayOutstandingAllocations();
    } else if (_localNetAllocationCount != 0) {
        name = ((const char *)Memory_GetPoolName((int)this));
        if ((_messageLevel >= 3) && (g_igArenaMemoryPool_ignoreE85Notice == 0)) {
            long long netAllocationCount = _localNetAllocationCount;
            name = name ? name : "";
            r = igReportNotice("igArenaMemoryPool[%s index %d](E85) being reset with %d outstanding allocations.\n", name, _poolIndex, (int)netAllocationCount);
            if ((r != 1) && (r == 2)) {
                g_igArenaMemoryPool_ignoreE85Notice = 1;
            }
        }
        displayOutstandingAllocations();
    }
    int t = (_poolOptionFlags & 0x200) != 0;
    if (!t && getArenaCountHigh() > 1U) {
        name = ((const char *)Memory_GetPoolName((int)this));
        if ((_messageLevel >= 3) && (g_igArenaMemoryPool_ignoreE115Notice == 0)) {
            name = name ? name : "";
            r = igReportNotice("igArenaMemoryPool[%s index %d](E115) used a high of %d arenas.  This might mean system memory is fragmenting.\n", name, _poolIndex, getArenaCountHigh());
            if ((r != 1) && (r == 2)) {
                g_igArenaMemoryPool_ignoreE115Notice = 1;
            }
        }
    }
    g_igArenaMemoryPool_shutdownNetAllocated += (int)_localNetAllocated;
    g_igArenaMemoryPool_shutdownNetAllocatedWithOverhead += (int)_localNetAllocatedWithOverhead;
    if (_size == 0) {
        trim(0);
    }
    state = _arenaState;
    if (state != 0) {
        blocks = state->blocks;
        if (blocks != 0) {
            g_activeSystemAllocator->Free(blocks);
            _arenaState->blockCapacity = 0;
            _arenaState->blockCount = 0;
            _arenaState->maxBlockPairs = 0;
        }
        g_activeSystemAllocator->Free((void *)_arenaState);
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
    unsigned int index;
    if (block == 0) {
        return false;
    }
    if (*(unsigned int *)(block - 4) == 0xAAAAAAAF) {
        offset = *(unsigned int *)(block - 8);
        if (offset < 0x100011) {
            block = block - offset;
        } else {
            return false;
        }
    }
    chunk = (igArenaChunk *)(block - 4);
    if (((TaggedTailByte *)(block - 1))->extended == 1) {
        chunk = (igArenaChunk *)(block - 12);
    }
    if (chunk == 0) {
        return false;
    }
    if (chunk->big == 0) {
        index = chunk->poolLow;
    } else {
        index = chunk->poolLow + (chunk->poolHigh << 5);
    }
    return getMemoryPoolByIndex(index * 2) == this;
}

bool igArenaMemoryPool::implementsGetMemorySize() const
{
    return 1;
}

unsigned int igArenaMemoryPool::getMemorySize(const void *mem) const
{
    char *block = (char *)mem;
    unsigned int offset;
    unsigned int size;
    igArenaChunk *chunk;
    if (*(unsigned int *)(block - 4) == 0xAAAAAAAF) {
        offset = *(unsigned int *)(block - 8);
        block = block - offset;
        chunk = (igArenaChunk *)(block - 4);
        if (((TaggedTailByte *)(block - 1))->extended == 1) {
            chunk = (igArenaChunk *)(block - 12);
        }
        if (chunk == 0) {
            return 0;
        }
        if (chunk->big == 0) {
            size = chunk->size;
        } else {
            size = chunk->size + (chunk->sizeHigh << 19);
        }
        return size - (offset + 4);
    }
    chunk = (igArenaChunk *)(block - 4);
    if (((TaggedTailByte *)(block - 1))->extended == 1) {
        chunk = (igArenaChunk *)(block - 12);
    }
    if (chunk == 0) {
        return 0;
    }
    if (chunk->big == 0) {
        return chunk->size;
    }
    return chunk->size + (chunk->sizeHigh << 19);
}


void igArenaMemoryPool::setPoolOptionFlags(int flags)
{
    int r;
    if ((flags & 1) != (_poolOptionFlags & 1)) {
        if (isActive()) {
            if (_messageLevel > 0) {
                Memory_PrintPoolStatistics(0, this);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::setPoolOptionFlags(E111): You are not allowed to change the kSentinels flag on an activated pool."));
            }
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
    if (eventTracker == 0 || ((igObject *)eventTracker)->getMemoryPool() != this) {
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
        if (*(unsigned int *)((char *)mem - 4) == 0xAAAAAAAF) {
            unsigned int offset = *(unsigned int *)((char *)mem - 8);
            if (offset < 0x100011) {
                mem = (char *)mem - offset;
            } else {
                return g_resultFailure;
            }
        }
        chunk = (igArenaChunk *)((char *)mem - 4);
        if (((TaggedTailByte *)((char *)mem - 1))->extended == 1) {
            chunk = (igArenaChunk *)((char *)mem - 12);
        }
        poolIndex = pool->getMemoryPoolIndex() >> 1;
        chunk->poolLow = poolIndex;
        if (chunk->big == 1) {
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
    unsigned int offset, index;
    if (block == 0) {
        return -1;
    }
    if (*(unsigned int *)(block - 4) == 0xAAAAAAAF) {
        offset = *(unsigned int *)(block - 8);
        if (offset < 0x100011) {
            block = block - offset;
        } else {
            return -1;
        }
    }
    chunk = (igArenaChunk *)(block - 4);
    if (((TaggedTailByte *)(block - 1))->extended == 1) {
        chunk = (igArenaChunk *)(block - 12);
    }
    if (chunk == 0) {
        return -1;
    }
    if (chunk->big == 0) {
        index = chunk->poolLow;
    } else {
        index = chunk->poolLow + (chunk->poolHigh << 5);
    }
    return index * 2;
}


void igArenaMemoryPool::constructFields(int flag)
{
    int t;
    _arenaState = (igArenaState *)g_activeSystemAllocator->Allocate(sizeof(igArenaState));
    memset(_arenaState, 0, sizeof(igArenaState));
    if (_arenaState->blocks == 0) {
        _arenaState->blocks = (int *)g_activeSystemAllocator->AllocateAligned(0x200, 4);
        if (_arenaState->blocks == 0) {
            IG_REPORT_ALWAYS(ERROR, ("Unable to allocate memory for arena state."));
        }
        _arenaState->blockCapacity = 0x200;
        _arenaState->blockCount = 0;
        _arenaState->maxBlockPairs = 0;
        _arenaState->lowestAddress = -1;
        _arenaState->highestAddress = 0;
    }
    _instanceCount += 1;
    igObject::constructFields(flag);
}

void igArenaMemoryPool::destructFields()
{
    bootstrapReset();
    igObject::destructFields();
}

void igArenaMemoryPool::resetFields(int flag)
{
    igObject::resetFields(flag);
    _poolOptionFlags = _defaultPoolOptionFlags;
}
}
}


int g_arenaTriggerCheck = 0x30f040;

namespace Gap {
namespace Core {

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
    /* matching construct: variant search — the initialiser is dead; it makes this the first of the
     * three variables whose lifetimes the optimizer splits, which decides their stack slots */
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
    int r;

    oldSize = 0;
    oldBytes = 0;
    oldHeadBytes = 0;
    sentinelBytes = 0;
    oldSentinelBytes = 0;
    headBytes = 0;
    h = 0;
    moved = false;
    g_arenaOperationOrdinal++;
    if (isAssertOnMemoryOperation()) {
        if (_messageLevel >= 2) {
            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool(E110): Assert-on-memory-operation is in effect and %s was requested.", (newSize == -1 && oldMem == 0) ?"a deallocation" :"an allocation"));
        }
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
                    if (((unsigned *)oldMem)[-1] == 0xAAAAAAAF) {
                        oldHeadBytes = ((int *)oldMem)[-2];
                        oldMem = (char *)oldMem - oldHeadBytes;
                        oldSentinelBytes = oldHeadBytes + 4;
                        h = (igArenaChunk *)blockHeader((char *)oldMem);
                        unsigned *tail = (unsigned *)((char *)h + chunkBytes(h) - 4);
                        if (*tail != 0xBBBBBBBF && _messageLevel >= 1) {
                            Memory_PrintPoolStatistics(0, this);
                            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::free(E88): Bad tail sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", (unsigned)oldMem + 8u, 0xBBBBBBBF, *tail));
                        }
                    } else if (_messageLevel >= 1) {
                        Memory_PrintPoolStatistics(0, this);
                        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::free(E89): Bad head sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", oldMem, 0xAAAAAAAF, ((unsigned *)oldMem)[-1]));
                    }
                } else if (((unsigned *)oldMem)[-1] == 0xAAAAAAAF) {
                    oldHeadBytes = ((int *)oldMem)[-2];
                    if (oldHeadBytes > 0x100010) {
                        if (_messageLevel >= 1) {
                            Memory_PrintPoolStatistics(0, this);
                            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::free(E107): Bad head sentinel off.  Offset 0x%x.", (unsigned)oldMem + 8u, oldHeadBytes));
                        }
                        unlock();
                        return 0;
                    }
                    oldMem = (char *)oldMem - oldHeadBytes;
                    oldSentinelBytes = oldHeadBytes + 4;
                    h = (igArenaChunk *)blockHeader((char *)oldMem);
                    unsigned *tail = (unsigned *)((char *)h + chunkBytes(h) - 4);
                    if (*tail != 0xBBBBBBBF && _messageLevel >= 1) {
                        Memory_PrintPoolStatistics(0, this);
                        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::free(E108): Bad tail sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", (unsigned)oldMem + 8u, 0xBBBBBBBF, *tail));
                    }
                } else {
                    h = (igArenaChunk *)blockHeader((char *)oldMem);
                }
            } else {
                unlock();
                return 0;
            }
            if (h != 0) {
                oldSize = payloadSize(h) - oldSentinelBytes;
                oldBytes = chunkBytes(h);
                if (g_arenaTriggerCheck != 0) {
                    igArenaMemoryPool_CheckTriggerEvent(this, 2, (int)oldMem, oldSize);
                }
                if (_poolIndex != chunkPoolIndex(h) && _messageLevel >= 1) {
                    Memory_PrintPoolStatistics(0, this);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::free(E112): Attempt to free user block 0x%08x from pool[%d] with pool[%d].", oldMem, chunkPoolIndex(h), _poolIndex));
                }
                if (isFillMemory()) {
                    memset(oldMem, 0xFD, oldBytes - (h->big == 0 ? 4 : 12));
                }
                if (chunkIsExternal(h)) {
                    g_activeSystemAllocator->Free(h);
                    if (_size == 0) {
                        if (_updateStatistics) {
                            updateUserStatistics(oldSize, oldBytes, 0);
                        }
                    }
                } else if (h->marked) {
                    GangRecord *record = (GangRecord *)padRecord(blockHeader((char *)oldMem));
                    GangRecord *first = record;
                    unsigned short offset = record->offset;
                    if (offset) {
                        first = (GangRecord *)((char *)record - offset);
                    }
                    if (first->count == 0 && _messageLevel >= 3) {
                        IG_REPORT_ALWAYS(NOTICE, ("free() call on gang alloced memory that was already free (0x%08x)", oldMem));
                    }
                    _localFreeCount++;
                    _localNetAllocationCount--;
                    if (--first->count == 0) {
                        unsigned *gang = (unsigned *)first - 1;
                        if (_updateStatistics) {
                            updateUserStatistics(*gang, *gang + 4, 0);
                        }
                        igArena_free((char *)(gang - 1));
                    }
                } else {
                    if (_updateStatistics) {
                        updateUserStatistics(oldSize, oldBytes, 0);
                    }
                    igArena_free((char *)oldMem);
                }
            } else if (_messageLevel >= 3) {
     IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::free(E90) - Invalid memory block 0x%x.\n", _poolIndex, oldMem));
 }
            break;
        }
        if ((unsigned int)(newSize + (int)_localNetAllocated) > _maxSize) {
            if (g_arenaTriggerCheck != 0) {
                igArenaMemoryPool_CheckTriggerEvent(this, 1, 0, newSize);
            }
            if (allocationFailure(newSize, 1) != 0) {
                continue;
            }
            if (isAssertOnMaxSizeReached()) {
                if (_heapIntegrityCheckLevel > 0) {
                    if (_messageLevel >= 1) {
                        if ((unsigned int)(newSize + (int)_localNetAllocated) > _maxSize && _messageLevel >= 1) {
                            Memory_PrintPoolStatistics(0, this);
                            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool(E101): Maximum memory size limit of %d bytes reached.  %d bytes already allocated.", (int)_maxSize, (int)_localNetAllocated));
                        }
                    }
                }
            } else if (_messageLevel >= 3) {
     IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::memoryOperation[%d](E91) - Operation refused request of %d bytes\nPool has already allocated %u bytes of maximum %u bytes\n", _poolIndex, newSize, (int)_localNetAllocated, (int)_maxSize));
 }
            result = 0;
            break;
        }
        total = newSize + sentinelBytes;
        if (oldMem != 0) {
            if (sentinelBytes != 0) {
                if (((unsigned *)oldMem)[-1] == 0xAAAAAAAF) {
                    oldHeadBytes = ((int *)oldMem)[-2];
                    oldMem = (char *)oldMem - oldHeadBytes;
                    oldSentinelBytes = oldHeadBytes + 4;
                    h = (igArenaChunk *)blockHeader((char *)oldMem);
                    unsigned *tail = (unsigned *)((char *)h + chunkBytes(h) - 4);
                    if (*tail != 0xBBBBBBBF && _messageLevel >= 1) {
                        Memory_PrintPoolStatistics(0, this);
                        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::realloc(E92): Bad tail sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", (char *)oldMem + oldHeadBytes, 0xBBBBBBBF, *tail));
                    }
                } else {
                    h = (igArenaChunk *)blockHeader((char *)oldMem);
                    if (getMemoryPoolByIndex(chunkPoolIndex(h)) != this) {
                        if (_messageLevel >= 1) {
                            Memory_PrintPoolStatistics(0, this);
                            IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::realloc(E109): Invalid memory block header.  Address 0x%x.", oldMem));
                        }
                        unlock();
                        return 0;
                    }
                }
            } else {
                h = (igArenaChunk *)blockHeader((char *)oldMem);
            }
            if (_poolIndex != chunkPoolIndex(h) && _messageLevel >= 1) {
                Memory_PrintPoolStatistics(0, this);
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::free(E113): Attempt to free user block 0x%08x from pool[%d] with pool[%d].", oldMem, chunkPoolIndex(h), _poolIndex));
            }
            oldSize = payloadSize(h) - oldSentinelBytes;
            oldBytes = chunkBytes(h);
            if (g_arenaTriggerCheck != 0) {
                igArenaMemoryPool_CheckTriggerEvent(this, 4, (int)oldMem, oldSize);
            }
            if ((alignment <= 8u || oldSize >= newSize) && oldSentinelBytes == sentinelBytes && (unsigned)oldMem % alignment == 0) {
                fresh = (char *)igArena_realloc((char *)oldMem, total);
            } else {
                fresh = (char *)igArena_memalign(alignment, total);
                moved = true;
            }
            if (g_arenaTriggerCheck != 0) {
                igArenaMemoryPool_CheckTriggerEvent(this, 4, (int)fresh, newSize);
            }
        } else if (alignment > 8u) {
            if (g_arenaTriggerCheck != 0) {
                igArenaMemoryPool_CheckTriggerEvent(this, 1, 0, newSize);
            }
            fresh = (char *)igArena_memalign(alignment, total);
            if (g_arenaTriggerCheck != 0) {
                igArenaMemoryPool_CheckTriggerEvent(this, 1, (int)fresh, newSize);
            }
        } else {
            if (g_arenaTriggerCheck != 0) {
                igArenaMemoryPool_CheckTriggerEvent(this, 1, 0, newSize);
            }
            fresh = (char *)igArena_malloc(total);
            if (g_arenaTriggerCheck != 0) {
                igArenaMemoryPool_CheckTriggerEvent(this, 1, (int)fresh, newSize);
            }
        }
        if (fresh != 0) {
            newHeader = (igArenaChunk *)blockHeader(fresh);
            newBytes = chunkBytes(newHeader);
            if (_heapIntegrityCheckLevel > 0) {
                if (_messageLevel >= 1) {
                    if (total != payloadSize(newHeader) && _messageLevel >= 1) {
                        Memory_PrintPoolStatistics(0, this);
                        IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool: Invalid or corrupted block at 0x%x - %s", newHeader,"(E65) Software error - unexpected block size."));
                    }
                }
            }
            if (oldMem != 0) {
                if (moved) {
                    memcpy(fresh + headBytes, (char *)oldMem + oldHeadBytes, oldSize > newSize ? newSize : oldSize);
                    if (isFillMemory()) {
                        memset(oldMem, 0xFD, oldBytes - (h->big == 0 ? 4 : 12));
                    }
                    if (chunkIsExternal(h)) {
                        if (_size == 0 && _updateStatistics) {
                            updateUserStatistics(oldSize, oldBytes, 0);
                        }
                        g_activeSystemAllocator->Free(h);
                    } else {
                        if (_updateStatistics) {
                            updateUserStatistics(oldSize, oldBytes, 0);
                        }
                        igArena_free((char *)oldMem);
                    }
                } else if (_updateStatistics) {
                    updateUserStatistics(oldSize, oldBytes, 0);
                }
            }
            if (sentinelBytes != 0) {
                *(unsigned *)(fresh + (headBytes - 4)) = 0xAAAAAAAF;
                *(int *)(fresh + (headBytes - 8)) = headBytes;
                fresh += headBytes;
                *(unsigned *)((char *)newHeader + newBytes - 4) = 0xBBBBBBBF;
            }
            if (_updateStatistics) {
                updateUserStatistics(newSize, newBytes, 1);
            }
            result = fresh;
        } else {
            if (_messageLevel >= 3) {
                IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool::memoryOperation[%d](E94) - Operation failed on request of %d bytes\n", _poolIndex, newSize));
            }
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
    unsigned int blockEnd;
    unsigned int block;
    void *state;
    void *stateAgain;

    if (_size != 0) {
        return (void *)-1U;
    }
    block = g_activeSystemAllocator->AllocateRange((int)addressHint, size);
    if (block != -1U) {
        _systemAllocated = _systemAllocated + size;
        /* matching construct: hand — the address bounds are stored as ints through an untyped state pointer;
         * typed igArenaState stores let the compiler skip the second _arenaState load retail makes. */
        state = (void *)(_arenaState);
        if (block < ((igArenaState *)state)->lowestAddress) {
            *(int *)&((igArenaState *)state)->lowestAddress = block;
        }
        stateAgain = (void *)(_arenaState);
        blockEnd = block + size;
        if (((igArenaState *)stateAgain)->highestAddress < blockEnd) {
            *(int *)&((igArenaState *)stateAgain)->highestAddress = blockEnd;
        }
    }
    return (void *)block;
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
    return g_activeSystemAllocator->FreeRange((int)address, size);
}

void *igArenaMemoryPool::arenaTop()
{
    return (void *)g_activeSystemAllocator->GetStackSize();
}

void igArenaMemoryPool::setPrivateArenaState()
{

}

const void *igArenaMemoryPool::getLowestAddress() const
{
    int rawMemory = (int)_rawMemory;
    if (rawMemory != 0) {
        return (void *)rawMemory;
    }
    return (void *)_arenaState->lowestAddress;
}

const void *igArenaMemoryPool::getHighestAddress() const
{
    int rawMemory = (int)_rawMemory;
    if (rawMemory != 0) {
        return (void *)(rawMemory + (int)_size);
    }
    return (void *)_arenaState->highestAddress;
}
}
}

