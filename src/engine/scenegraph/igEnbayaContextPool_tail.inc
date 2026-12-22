namespace Gap {
namespace Sg {

static inline const char *textOf(const igStringObjRef &string) {
    const char *text = (const char *)string->_buffer;
    return text == 0 ? g_stringObjEmptyText : text;
}

/* The registry's enbayaContextPool<bones> keys give the number of contexts to prepare for that many bones. */
void igEnbayaContextPool::resetFields(int flag) {
    igObject::resetFields(flag);
    igRegistry *registry = (igRegistry *)g_objectSystem->configRegistry;
    igMemoryPoolView *pool = getMemoryPool();
    pool = g_useOwnerAllocator != 0 ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleTemporary);
    igStringObjRef text((igStringObj *)igStringObj_Create((int)pool));
    int i;
    int keyCount = registry->getKeyCount(7);
    for (i = 0; i < keyCount; i++) {
        if (registry->getKeyName(7, i, text)) {
            int capacity = 0;
            if (registry->getValue(7, textOf(text), capacity, 0, 0)) {
                int boneCount = 0;
                if (sscanf(textOf(text), "enbayaContextPool%d", &boneCount) == 1 && boneCount >= 0 && capacity >= 0) {
                    setCapacity(boneCount, capacity);
                }
            }
        }
    }
}

void igEnbayaContextPool::destructFields() {
    int i;
    int poolCount = _poolList->_count;
    for (i = 0; i < poolCount; i++) {
        igPointerList *contexts = getPool(i);
        _freeIndexList->set(i, 0);
        int j;
        int contextCount = contexts->getCount();
        for (j = 0; j < contextCount; j++) {
            void *context = contexts->get(j);
            igMemoryPoolView *memoryPool = getMemoryPool();
            memoryPool->Free(context);
        }
    }
    igObject::destructFields();
}

PgAnimationContextImp *igEnbayaContextPool::allocate(unsigned int boneCount) {
    int i;
    int poolIndex;
    igDataList *list;
    int count;
    int contextIndex;
    /* matching construct: variant sweep — one igDataList local walks the bone counts and then holds the pools for the
     * growing call, which gives the free list the register before the pool list */
    list = _boneCountList;
    count = list->_count;
    for (i = 0; i < count; i++) {
        if (boneCount == ((unsigned int *)list->_data)[i]) {
            poolIndex = i;
            goto found;
        }
    }
    poolIndex = -1;
found:
    if (poolIndex == -1) {
        appendPool(boneCount);
        poolIndex = _poolList->_count - 1;
    }
    contextIndex = _freeIndexList->get(poolIndex);
    if (contextIndex >= ((igPointerList **)((igDataList *)_poolList.p)->_data)[poolIndex]->_count) {
        list = (igDataList *)_poolList.p;
        setCapacity(boneCount, ((igPointerList **)list->_data)[poolIndex]->_count + 1);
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
    /* matching construct: dead read — an unused read of the pool beside the swap's: two reads of it in one block
     * give the pool list's element array its own common-subexpression temporary in the first round, so the shared
     * poolIndex * 4 gets the lower register (retail's t1/t0); the read itself is gone before code generation */
    igPointerList *unused = getPool(poolIndex);
    getPool(poolIndex)->swap(freeIndex - 1, contextIndex);
    _freeIndexList->set(poolIndex, freeIndex - 1);
}

/* The pool grows to hold `count` contexts: capacity first, then the count. */
static inline void reserveContexts(igPointerList *pool, int count) {
    pool->setCapacity(count);
    pool->setCount(count);
}

/* Adds an empty pool for {boneCount} bones unless there is one. */
void igEnbayaContextPool::appendPool(unsigned int boneCount) {
    if (_boneCountList->find(boneCount) == -1) {
        igSmartPointer<igPointerList> contexts((igPointerList *)igPointerList_Create((int)getMemoryPool()));
        ((igObjectList *)_poolList.p)->append(contexts);
        _boneCountList->append(boneCount);
        _freeIndexList->append(0);
    }
}

/* Grows the pool to {capacity} contexts, built in 16-byte aligned blocks. */
void igEnbayaContextPool::setPoolCapacity(igPointerList *pool, unsigned int boneCount, unsigned int capacity) {
    unsigned int count = pool->_count;
    if (count < capacity) {
        reserveContexts(pool, capacity);
        for (unsigned int i = count; i < capacity; i++) {
            int size = PgAnimationContextImp::getSize(boneCount);
            PgAnimationContextImp *context = PgAnimationContextImp::create(getMemoryPool()->AllocateAligned(size, 16), boneCount);
            pool->set(i, context);
        }
    }
}

void igEnbayaContextPool::setCapacity(unsigned int boneCount, unsigned int capacity) {
    appendPool(boneCount);
    int poolIndex = _boneCountList->find(boneCount);
    if (poolIndex == -1) {
        appendPool(boneCount);
        poolIndex = _poolList->_count - 1;
    }
    setPoolCapacity(getPool(poolIndex), boneCount, capacity);
}
}
}
