#include "src/engine/core/igArenaChunk.h"

namespace Gap {
namespace Core {
int igMallocMemoryPool::_defaultMessageLevel = 1;
int igMallocMemoryPool::_defaultPoolOptionFlags = 0xc;
unsigned char igMallocMemoryPool::_instanceCount;

igResult igMallocMemoryPool::configureFromInfo(igMemoryPoolInfo *memoryPoolInfo)
{
    igResult result;
    result = igMemoryPool::configureFromInfo(memoryPoolInfo);
    const char *messages = memoryPoolInfo->getReleaseMessages();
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

void igMallocMemoryPool::activate()
{
    _size = 0;
    _isActive = 1;
}

igResult igMallocMemoryPool::setAutoLockAllocationState(bool autoLock)
{
    igResult waited;
    igResult destroyed;
    igResult created;
    if (autoLock == 0) {
        igSmartPointer<igSemaphore> held(_allocationLock);
        _allocationLock.clear();
        if (held.p != 0) {
            waited = held.p->obtainResource(true);
            destroyed = held.p->deactivate();
        }
        _allocationLock.clear();
    } else if (autoLock == 1) {
        if (_allocationLock.p != 0) return igResult(g_resultSuccess);
        igSmartPointer<igSemaphore> semaphore = igSemaphore::_instantiateRefFromPool(getMemoryPool());
        created = semaphore.p->activate();
        _allocationLock = semaphore;
    }
    return igResult(g_resultSuccess);
}

igResult igMallocMemoryPool::setPoolSize(long long bytes)
{
    _size = bytes;
    return g_resultSuccess;
}

long long igMallocMemoryPool::getPoolSize() const
{
    return _size;
}

igResult igMallocMemoryPool::setMaxSize(long long bytes)
{
    _maxSize = bytes;
    return g_resultSuccess;
}

long long igMallocMemoryPool::getMaxSize() const
{
    return _maxSize;
}

igResult igMallocMemoryPool::setAlignment(unsigned short bytes)
{
    _alignment = bytes;
    return g_resultSuccess;
}

unsigned short igMallocMemoryPool::getAlignment() const
{
    return _alignment;
}

igResult igMallocMemoryPool::setElementSize(unsigned int bytes)
{
    _elementSize = bytes;
    return g_resultSuccess;
}

unsigned int igMallocMemoryPool::getElementSize() const
{
    return _elementSize;
}

long long igMallocMemoryPool::getLargestAvailableAllocationSize() const
{
    return _maxSize - _localNetAllocatedWithOverhead;
}

long long igMallocMemoryPool::getTotalAllocatedSize() const
{
    return _localNetAllocated;
}

long long igMallocMemoryPool::getTotalAllocatedSizeWithOverhead() const
{
    return _localNetAllocatedWithOverhead;
}

long long igMallocMemoryPool::getTotalAllocatedSizeHigh() const
{
    return _localNetAllocatedHigh;
}

long long igMallocMemoryPool::getTotalAllocatedSizeHighWithOverhead() const
{
    return _localNetAllocatedWithOverheadHigh;
}

long long igMallocMemoryPool::getTotalFreeSize() const
{
    return _maxSize - _localNetAllocatedWithOverhead;
}

void *igMallocMemoryPool::allocElement()
{
    return malloc(_elementSize);
}

void igMallocMemoryPool::lock()
{
    if (_allocationLock != 0) {
        igResult result = _allocationLock->obtainResource(true);
    }
}

void igMallocMemoryPool::unlock()
{
    if (_allocationLock != 0) {
        igResult result = _allocationLock->releaseResource();
    }
}

void *igMallocMemoryPool::unlockAndReturn(void *mem)
{
    if (_allocationLock != 0) {
        igResult result = _allocationLock->releaseResource();
    }
    return mem;
}

void *igMallocMemoryPool::malloc(unsigned int size)
{
    return memoryOperation(0, size, _alignment);
}

void *igMallocMemoryPool::mallocAligned(unsigned int size, unsigned short alignment)
{
    return memoryOperation(0, size, alignment);
}

void *igMallocMemoryPool::calloc(int elementCount, int elementSize)
{
    int total = elementCount * elementSize;
    void *mem = memoryOperation(0, total, _alignment);
    if (mem != 0) {
        if (total != 0) {
            if (isFillMemory() || !isZeroMemory()) {
                memset(mem, 0, total);
            }
        }
    }
    return mem;
}

void *igMallocMemoryPool::callocAligned(int elementCount, int elementSize, unsigned short alignment)
{
    int bytes;

    bytes = elementCount * elementSize;
    void *block = memoryOperation(0, bytes, alignment);
    if (block != 0) {
        if (bytes != 0) {
            int options = _poolOptionFlags;
            if (hasPoolOption(options, kFillMemory) || !hasPoolOption(options, kZeroMemory)) {
                memset(block, 0, bytes);
            }
        }
    }
    return block;
}

void *igMallocMemoryPool::realloc(void *ptr, unsigned int newSize)
{
    return memoryOperation(ptr, newSize, _alignment);
}

void *igMallocMemoryPool::reallocAligned(void *ptr, unsigned int newSize, unsigned short newAlignment)
{
    return memoryOperation(ptr, newSize, newAlignment);
}

/* Allocates `n` blocks of the given sizes as one gang (GangRecord) and stores their addresses in `array`, or null in all
 * of them. It adds up what the members take, gets one block for all, and writes each member's record, header and
 * sentinels. More than 8 bytes of alignment would need gangAllocAligned, which always fails here.
 * A bug of the original: with sentinels the write position moves on by them twice, since the chunk's size has them in it
 * already, but the sum counts them once. From three members on the gang can run past its block. */
igResult igMallocMemoryPool::gangAlloc(int n, unsigned int *size, void **array)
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
                if (testMessageLevel(kErrorMessages)) {
                    if (total + (int)_localNetAllocated > _maxSize && testMessageLevel(kErrorMessages)) {
                        igReportError("igMallocMemoryPool(E98): Maximum memory size limit of %d bytes reached.  %d bytes already allocated.", (int)_maxSize, (int)_localNetAllocated);
                    }
                }
            } else if (testMessageLevel(kNotifications)) {
                /* A bug of the original: it prints the address of the sizes, not the request's size */
                igReportNotice("igMallocMemoryPool[%d](E100) - refused request of %d bytes\nPool has already allocated %u bytes of maximum %u bytes\n", _poolIndex, size, (int)_localNetAllocated, (int)_maxSize);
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

igResult igMallocMemoryPool::gangAllocAligned(int n, unsigned int *size, void **array, unsigned short *alignment)
{
    return g_resultFailure;
}

/* Frees a whole gang at once, the counterpart of gangAlloc: `array` has the addresses of its `n` members, and only the
 * first is needed, since all members lie in one block. The way to the block's start goes backwards: from the first
 * member's memory to its header, to its gang record, over the word with the gang's byte count and over the unused word
 * before that. The record has the number of members that were not freed one by one before. */
void igMallocMemoryPool::gangFree(unsigned int n, void **array)
{
    GangRecord *record = gangRecord(mem2chunk(*array));
    _localFreeCount += record->count;
    _localNetAllocationCount -= n;
    unsigned int *total = (unsigned int *)record - 1; /* the word with the gang's byte count */
    /* matching construct: subtracted from the address; from the pointer it is one instruction less */
    free((void *)((int)total - 4)); /* the unused word, with which the block begins */
}

void igMallocMemoryPool::userResetFields(bool resetPersistent)
{
    igObject::userResetFields(resetPersistent);
    _poolOptionFlags = _defaultPoolOptionFlags;
}

void igMallocMemoryPool::bootstrapInit()
{
    _refAndMemPool._both = 0;
    _refAndMemPool._either._refCount = 1;
    _refAndMemPool._either._memPoolIndex = 0;
    _poolIndex = 0;
    clearLocalStatistics();
    _elementSize = 0;
    _maxSize = -1;
    _size = 0;
    _alignment = 1;
    _eventTracker = 0;
    _isActive = false;
    _instanceCount++;
    _allocationLock = 0;
    _messageLevel = kErrorMessages;
    _poolOptionFlags = kZeroMemory | kAutoLock;
}

igMallocMemoryPool::igMallocMemoryPool()
{
}

igMallocMemoryPool::igMallocMemoryPool(const igMallocMemoryPool &other) : igMemoryPool(other)
{
}

void igMallocMemoryPool::__bootstrapDestruct()
{
    bootstrapReset();
    igMemoryPool::__bootstrapDestruct();
}

void igMallocMemoryPool::free(void *mem)
{
    memoryOperation(mem, -1, _alignment);
}

/* The malloc pool's allocate / reallocate / free core: size -1 frees `oldMem`; otherwise the block is
 * (re)allocated from the system allocator, with the out-of-memory hook given a chance to make room
 * before the maximum size refuses the request. With the sentinel option every block starts with
 * `headBytes` of padding, whose last word is the head sentinel and the word before it the padding's
 * size, and has a tail sentinel in the last word of its chunk. */
void *igMallocMemoryPool::memoryOperation(void *oldMem, int newSize, unsigned short alignment)
{
    int newBytes;
    int total;
    bool moved;
    int oldSentinelBytes;
    int headBytes;
    igArenaChunk *chunk;
    char *result;

    int oldSize = 0;
    int oldBytes = 0;
    int oldHeadBytes = 0;
    int sentinelBytes = 0;
    oldSentinelBytes = 0;
    headBytes = 0;
    chunk = 0;
    moved = false;
    /* A bug of the original: the wrong test; the message calls the freeing of a block "an allocation" */
    if (isAssertOnMemoryOperation()) {
        if (testMessageLevel(kWarningMessages)) {
            igReportWarning("igMallocMemoryPool(E110): Assert-on-memory-operation is in effect and %s was requested.", (newSize == -1 && oldMem == 0) ? "a deallocation" : "an allocation");
        }
        if (allocationFailure(newSize, kAllocationFailureMemoryOperationInhibited) == 0) {
            return 0;
        }
    }
    lock();
    if (_alignment > alignment) {
        alignment = _alignment;
    }
    if (alignment < 8) {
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
                    unsigned head = ((SentinelHead *)oldMem)[-1].mark;
                    if (head == HEAD_SENTINEL) {
                        int offset = ((SentinelHead *)oldMem)[-1].offset;
                        oldMem = (char *)oldMem - offset;
                        oldSentinelBytes = offset + 4;
                        chunk = mem2chunk(oldMem);
                        unsigned tail = *tailSentinel(chunk);
                        if (tail != TAIL_SENTINEL && testMessageLevel(kErrorMessages)) {
                            igReportError("igMallocMemoryPool::free(E88): Bad tail sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", (SentinelHead *)oldMem + 1, TAIL_SENTINEL, tail);
                        }
                    } else if (testMessageLevel(kErrorMessages)) {
                        igReportError("igMallocMemoryPool::free(E89): Bad head sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", oldMem, HEAD_SENTINEL, head);
                    }
                } else if (((SentinelHead *)oldMem)[-1].mark == HEAD_SENTINEL) {
                    int offset = ((SentinelHead *)oldMem)[-1].offset;
                    if (offset > MAX_SENTINEL_OFFSET) {
                        if (testMessageLevel(kErrorMessages)) {
                            igReportError("igMallocMemoryPool::free(E107): Bad head sentinel off.  Offset 0x%x.", (SentinelHead *)oldMem + 1, offset);
                        }
                        unlock();
                        return 0;
                    }
                    oldMem = (char *)oldMem - offset;
                    oldSentinelBytes = offset + 4;
                    chunk = mem2chunk(oldMem);
                    unsigned tail = *tailSentinel(chunk);
                    if (tail != TAIL_SENTINEL && testMessageLevel(kErrorMessages)) {
                        igReportError("igMallocMemoryPool::free(E108): Bad tail sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", (SentinelHead *)oldMem + 1, TAIL_SENTINEL, tail);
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
                if (_poolIndex != chunk->getMemoryPoolIndex() && testMessageLevel(kErrorMessages)) {
                    igReportError("igMallocMemoryPool::free(E112): Attempt to free user block 0x%08x from pool[%d] with pool[%d].", oldMem, chunk->getMemoryPoolIndex(), _poolIndex);
                }
                if (isFillMemory()) {
                    memset(oldMem, kFreedMemoryFill, chunk->getSize());
                }
                if (chunk->gangMember) {
                    GangRecord *record = gangRecord(mem2chunk(oldMem));
                    GangRecord *first = record;
                    unsigned short offset = record->offset;
                    if (offset) {
                        first = (GangRecord *)((char *)record - offset);
                    }
                    if (first->count == 0 && testMessageLevel(kNotifications)) {
                        igReportNotice("free() call on gang alloced memory that was already free (0x%08x)", oldMem);
                    }
                    _localFreeCount++;
                    _localNetAllocationCount--;
                    if (--first->count == 0) {
                        unsigned *gang = (unsigned *)first - 1;
                        if (_updateStatistics) {
                            updateUserStatistics(*gang, *gang + 4, 0);
                        }
                        igMalloc_free((unsigned char *)(gang - 1));
                    }
                } else {
                    if (_updateStatistics) {
                        updateUserStatistics(oldSize, oldBytes, 0);
                    }
                    igMalloc_free(oldMem);
                }
            } else if (testMessageLevel(kNotifications)) {
                /* A bug of the original: the address printed is the pool's index */
                igReportNotice("igMallocMemoryPool::free(E90) - Invalid memory block 0x%x.\n", _poolIndex, oldMem);
            }
            break;
        }
        /* Over the pool's limit: the hook may make room, then all is tried again. */
        if ((unsigned int)(newSize + (int)_localNetAllocated) > _maxSize) {
            if (allocationFailure(newSize, kAllocationFailureMaxSizeExceeded) != 0) {
                continue;
            }
            if (isAssertOnMaxSizeReached()) {
                if (testMessageLevel(kErrorMessages)) {
                    if ((unsigned int)(newSize + (int)_localNetAllocated) > _maxSize && testMessageLevel(kErrorMessages)) {
                        igReportError("igMallocMemoryPool(E101): Maximum memory size limit of %d bytes reached.  %d bytes already allocated.", (int)_maxSize, (int)_localNetAllocated);
                    }
                }
            } else if (testMessageLevel(kNotifications)) {
                igReportNotice("igMallocMemoryPool::memoryOperation[%d](E91) - Operation refused request of %d bytes\nPool has already allocated %u bytes of maximum %u bytes\n", _poolIndex, newSize, (int)_localNetAllocated, (int)_maxSize);
            }
            result = 0;
            break;
        }
        /* The new block: an old one is resized by the system's allocator, or replaced by a new one when its alignment or its
         * sentinels do not fit. */
        total = newSize + sentinelBytes;
        char *fresh;
        if (oldMem != 0) {
            if (sentinelBytes != 0) {
                if (((SentinelHead *)oldMem)[-1].mark == HEAD_SENTINEL) {
                    oldHeadBytes = ((SentinelHead *)oldMem)[-1].offset;
                    oldMem = (char *)oldMem - oldHeadBytes;
                    oldSentinelBytes = oldHeadBytes + 4;
                    chunk = mem2chunk(oldMem);
                    unsigned tail = *tailSentinel(chunk);
                    if (tail != TAIL_SENTINEL && testMessageLevel(kErrorMessages)) {
                        igReportError("igMallocMemoryPool::realloc(E92): Bad tail sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", (char *)oldMem + oldHeadBytes, TAIL_SENTINEL, tail);
                    }
                } else {
                    chunk = mem2chunk(oldMem);
                    if (getMemoryPoolByIndex(chunk->getMemoryPoolIndex()) != this) {
                        if (testMessageLevel(kErrorMessages)) {
                            igReportError("igMallocMemoryPool::realloc(E109): Invalid memory block header.  Address 0x%x.", oldMem);
                        }
                        unlock();
                        return 0;
                    }
                }
            } else {
                chunk = mem2chunk(oldMem);
            }
            if (_poolIndex != chunk->getMemoryPoolIndex() && testMessageLevel(kErrorMessages)) {
                igReportError("igMallocMemoryPool::free(E113): Attempt to free user block 0x%08x from pool[%d] with pool[%d].", oldMem, chunk->getMemoryPoolIndex(), _poolIndex);
            }
            oldSize = chunk->getSize() - oldSentinelBytes;
            oldBytes = chunksize(chunk);
            if (alignment <= 8 && oldSentinelBytes == sentinelBytes && (unsigned)oldMem % alignment == 0 && !chunk->aligned) {
                fresh = (char *)igMalloc_realloc(oldMem, total);
            } else {
                fresh = (char *)igMalloc_memalign(alignment, total);
                moved = true;
            }
        } else {
            if (alignment != 8) {
                fresh = (char *)igMalloc_memalign(alignment, total);
            } else {
                fresh = (char *)igMalloc_malloc(total);
            }
        }
        if (fresh != 0) {
            igArenaChunk *newHeader = mem2chunk(fresh);
            newBytes = chunksize(newHeader);
            if (testMessageLevel(kErrorMessages)) {
                if (total != newHeader->getSize() && testMessageLevel(kErrorMessages)) {
                    igReportError("igMallocMemoryPool: Invalid or corrupted block at 0x%x - %s", newHeader,"(E65) Software error - unexpected block size.");
                }
            }
            if (alignment) {
                if (testMessageLevel(kErrorMessages)) {
                    if (((unsigned)fresh & (alignment - 1)) != 0 && testMessageLevel(kErrorMessages)) {
                        igReportError("(E1) Software error - igMallocMemoryPool::memoryOperation(0x%x, 0x%x) didn't align:  0x%x\n", alignment, total, fresh);
                    }
                }
            }
            /* A block that moved is copied and the old one freed; the others only change the statistics. */
            if (oldMem != 0) {
                if (moved) {
                    memcpy(fresh + headBytes, (char *)oldMem + oldHeadBytes, oldSize > newSize ? newSize : oldSize);
                    if (isFillMemory()) {
                        memset(oldMem, kFreedMemoryFill, chunk->getSize());
                    }
                    if (_updateStatistics) {
                        updateUserStatistics(oldSize, oldBytes, 0);
                    }
                    igMalloc_free(oldMem);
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
            if (testMessageLevel(kNotifications)) {
                igReportNotice("igMallocMemoryPool::memoryOperation[%d](E94) - Operation failed on request of %d bytes\n", _poolIndex, newSize);
            }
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

bool igMallocMemoryPool::contains(const void *mem) const
{
    igArenaChunk *chunk = mem2chunk(mem);
    if (chunk == 0) {
        return false;
    }
    return getMemoryPoolByIndex(chunk->getMemoryPoolIndex()) == this;
}

bool igMallocMemoryPool::implementsGetMemorySize() const
{
    return 1;
}

unsigned int igMallocMemoryPool::getMemorySize(const void *mem) const
{
    igArenaChunk *chunk = mem2chunk(mem);
    if (chunk == 0) {
        return 0;
    }
    return chunk->getSize();
}

void igMallocMemoryPool::displayPoolStatistics(const char *label)
{
    char buf[64];
    char *name;
    if (label != 0 && label[0] != 0) {
        IG_PRINTF(("%s:\n"));
    }
    if (ArkCore->getMetaEnums() != 0) {
        name = igMetaEnum_GetValueName(buf, 64, _messageLevel, getMessageLevelMetaEnum());
    } else {
        name = (char *)"";
    }
    {
        long long netCountHigh = _localNetAllocationCountHigh;
        long long netCount = _localNetAllocationCount;
        long long freeCount = _localFreeCount;
        long long allocationCount = _localAllocationCount;
        long long netWithOverheadHigh = _localNetAllocatedWithOverheadHigh;
        long long netWithOverhead = _localNetAllocatedWithOverhead;
        long long freedWithOverhead = _localFreedWithOverhead;
        long long allocatedWithOverhead = _localAllocatedWithOverhead;
        long long netAllocatedHigh = _localNetAllocatedHigh;
        long long netAllocated = _localNetAllocated;
        long long freed = _localFreed;
        long long allocated = _localAllocated;
        Gap::Core::igOutput::toStandardOut("    Total allocated:                      %u\n    Total freed:                          %u\n    Net allocated:                        %u\n    Net allocated high:                   %u\n    Total allocated with overhead:        %u\n    Total freed with overhead:            %u\n    Net allocated with overhead:          %u\n    Net allocated high with overhead:     %u\n    Total allocation count:               %u\n    Total free count:                     %u\n    Net allocation count:                 %u\n    Net allocation count high:            %u\n    Max size limit:                       %u\n    Message Level:                        %s\n", (int)allocated, (int)freed, (int)netAllocated, (int)netAllocatedHigh, (int)allocatedWithOverhead, (int)freedWithOverhead, (int)netWithOverhead, (int)netWithOverheadHigh, (int)allocationCount, (int)freeCount, (int)netCount, (int)netCountHigh, (int)getPoolSize(), name);
    }
    Gap::Core::igOutput::flushStandardOut();
}

igEventTracker *igMallocMemoryPool::getEventTracker()
{
    return _eventTracker;
}

void igMallocMemoryPool::setEventTracker(igEventTracker *eventTracker)
{
    if (eventTracker == 0 || eventTracker->getMemoryPool() != this) {
        _eventTracker = eventTracker;
    }
}

void igMallocMemoryPool::dump(unsigned int bytesPerGrouping, unsigned int groupingsPerLine, unsigned int digitsOfAddr, const char *filename)
{
    const char *message;
    lock();
    message = "The method dump() has no meaning for an igMallocMemoryPool\n";
    if (filename != 0) {
        igSmartPointer<igFile> file(igFile::_instantiateRefFromPool(getMemoryPool()));
        if (file.p->fopen(filename, "w") == 0) {
            if (testMessageLevel(kWarningMessages)) {
                igReportWarning("igMallocMemoryPool::dump() Could not open file (%s) for output\n", filename);
            }
            unlock();
            return;
        }
        file.p->fprintf(message);
        file.p->fclose();
    } else {
        printf(message);
    }
    unlock();
}

int igMallocMemoryPool::getMemoryPoolIndex()
{
    return _poolIndex;
}

void igMallocMemoryPool::setMemoryPoolIndex(int index)
{
    _poolIndex = index;
}

/* Names another pool as the one a block belongs to, when the block's header has room for its index: the header holds half
 * of the index, five bits of it and in the long form the rest. */
igResult igMallocMemoryPool::setContainingMemoryPool(const void *mem, igMemoryPool *pool)
{
    int targetIndex = pool->getMemoryPoolIndex();
    if (canHoldPoolIndex(targetIndex)) {
        igArenaChunk *chunk = mem2chunk(mem);
        int index = pool->getMemoryPoolIndex() >> 1;
        chunk->poolLow = index;
        if (chunk->extended == 1) {
            chunk->poolHigh = index >> SHORT_POOL_BITS;
        }
        return g_resultSuccess;
    }
    return g_resultFailure;
}

bool igMallocMemoryPool::isReassignable(igMemoryPool *pool)
{
    int targetIndex = pool->getMemoryPoolIndex();
    if (canHoldPoolIndex(targetIndex)) {
        return true;
    }
    return false;
}

int igMallocMemoryPool::getMemoryBlockMemoryPoolIndex(const void *mem)
{
    if (mem == 0) {
        return -1;
    }
    igArenaChunk *chunk = mem2chunk(mem);
    if (chunk == 0) {
        return -1;
    }
    return chunk->getMemoryPoolIndex();
}

bool igMallocMemoryPool::isActive() const
{
    return _isActive;
}

/* Gets a block from the system's allocator that the pool's options name. Before the chunk is a word that nothing uses: it
 * puts the memory behind the header of one word on a multiple of 8. */
void *igMallocMemoryPool::igMalloc_malloc(unsigned int size)
{
    unsigned int overhead = headerBytesFor(size, (unsigned int)_poolIndex >> 1);
    unsigned int total = overhead + size;
    char *block;
    if (isPhysicalAllocator()) {
        block = (char *)igSystemMemoryManager->systemMallocPhysical(total + 4);
    } else if (isPageAllocator()) {
        block = (char *)igSystemMemoryManager->systemMallocPage(total + 4);
    } else {
        block = (char *)igSystemMemoryManager->systemMalloc(total + 4);
    }
    if (block != 0) {
        igArenaChunk *chunk = (igArenaChunk *)(block + 4);
        initBlockHeader(this, chunk, size, 0, false, false);
        return chunk2mem(chunk);
    }
    return 0;
}

/* Gives a block back to the system's allocator that the pool's options name. */
static inline void giveBack(igMallocMemoryPool *pool, char *base, unsigned int size) {
    if (pool->isPhysicalAllocator()) {
        igSystemMemoryManager->systemFreePhysical(base, size);
    } else if (pool->isPageAllocator()) {
        igSystemMemoryManager->systemFreePage(base, size);
    } else {
        igSystemMemoryManager->systemFree(base);
    }
}

/* Gives a block back. Its start is the unused word before the chunk; for a chunk that igMalloc_memalign moved up, the two
 * bytes before the header say how far. */
void igMallocMemoryPool::igMalloc_free(void *mem)
{
    igArenaChunk *chunk = mem2chunk(mem);
    unsigned int size = chunksize(chunk);
    if (chunk->aligned != 0) {
        int off = *(unsigned short *)((char *)chunk - 2);
        char *base = (char *)chunk - off;
        size = size + ((char *)chunk - base);
        giveBack(this, base, size);
    } else {
        char *base = (char *)chunk - 4;
        giveBack(this, base, size + 4);
    }
}

/* Resizes the block of `mem` through the system's allocator. Each block of this pool has an unused word before its
 * chunk, which makes the "4 +" in every size here. The header can grow from 4 to 12 bytes or shrink with the size; the
 * contents then move to where the new header ends. A chunk that was moved up in its block for its alignment cannot be
 * resized in place and is copied to a new one. */
void *igMallocMemoryPool::igMalloc_realloc(void *mem, unsigned int newSize)
{
    char *block;
    unsigned int kept;
    unsigned int newOverhead;
    igArenaChunk *chunk = mem2chunk(mem);
    if (chunk->extended == 0) {
        kept = chunk->size;
    } else {
        kept = chunk->size + (chunk->sizeHigh << SHORT_SIZE_BITS);
    }
    unsigned int total = chunksize(chunk);
    unsigned int oldOverhead = chunkHeaderBytes(chunk);
    unsigned int pool = (unsigned int)_poolIndex >> 1;
    if (newSize >= SHORT_SIZE_LIMIT || pool >= SHORT_POOL_LIMIT) {
        newOverhead = 12;
    } else {
        newOverhead = 4;
    }
    char *base = (char *)chunk - 4;
    unsigned int allocationSize = newSize + (newOverhead + 4);
    /* A header that shrinks: the contents must still fit where they are until they are moved. */
    if (newOverhead + 4 < oldOverhead + 4) {
        allocationSize += oldOverhead - newOverhead;
    }
    if (chunk->aligned != 0) {
        void *moved = igMalloc_malloc(newSize);
        if (moved != 0) {
            memcpy(moved, mem, kept < newSize ? kept : newSize);
            igMalloc_free(mem);
        }
        return moved;
    }
    if (isPhysicalAllocator()) {
        block = (char *)igSystemMemoryManager->systemReallocPhysical(base, allocationSize, total + 4);
    } else if (isPageAllocator()) {
        block = (char *)igSystemMemoryManager->systemReallocPage(base, allocationSize, total + 4);
    } else {
        block = (char *)igSystemMemoryManager->systemRealloc(base, allocationSize);
    }
    if (block == 0) {
        return 0;
    }
    if (newOverhead + 4 != oldOverhead + 4) {
        memmove(block + (newOverhead + 4), block + (oldOverhead + 4), kept < newSize ? kept : newSize);
    }
    chunk = (igArenaChunk *)(block + 4);
    initChunk(chunk, (unsigned int)_poolIndex >> 1, newSize, 0, false, false, false);
    return chunk2mem(chunk);
}

void *igMallocMemoryPool::igMalloc_memalign(unsigned int alignment, unsigned int size)
{
    char *block;
    unsigned int minimum = _alignment;
    alignment = minimum < alignment ? alignment : minimum;
    if (alignment <= 3) {
        alignment = 4;
    }
    unsigned int total = size + alignment;
    unsigned int overhead = headerBytesFor(size, (unsigned int)_poolIndex >> 1);
    total += overhead;
    if (isPhysicalAllocator()) {
        block = (char *)igSystemMemoryManager->systemMallocPhysical(total);
    } else if (isPageAllocator()) {
        block = (char *)igSystemMemoryManager->systemMallocPage(total);
    } else {
        block = (char *)igSystemMemoryManager->systemMalloc(total);
    }
    if (block == 0) {
        return 0;
    }
    char *start = (char *)((unsigned int)(block + alignment) & ~(alignment - 1)) - overhead;
    if (!(start > block)) {
        start += alignment;
    }
    ((short *)start)[-1] = start - block;
    igArenaChunk *chunk = (igArenaChunk *)start;
    initChunk(chunk, getMemoryPoolIndex() >> 1, size, 0, alignment != 0, false, false);
    return chunk2mem(chunk);
}
}
}
