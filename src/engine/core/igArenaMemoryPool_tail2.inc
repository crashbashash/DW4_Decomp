unsigned char g_arenaBlockListNoticeIgnored;

namespace Gap {
namespace Core {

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
        void **block = (void **)((char *)state->blocks + i * 4);
        void *start = block[0];
        void **end;
        if (address >= start && (end = block + 1, address <= block[1])) {
            if (found) {
                if (_messageLevel >= 2) {
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool(E67): Block list is invalid.", state->blocks, end, start));
                }
                return;
            } else {
                if (size < 0 && start == top) {
                    int count = state->blockCount;
                    int next = i + 2;
                    if (next < count) {
                        memcpy(block, (char *)state->blocks + next * 4, (count - next) * 4);
                    }
                    state->blockCount -= 2;
                } else if (size < 0 || block[1] < top) {
                    *end = top;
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
            blocks = g_activeSystemAllocator->Reallocate(state->blocks, newCapacity * 4);
            if (blocks != 0) {
                state->blocks = (int *)blocks;
                state->blockCapacity = newCapacity;
            } else {
                if (_messageLevel > 0) {
                    Memory_PrintPoolStatistics(0, this);
                    IG_REPORT_ALWAYS(NOTICE, ("igArenaMemoryPool(E68): Unable to allocate new block list."));
                }
                return;
            }
        }
        {
            int pairs;
            state->blocks[state->blockCount] = (int)address;
            state->blocks[state->blockCount + 1] = (int)address + size;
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
        int *block = &state->blocks[i];
        displayOutstandingAllocationsBlock(i, (char *)block[0], (char *)block[1]);
    }
    igReport_Printf(newline_2);
    igReport_Flush();
}

/* Walks the chunks of system block `index` from `cur` to `end` and prints each chunk still in use
 * (its successor's previous-in-use bit is set); a bad block bound or chunk size stops the walk with a
 * message. */
void igArenaMemoryPool::displayOutstandingAllocationsBlock(int index, char *start, char *end)
{
    char *hi = (char *)getHighestAddress();
    char *lo = (char *)getLowestAddress();
    igArenaChunk *n;
    unsigned int size = 0;
    int count = 0;
    bool ok = false;
    if (start < lo || hi < start) {
        igReport_Printf("igArenaMemoryPool::displayOutstandingAllocationsBlock: At index %d, block (0x%x) is not in a valid range (0x%x-0x%x).", index, start, lo, hi);
        igReport_Flush();
        return;
    }
    if (end < lo || hi < end) {
        igReport_Printf("igArenaMemoryPool::displayOutstandingAllocationsBlock: At index %d, block end (0x%x) is not in a valid range (0x%x-0x%x).", index, end, lo, hi);
        igReport_Flush();
        return;
    }
    if (end < start) {
        igReport_Printf("igArenaMemoryPool::displayOutstandingAllocationsBlock: At index %d, the end block (0x%x) is less than the start block (0x%x).", index, end, start);
        igReport_Flush();
        return;
    }
    if (!((igArenaChunk *)start)->used) {
        igReport_Printf("igArenaMemoryPool::displayOutstandingAllocationsBlock: Arena (0x%x) corrupted.  First block should have had previous in use bit set.");
        igReport_Flush();
        return;
    }
    while (start < end) {
        igArenaChunk *h = (igArenaChunk *)start;
        unsigned int sz = h->size;
        int big = h->big;
        if (big == 1) {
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
        if ((char *)n != end && n->used) {
            char *allocation = start + (big == 0 ? 4 : 12);
            igReport_Printf((const char *)"    Outstanding allocation at 0x%08x size %d\n", allocation, big == 0 ? h->size : h->size + (h->sizeHigh << 19), sz);
            igReport_Flush();
        }
        start = (char *)n;
        count++;
    }
    if (start != end && !ok) {
bad:
        igReport_Printf("igArenaMemoryPool::displayOutstandingAllocationsBlock: The block at 0x%x at block index %d chunk index %d has an invalid chunk size 0x%x.", start, index, count, size);
        igReport_Flush();
        return;
    }
}
}
}

