namespace Gap {
namespace Core {

int igMemoryPool::getMemoryPoolIndex()
{
    return getMemoryPoolIndex(this);
}

void igMemoryPool::setMemoryPoolIndex(int index)
{

}
}
}

namespace Gap {
namespace Core {

/* A pool's index: its position in its list times two, plus one for a pool of raw memory (an odd index). While the
 * object system is down it is 0. */
int igMemoryPool::getMemoryPoolIndex(igMemoryPool *memPool)
{
    if (g_objectSystem->active && !memPool->usesRawMemory()) {
        return (unsigned int)_MemoryPools->find(memPool) << 1;
    }
    unsigned char none = 0;
    if (g_objectSystem->active) {
        return ((unsigned int)_RawMemoryPools->find(memPool) << 1) | 1;
    }
    return none;
}

igMemoryPool *igMemoryPool::getMemoryPoolByIndex(int index)
{
    if (index & 1) {
        return _RawMemoryPools->get(index >> 1);
    }
    return _MemoryPools->get(index >> 1);
}
}
}

namespace Gap {
namespace Core {

void igMemoryPool::loadPoolMemoryMap(igPointerList *memoryMap)
{

}
}
}

namespace Gap {
namespace Core {

void igMemoryPool::loadAllPoolMemoryMap(igPointerList *memoryMap)
{
    int i;
    igMemoryPool *pool;

    for (i = _RawMemoryPools->getCount() - 1; i >= 0; i--) {
        pool = _RawMemoryPools->get(i);
        if (pool != 0 && pool->isActive()) {
            pool->loadPoolMemoryMap(memoryMap);
        }
    }
    for (i = _MemoryPools->getCount() - 1; i >= 0; i--) {
        pool = _MemoryPools->get(i);
        if (pool != 0 && pool->isActive()) {
            pool->loadPoolMemoryMap(memoryMap);
        }
    }
}
}
}

namespace Gap {
namespace Core {

igResult igMemoryPool::setPreSize(unsigned int bytes)
{
    return g_resultFailure;
}

unsigned int igMemoryPool::getPreSize() const
{
    return 0;
}

igResult igMemoryPool::configureFromInfo(igMemoryPoolInfo *memoryPoolInfo)
{
    Gap::Core::igMemoryPoolInfo *info = (Gap::Core::igMemoryPoolInfo *)(void *)memoryPoolInfo;
    igResult discarded;
    int maxSize;

    maxSize = info->_maxSize;
    if (maxSize != 0) {
        discarded = setMaxSize((long long)maxSize);
    }
    return g_resultSuccess;
}
}
}

