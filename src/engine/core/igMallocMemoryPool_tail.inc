namespace Gap {
namespace Core {

igResult igMallocMemoryPool::configureFromInfo(igMemoryPoolInfo *memoryPoolInfo)
{
    igResult result;
    result = igMemoryPool::configureFromInfo(memoryPoolInfo);
    const char *messages = memoryPoolInfo->getReleaseMessages();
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
        igSmartPointer<igSemaphore> semaphore(igSemaphore::_instantiateFromPool(getMemoryPool()));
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
    void *p = memoryOperation(0, total, _alignment);
    if (p != 0) {
        if (total != 0) {
            if (isFillMemory() || !isZeroMemory()) {
                memset(p, 0, total);
            }
        }
    }
    return p;
}

void *igMallocMemoryPool::callocAligned(int elementCount, int elementSize, unsigned short alignment)
{
    int bytes;
    void *block;
    int options;

    bytes = elementCount * elementSize;
    block = memoryOperation(0, bytes, alignment);
    if (block != 0) {
        if (bytes != 0) {
            options = _poolOptionFlags;
            if (hasPoolOption(options, 2) || !hasPoolOption(options, 4)) {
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

/* Gang allocation: one system block carries every requested block. The block starts with its own
 * byte count; each member is a GangRecord followed by a tagged header and the payload. */
igResult igMallocMemoryPool::gangAlloc(int n, unsigned int *size, void **array)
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
                if (_messageLevel > 0) {
                    if ((unsigned)(total + (int)_localNetAllocated) > _maxSize && _messageLevel > 0) {
                        igReportError((const char *)"igMallocMemoryPool(E98): Maximum memory size limit of %d bytes reached.  %d bytes already allocated.", (int)_maxSize, (int)_localNetAllocated);
                    }
                }
            } else if (_messageLevel >= 3) {
                igReportNotice((const char *)"igMallocMemoryPool[%d](E100) - refused request of %d bytes\nPool has already allocated %u bytes of maximum %u bytes\n", _poolIndex, size, (int)_localNetAllocated, (int)_maxSize);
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

void igMallocMemoryPool::gangFree(unsigned int n, void **array)
{
    char *record = padRecord(blockHeader((char *)*array));
    _localFreeCount += *(unsigned short *)(record + 2);
    _localNetAllocationCount -= n;
    free((char *)((int)record - 4) - 4);
}

void igMallocMemoryPool::resetFields(int flag)
{
    igObject::resetFields(flag);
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
    _maxSize = (long long)(unsigned __int128)(unsigned long long)-1LL;
    _size = 0;
    _alignment = 1;
    _eventTracker = 0;
    _isActive = false;
    _instanceCount++;
    _allocationLock = 0;
    _messageLevel = kErrorMessages;
    _poolOptionFlags = 12;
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

/* The malloc pool's allocate / reallocate / free core: size -1 frees `block`; otherwise the block is
 * (re)allocated from the system allocator, with the out-of-memory hook given a chance to make room
 * before the maximum size refuses the request. With the sentinel option every block carries a head
 * sentinel after `headBytes` of padding (the padding's size is kept in the word before it) and a
 * tail sentinel in the last word of its chunk. */
void *igMallocMemoryPool::memoryOperation(void *oldMem, int newSize, unsigned short alignment)
{
    int newBytes;
    int total;
    bool moved;
    int oldHeadBytes;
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
    if (isAssertOnMemoryOperation()) {
        if (_messageLevel >= 2) {
            igReport_Warning("igMallocMemoryPool(E110): Assert-on-memory-operation is in effect and %s was requested.", (newSize == -1 && oldMem == 0) ?"a deallocation" :"an allocation");
        }
        if (allocationFailure(newSize, 4) == 0) {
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
        if (newSize == -1) {
            result = 0;
            if (oldMem != 0) {
                if (sentinelBytes != 0) {
                    unsigned head = ((unsigned *)oldMem)[-1];
                    if (head == 0xAAAAAAAF) {
                        int offset = ((int *)oldMem)[-2];
                        oldMem = (char *)oldMem - offset;
                        oldSentinelBytes = offset + 4;
                        h = (igArenaChunk *)blockHeader((char *)oldMem);
                        unsigned tail = *(unsigned *)((char *)h + chunkBytes(h) - 4);
                        if (tail != 0xBBBBBBBF && _messageLevel >= 1) {
                            igReportError("igMallocMemoryPool::free(E88): Bad tail sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", (char *)oldMem + 8, 0xBBBBBBBF, tail);
                        }
                    } else if (_messageLevel >= 1) {
                        igReportError("igMallocMemoryPool::free(E89): Bad head sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", oldMem, 0xAAAAAAAF, head);
                    }
                } else if (((unsigned *)oldMem)[-1] == 0xAAAAAAAF) {
                    int offset = ((int *)oldMem)[-2];
                    if (offset > 0x100010) {
                        if (_messageLevel >= 1) {
                            igReportError("igMallocMemoryPool::free(E107): Bad head sentinel off.  Offset 0x%x.", (char *)oldMem + 8, offset);
                        }
                        unlock();
                        return 0;
                    }
                    oldMem = (char *)oldMem - offset;
                    oldSentinelBytes = offset + 4;
                    h = (igArenaChunk *)blockHeader((char *)oldMem);
                    unsigned tail = *(unsigned *)((char *)h + chunkBytes(h) - 4);
                    if (tail != 0xBBBBBBBF && _messageLevel >= 1) {
                        igReportError("igMallocMemoryPool::free(E108): Bad tail sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", (char *)oldMem + 8, 0xBBBBBBBF, tail);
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
                if (_poolIndex != chunkPoolIndex(h) && _messageLevel >= 1) {
                    igReportError("igMallocMemoryPool::free(E112): Attempt to free user block 0x%08x from pool[%d] with pool[%d].", oldMem, chunkPoolIndex(h), _poolIndex);
                }
                if (isFillMemory()) {
                    memset(oldMem, 0xFD, payloadSize(h));
                }
                if (h->marked) {
                    GangRecord *record = (GangRecord *)padRecord(blockHeader((char *)oldMem));
                    GangRecord *first = record;
                    unsigned short offset = record->offset;
                    if (offset) {
                        first = (GangRecord *)((char *)record - offset);
                    }
                    if (first->count == 0 && _messageLevel >= 3) {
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
            } else if (_messageLevel >= 3) {
                igReportNotice("igMallocMemoryPool::free(E90) - Invalid memory block 0x%x.\n", _poolIndex, oldMem);
            }
            break;
        }
        if ((unsigned int)(newSize + (int)_localNetAllocated) > _maxSize) {
            if (allocationFailure(newSize, 1) != 0) {
                continue;
            }
            if (isAssertOnMaxSizeReached()) {
                if (_messageLevel >= 1) {
                    if ((unsigned int)(newSize + (int)_localNetAllocated) > _maxSize && _messageLevel >= 1) {
                        igReportError("igMallocMemoryPool(E101): Maximum memory size limit of %d bytes reached.  %d bytes already allocated.", (int)_maxSize, (int)_localNetAllocated);
                    }
                }
            } else if (_messageLevel >= 3) {
                igReportNotice("igMallocMemoryPool::memoryOperation[%d](E91) - Operation refused request of %d bytes\nPool has already allocated %u bytes of maximum %u bytes\n", _poolIndex, newSize, (int)_localNetAllocated, (int)_maxSize);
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
                    unsigned tail = *(unsigned *)((char *)h + chunkBytes(h) - 4);
                    if (tail != 0xBBBBBBBF && _messageLevel >= 1) {
                        igReportError("igMallocMemoryPool::realloc(E92): Bad tail sentinel.  Address 0x%x, expected 0x%x, got 0x%x.", (char *)oldMem + oldHeadBytes, 0xBBBBBBBF, tail);
                    }
                } else {
                    h = (igArenaChunk *)blockHeader((char *)oldMem);
                    if (getMemoryPoolByIndex(chunkPoolIndex(h)) != this) {
                        if (_messageLevel >= 1) {
                            igReportError("igMallocMemoryPool::realloc(E109): Invalid memory block header.  Address 0x%x.", oldMem);
                        }
                        unlock();
                        return 0;
                    }
                }
            } else {
                h = (igArenaChunk *)blockHeader((char *)oldMem);
            }
            if (_poolIndex != chunkPoolIndex(h) && _messageLevel >= 1) {
                igReportError("igMallocMemoryPool::free(E113): Attempt to free user block 0x%08x from pool[%d] with pool[%d].", oldMem, chunkPoolIndex(h), _poolIndex);
            }
            oldSize = payloadSize(h) - oldSentinelBytes;
            oldBytes = chunkBytes(h);
            if (alignment <= 8 && oldSentinelBytes == sentinelBytes && (unsigned)oldMem % alignment == 0 && !h->relocated) {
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
            newHeader = (igArenaChunk *)blockHeader(fresh);
            newBytes = chunkBytes(newHeader);
            if (_messageLevel >= 1) {
                if (total != payloadSize(newHeader) && _messageLevel >= 1) {
                    igReportError("igMallocMemoryPool: Invalid or corrupted block at 0x%x - %s", newHeader,"(E65) Software error - unexpected block size.");
                }
            }
            if (alignment) {
                if (_messageLevel >= 1) {
                    if (((unsigned)fresh & (alignment - 1)) != 0 && _messageLevel >= 1) {
                        igReportError("(E1) Software error - igMallocMemoryPool::memoryOperation(0x%x, 0x%x) didn't align:  0x%x\n", alignment, total, fresh);
                    }
                }
            }
            if (oldMem != 0) {
                if (moved) {
                    memcpy(fresh + headBytes, (char *)oldMem + oldHeadBytes, oldSize > newSize ? newSize : oldSize);
                    if (isFillMemory()) {
                        memset(oldMem, 0xFD, payloadSize(h));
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
                igReportNotice("igMallocMemoryPool::memoryOperation[%d](E94) - Operation failed on request of %d bytes\n", _poolIndex, newSize);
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

bool igMallocMemoryPool::contains(const void *mem) const
{
    igArenaChunk *chunk = (igArenaChunk *)((char *)mem - 4);
    int index;
    if (((TaggedTailByte *)((char *)mem - 1))->extended == 1) {
        chunk = (igArenaChunk *)((char *)mem - 12);
    }
    if (chunk == 0) {
        return false;
    }
    if (chunk->big == 0) {
        index = chunk->poolLow * 2;
    } else {
        index = (chunk->poolLow + (chunk->poolHigh << 5)) * 2;
    }
    return getMemoryPoolByIndex(index) == this;
}

bool igMallocMemoryPool::implementsGetMemorySize() const
{
    return 1;
}

unsigned int igMallocMemoryPool::getMemorySize(const void *mem) const
{
    igArenaChunk *hdr;

    hdr = (igArenaChunk *)((char *)mem - 4);
    if (hdr->big == 1) {
        hdr = (igArenaChunk *)((char *)mem - 0xC);
    }
    if (hdr == 0) {
        return 0;
    }
    if (hdr->big == 0) {
        return hdr->size;
    }
    return hdr->size + (hdr->sizeHigh << 0x13);
}

void igMallocMemoryPool::displayPoolStatistics(const char *label)
{
    char buf[64];
    char *name;
    if (label != 0 && label[0] != 0) {
        igReport_Printf("%s:\n");
        igReport_Flush();
    }
    if (g_objectSystem->metaEnumList != 0) {
        name = igMetaEnum_GetValueName(buf, 64, _messageLevel, (int)getMessageLevelMetaEnum());
    } else {
        name = ((char *)"");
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
        igReport_Printf("    Total allocated:                      %u\n    Total freed:                          %u\n    Net allocated:                        %u\n    Net allocated high:                   %u\n    Total allocated with overhead:        %u\n    Total freed with overhead:            %u\n    Net allocated with overhead:          %u\n    Net allocated high with overhead:     %u\n    Total allocation count:               %u\n    Total free count:                     %u\n    Net allocation count:                 %u\n    Net allocation count high:            %u\n    Max size limit:                       %u\n    Message Level:                        %s\n", (int)allocated, (int)freed, (int)netAllocated, (int)netAllocatedHigh, (int)allocatedWithOverhead, (int)freedWithOverhead, (int)netWithOverhead, (int)netWithOverheadHigh, (int)allocationCount, (int)freeCount, (int)netCount, (int)netCountHigh, (int)getPoolSize(), name);
    }
    igReport_Flush();
}

igEventTracker *igMallocMemoryPool::getEventTracker()
{
    return _eventTracker;
}

void igMallocMemoryPool::setEventTracker(igEventTracker *eventTracker)
{
    if (eventTracker == 0 || ((igObject *)eventTracker)->getMemoryPool() != this) {
        _eventTracker = eventTracker;
    }
}

void igMallocMemoryPool::dump(unsigned int bytesPerGrouping, unsigned int groupingsPerLine, unsigned int digitsOfAddr, const char *filename)
{
    const char *message;
    lock();
    message = "The method dump() has no meaning for an igMallocMemoryPool\n";
    if (filename != 0) {
        igSmartPointer<igFile> file(igFile::_instantiateFromPool(getMemoryPool()));
        if (file.p->fopen(filename, "w") == 0) {
            if (_messageLevel >= 2) {
                igReport_Warning("igMallocMemoryPool::dump() Could not open file (%s) for output\n", filename);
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

igResult igMallocMemoryPool::setContainingMemoryPool(const void *mem, igMemoryPool *pool)
{
    int targetIndex = pool->getMemoryPoolIndex();
    igArenaChunk *chunk;
    int index;
    if (canHoldPoolIndex(targetIndex)) {
        chunk = (igArenaChunk *)((char *)mem - 4);
        if (((TaggedTailByte *)((char *)mem - 1))->extended == 1) {
            chunk = (igArenaChunk *)((char *)mem - 12);
        }
        index = pool->getMemoryPoolIndex() >> 1;
        chunk->poolLow = index;
        if (chunk->big == 1) {
            chunk->poolHigh = index >> 5;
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
    igArenaChunk *chunk;
    if (mem == 0) {
        return -1;
    }
    chunk = (igArenaChunk *)((char *)mem - 4);
    if (((TaggedTailByte *)((char *)mem - 1))->extended == 1) {
        chunk = (igArenaChunk *)((char *)mem - 12);
    }
    if (chunk == 0) {
        return -1;
    }
    if (chunk->big == 0) {
        return chunk->poolLow * 2;
    }
    return (chunk->poolLow + (chunk->poolHigh << 5)) * 2;
}

bool igMallocMemoryPool::isActive() const
{
    return _isActive;
}

void *igMallocMemoryPool::igMalloc_malloc(unsigned int size)
{
    unsigned overhead;
    unsigned total;
    void *block;
    igArenaChunk *h;
    int id;
    unsigned end;
    unsigned aligned;
    unsigned slot = (unsigned)_poolIndex >> 1;
    if (size >= 0x80000 || slot >= 32) {
        overhead = 12;
    } else {
        overhead = 4;
    }
    total = overhead + size;
    if (isPhysicalAllocator()) {
        block = (g_activeSystemAllocator)->AllocateAligned(total + 4);
    } else if (isPageAllocator()) {
        block = (g_activeSystemAllocator)->AllocateSized(total + 4);
    } else {
        block = (g_activeSystemAllocator)->Allocate(total + 4);
    }
    if (block != 0) {
    h = (igArenaChunk *)&((int *)block)[1];
    id = getMemoryPoolIndex() >> 1;
    h->poolLow = id;
    h->relocated = 0;
    h->marked = 0;
    h->used = 0;
    if (size >= 0x80000 || id >= 32) {
        h->sizeHigh = size >> 19;
        h->poolHigh = id >> 5;
        h->big = 1;
        h->extraBig = 1;
        h->extraUsed = 0;
        h->extraMarked = 0;
        h->extraTag = 0;
        aligned = (size + 3) & ~3;
        end = aligned + 12;
    } else {
        h->big = 0;
        aligned = (size + 3) & ~3;
        end = aligned + 4;
    }
    h->words = ((end - aligned) >> 2) - 1;
    h->size = size;
    return (char *)h + (h->big == 0 ? 4 : 12);
    }
    return 0;
}

void igMallocMemoryPool::igMalloc_free(void *mem)
{
    igArenaChunk *h = (igArenaChunk *)((char *)mem - 4);
    unsigned size;
    if (((TaggedTailByte *)((char *)mem - 1))->extended == 1) {
        h = (igArenaChunk *)((char *)mem - 12);
    }
    size = h->size;
    if (h->big == 1) {
        size = size + (h->sizeHigh << 19);
    }
    size = (size + 3) & ~3;
    size = size + (h->words + 1) * 4;
    if (h->relocated != 0) {
        int off = *(unsigned short *)((char *)h - 2);
        char *base = (char *)h - off;
        size = size + ((char *)h - base);
        if (isPhysicalAllocator()) {
            g_activeSystemAllocator->FreeAligned(base, size);
        } else if (isPageAllocator()) {
            g_activeSystemAllocator->FreeSized(base, size);
        } else {
            g_activeSystemAllocator->Free(base);
        }
    } else {
        char *base = (char *)h - 4;
        if (isPhysicalAllocator()) {
            g_activeSystemAllocator->FreeAligned(base, size + 4);
        } else if (isPageAllocator()) {
            g_activeSystemAllocator->FreeSized(base, size + 4);
        } else {
            g_activeSystemAllocator->Free(base);
        }
    }
}

void *igMallocMemoryPool::igMalloc_realloc(void *mem, unsigned int newSize)
{
    igArenaChunk *h;
    unsigned end;
    unsigned aligned;
    int big;
    char *base;
    char *block;
    unsigned kept;
    unsigned total;
    unsigned index;
    unsigned newOverhead;
    unsigned slot;
    unsigned allocationSize;
    unsigned oldOverhead;
    unsigned used;
    igArenaChunk *fresh;
    h = (igArenaChunk *)((char *)mem - 4);
    if (((TaggedTailByte *)((char *)mem - 1))->extended == 1) {
        h = (igArenaChunk *)((char *)mem - 12);
    }
    big = h->big;
    if (big == 0) {
        used = h->size;
        kept = used;
    } else {
        used = h->size;
        kept = used + (h->sizeHigh << 19);
    }
    if (big == 1) {
        used += h->sizeHigh << 19;
    }
    used = (used + 3) & ~3;
    total = used + (h->words + 1) * 4;
    oldOverhead = big == 0 ? 4 : 12;
    slot = (unsigned)_poolIndex >> 1;
    if (newSize >= 0x80000 || slot >= 32) {
        newOverhead = 12;
    } else {
        newOverhead = 4;
    }
    base = (char *)h - 4;
    allocationSize = newSize + (newOverhead + 4);
    if (newOverhead + 4 < oldOverhead + 4) {
        allocationSize += oldOverhead - newOverhead;
    }
    if (h->relocated != 0) {
        char *moved = (char *)igMalloc_malloc(newSize);
        if (moved != 0) {
            memcpy(moved, (char *)mem, kept < newSize ? kept : newSize);
            igMalloc_free((unsigned char *)(char *)mem);
        }
        return moved;
    }
    if (isPhysicalAllocator()) {
        block = (char *)g_activeSystemAllocator->ReallocateAligned(base, allocationSize, total + 4);
    } else if (isPageAllocator()) {
        block = (char *)g_activeSystemAllocator->ReallocateSized(base, allocationSize, total + 4);
    } else {
        block = (char *)g_activeSystemAllocator->Reallocate(base, allocationSize);
    }
    if (block == 0) {
        return 0;
    }
    if (newOverhead + 4 != oldOverhead + 4) {
        memmove(block + (newOverhead + 4), block + (oldOverhead + 4), kept < newSize ? kept : newSize);
    }
    fresh = (igArenaChunk *)(block + 4);
    index = (unsigned)_poolIndex >> 1;
    fresh->poolLow = index;
    fresh->relocated = 0;
    fresh->marked = 0;
    fresh->used = 0;
    if (newSize >= 0x80000 || index >= 32) {
        fresh->sizeHigh = newSize >> 19;
        fresh->poolHigh = index >> 5;
        fresh->big = 1;
        fresh->extraBig = 1;
        fresh->extraUsed = 0;
        fresh->extraMarked = 0;
        fresh->extraTag = 0;
        aligned = (newSize + 3) & ~3;
        end = aligned + 12;
    } else {
        fresh->big = 0;
        aligned = (newSize + 3) & ~3;
        end = aligned + 4;
    }
    fresh->words = ((end - aligned) >> 2) - 1;
    fresh->size = newSize;
    return (char *)fresh + (fresh->big == 0 ? 4 : 12);
}

void *igMallocMemoryPool::igMalloc_memalign(unsigned int alignment, unsigned int size)
{
    unsigned overhead;
    unsigned total;
    char *block;
    char *p;
    igArenaChunk *h;
    int id;
    unsigned end;
    unsigned aligned;
    unsigned slot;
    unsigned minimum = _alignment;
    alignment = minimum < alignment ? alignment : minimum;
    if (alignment <= 3) {
        alignment = 4;
    }
    slot = (unsigned)_poolIndex >> 1;
    total = size + alignment;
    if (size >= 0x80000 || slot >= 32) {
        overhead = 12;
    } else {
        overhead = 4;
    }
    total += overhead;
    if (isPhysicalAllocator()) {
        block = (char *)(g_activeSystemAllocator)->AllocateAligned(total);
    } else if (isPageAllocator()) {
        block = (char *)(g_activeSystemAllocator)->AllocateSized(total);
    } else {
        block = (char *)(g_activeSystemAllocator)->Allocate(total);
    }
    if (block == 0) {
        return 0;
    }
    p = (char *)((unsigned)(block + alignment) & ~(alignment - 1)) - overhead;
    if (!(p > block)) {
        p += alignment;
    }
    ((short *)p)[-1] = p - block;
    h = (igArenaChunk *)p;
    id = getMemoryPoolIndex() >> 1;
    h->poolLow = id;
    h->relocated = alignment != 0;
    h->marked = 0;
    h->used = 0;
    if (size >= 0x80000 || id >= 32) {
        h->sizeHigh = size >> 19;
        h->poolHigh = id >> 5;
        h->big = 1;
        h->extraBig = 1;
        h->extraUsed = 0;
        h->extraMarked = 0;
        h->extraTag = 0;
        aligned = (size + 3) & ~3;
        end = aligned + 12;
    } else {
        h->big = 0;
        aligned = (size + 3) & ~3;
        end = aligned + 4;
    }
    h->words = ((end - aligned) >> 2) - 1;
    h->size = size;
    return (char *)h + (h->big == 0 ? 4 : 12);
}
}
}

