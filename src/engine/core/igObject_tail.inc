namespace Gap {
namespace Core {

void igMemoryPool::__bootstrapDestruct()
{
    igObject::__bootstrapDestruct();
}

void *igMemoryPool::operator new(unsigned int cSize, unsigned int allocSize, igMemoryPool *mp)
{
    return ::malloc(allocSize + cSize);
}

void igMemoryPool::operator delete(void *mem)
{
    ::free(mem);
}

igAllocationFailureCallback igMemoryPool::_allocationFailureCallback;

int igMemoryPool::allocationFailure(unsigned int requestSize, int retryCount)
{
    if (_allocationFailureCallback != 0) {
        return _allocationFailureCallback();
    }
    return retryCount == 4;
}

bool igMemoryPool::_defaultUpdateStatistics = 1;

void igMemoryPool::initDefaults()
{
    _updateStatistics = _defaultUpdateStatistics;
    addMemoryPool(this);
}

void igMemoryPool::releaseDefaults()
{
    removeMemoryPool(this);
}

igMemoryPool *igMemoryPool::getDefaultMemoryPool()
{
    return igGetMemoryPool(kIGMemoryPoolHandleDefaultID);
}

igMemoryPool *igMemoryPool::getCurrentMemoryPool()
{
    return igGetMemoryPool(kIGMemoryPoolHandleCurrentID);
}

igMemoryPool *igMemoryPool::getNonTrackedMemoryPool()
{
    return igGetMemoryPool(kIGMemoryPoolHandleNonTrackedID);
}

igMemoryDictionary *igMemoryPool::_memoryDictionary;

void igMemoryPool::setMemoryDictionary(igMemoryDictionary *memoryDictionary)
{
    igMemoryDictionary *current = _memoryDictionary;
    if (current != memoryDictionary) {
        if (current != 0) {
            _memoryDictionary = 0;
            current->deactivate();
            current->release();
        }
        _memoryDictionary = memoryDictionary;
    }
}

igResult igMemoryPool::findMemoryDirectoryEntry(void *address, igMemoryPool *&pool)
{
    int poolIndex;
    if (_memoryDictionary != 0) {
        if (_memoryDictionary->find(address, poolIndex) == g_resultSuccess) {
            pool = getMemoryPoolByIndex(poolIndex);
            if (pool != 0) {
                return g_resultSuccess;
            }
        }
    }
    pool = 0;
    return g_resultFailure;
}

/* The directory is made with its first entry, sized by the registry's `memoryDictionarySize`. */
igResult igMemoryPool::addMemoryDirectoryEntry(void *address, igMemoryPool *pool)
{
    int dictionarySize;
    if (_memoryDictionary == 0) {
        dictionarySize = 0x1000;
        ArkCore->getRegistry()->getValue(2, "memoryDictionarySize", dictionarySize, 0x1000, 0);
        _memoryDictionary = igMemoryDictionary::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleNonTracked));
        _memoryDictionary->setCapacity(dictionarySize);
        _memoryDictionary->activate();
        setMemoryDictionary(_memoryDictionary);
    }
    return _memoryDictionary->add(address, pool->getMemoryPoolIndex());
}

igResult igMemoryPool::removeMemoryDirectoryEntry(void *address, igMemoryPool *pool)
{
    if (_memoryDictionary != 0) {
        return _memoryDictionary->remove(address);
    }
    return g_resultFailure;
}

/* A pool goes at the end of its list until that holds 31, then into the first slot a removed pool left. Its index is
 * the position in the list times two, plus one for a pool of raw memory. */
void igMemoryPool::addMemoryPool(igMemoryPool *memPool)
{
    igInternalMemoryPoolList *list;
    int position;
    int isRaw;

    if (!memPool->usesRawMemory()) {
        list = _MemoryPools;
        position = list->getCount();
        isRaw = 0;
    } else {
        isRaw = 1;
        list = _RawMemoryPools;
        position = list->getCount();
    }
    if (position < 31) {
        list->append(memPool);
    } else {
        position = list->find(0);
        if (position == -1) {
            position = list->getCount();
            list->append(memPool);
        } else {
            list->set(position, memPool);
        }
    }
    isRaw = isRaw + (position * 2);
    memPool->setMemoryPoolIndex(isRaw);
}

void igMemoryPool::removeMemoryPool(igMemoryPool *memPool)
{
    int position;

    if (!memPool->usesRawMemory()) {
        position = _MemoryPools->find(memPool);
        if (position >= 0) {
            _MemoryPools->set(position, 0);
        }
    } else {
        position = _RawMemoryPools->find(memPool);
        if (position >= 0) {
            _RawMemoryPools->set(position, 0);
        }
    }
}

/* The active pool holding `mem`: the pools of raw memory are asked first, the newest of each list first. */
igMemoryPool *igMemoryPool::getContainingMemoryPool(const void *mem)
{
    int i;
    igMemoryPool *pool;
    for (i = _RawMemoryPools->getCount() - 1; i >= 0; i--) {
        pool = _RawMemoryPools->get(i);
        if (pool != 0 && pool->isActive() && pool->contains(mem)) {
            return pool;
        }
    }
    for (i = _MemoryPools->getCount() - 1; i >= 0; i--) {
        pool = _MemoryPools->get(i);
        if (pool != 0 && pool->isActive() && pool->contains(mem)) {
            return pool;
        }
    }
    return 0;
}
}
}

namespace Gap {
namespace Core {

igResult igMemoryPool::setContainingMemoryPool(const void *mem, igMemoryPool *pool)
{
    return g_resultFailure;
}

bool igMemoryPool::isReassignable(igMemoryPool *pool)
{
    return 0;
}

int igMemoryPool::getMemoryBlockMemoryPoolIndex(const void *mem)
{
    return -1;
}
}
}

