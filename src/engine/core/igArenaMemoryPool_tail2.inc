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
                IG_MEMORY_POOL_REPORT_WARNING(("igArenaMemoryPool(E67): Block list is invalid.", state->blocks, end, start));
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
    IG_PRINTF((newline_2));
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

