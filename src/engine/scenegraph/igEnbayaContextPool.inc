namespace Gap {
namespace Sg {

/* The registry's enbayaContextPool<bones> keys give the number of contexts to prepare for that many bones. */
void igEnbayaContextPool::userResetFields(bool resetPersistent) {
    igObject::userResetFields(resetPersistent);
    igRegistry *registry = ArkCore->getRegistry();
    igMemoryPool *pool = getMemoryPool();
    pool = g_useOwnerAllocator != 0 ? pool : igGetMemoryPool(kIGMemoryPoolHandleTemporary);
    igStringObjRef text = igStringObj::_instantiateRefFromPool(pool);
    int i;
    int keyCount = registry->getKeyCount(igRegistry::SECTION_SG);
    for (i = 0; i < keyCount; i++) {
        if (registry->getKeyName(igRegistry::SECTION_SG, i, text)) {
            int capacity = 0;
            if (registry->getValue(igRegistry::SECTION_SG, text->getBuffer(), capacity, 0, 0)) {
                int boneCount = 0;
                if (sscanf(text->getBuffer(), "enbayaContextPool%d", &boneCount) == 1 && boneCount >= 0 && capacity >= 0) {
                    setCapacity(boneCount, capacity);
                }
            }
        }
    }
}

void igEnbayaContextPool::userDeallocateFields() {
    int i;
    int poolCount = _poolList->getCount();
    for (i = 0; i < poolCount; i++) {
        igPointerList *contexts = getPool(i);
        _freeIndexList->set(i, 0);
        int j;
        int contextCount = contexts->getCount();
        for (j = 0; j < contextCount; j++) {
            void *context = contexts->get(j);
            igMemoryPool *memoryPool = getMemoryPool();
            memoryPool->free(context);
        }
    }
    igObject::userDeallocateFields();
}

PgAnimationContextImp *igEnbayaContextPool::allocate(unsigned int boneCount) {
    int poolIndex = _boneCountList->find(boneCount);
    if (poolIndex == -1) {
        appendPool(boneCount);
        poolIndex = _poolList->getCount() - 1;
    }
    int contextIndex = _freeIndexList->get(poolIndex);
    if (contextIndex >= _poolList->get(poolIndex)->getCount()) {
        setCapacity(boneCount, _poolList->get(poolIndex)->getCount() + 1);
    }
    PgAnimationContextImp *context = (PgAnimationContextImp *)getPool(poolIndex)->get(contextIndex);
    _freeIndexList->set(poolIndex, contextIndex + 1);
    return context;
}

/* Moves the context to the end of its pool's allocated range, by swapping it with the last allocated one, and shrinks
 * the range by one. */
void igEnbayaContextPool::deallocate(PgAnimationContextImp *context, unsigned int boneCount) {
    int poolIndex = _boneCountList->find(boneCount);
    igPointerList *contexts = getPool(poolIndex);
    int contextIndex = contexts->find(context);
    int freeIndex = _freeIndexList->get(poolIndex);
    /* matching construct: an unused read of the pool beside the swap's: two reads of it in one block
     * give the pool list's element array its own common-subexpression temporary in the first round, so the shared
     * poolIndex * 4 gets the lower register (retail's t1/t0); the read itself is gone before code generation. Without
     * it the function is 4 to 8 bytes shorter; the swap written out is 32 bytes longer */
    igPointerList *unused = getPool(poolIndex);
    getPool(poolIndex)->swap(freeIndex - 1, contextIndex);
    _freeIndexList->set(poolIndex, freeIndex - 1);
}

/* Adds an empty pool for {boneCount} bones unless there is one. */
void igEnbayaContextPool::appendPool(unsigned int boneCount) {
    if (_boneCountList->find(boneCount) == -1) {
        igSmartPointer<igPointerList> contexts = igPointerList::_instantiateRefFromPool(getMemoryPool());
        _poolList->append(contexts);
        _boneCountList->append(boneCount);
        _freeIndexList->append(0);
    }
}

/* Grows the pool to {capacity} contexts, built in 16-byte aligned blocks. */
void igEnbayaContextPool::setPoolCapacity(igPointerList *pool, unsigned int boneCount, unsigned int capacity) {
    unsigned int count = pool->getCount();
    if (count < capacity) {
        pool->setCapacity(capacity);
        pool->setCount(capacity);
        for (unsigned int i = count; i < capacity; i++) {
            int size = PgAnimationContextImp::getSize(boneCount);
            PgAnimationContextImp *context = PgAnimationContextImp::create(getMemoryPool()->mallocAligned(size, 16), boneCount);
            pool->set(i, context);
        }
    }
}

void igEnbayaContextPool::setCapacity(unsigned int boneCount, unsigned int capacity) {
    appendPool(boneCount);
    int poolIndex = _boneCountList->find(boneCount);
    if (poolIndex == -1) {
        appendPool(boneCount);
        poolIndex = _poolList->getCount() - 1;
    }
    setPoolCapacity(getPool(poolIndex), boneCount, capacity);
}
}
}
