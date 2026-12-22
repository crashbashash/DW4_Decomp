igObjectList *g_attrStackManagerAttrMetas;
igNonRefCountedAttrStackManagerList *g_attrStackManagers;

namespace Gap {
namespace Sg {

/* Empties the stack and forgets what was last flushed from it. */
void igAttrStack::customReset()
{
    _count = 0;
    _cachedOverride = -1;
    _lastIncrementalFlushedAttr = _default;
    _hasChangedFromLastIncrementalFlush = false;
    _hasChangedFromRoot = false;
    _cachedRenderPackage = 0;
}

void igAttrStackManager::reset()
{
    if (_numAttrStacks > 0) {
        for (int i = 0; i < _numAttrStacks; i++) {
            getStack(i)->customReset();
        }
        _attrIncrementalUpdateList->removeAll();
        _attrRootUpdateList->removeAll();
        clearLightHandles();
        _updateLightAttrs->removeAll();
        _lightDisableAttrPool->_freeIndex = 0;
    }
}

void igAttrStackManager::userInstantiate(bool fromPersistentObject)
{
    igObject::userInstantiate(fromPersistentObject);
    if (!fromPersistentObject) {
        if (g_attrStackManagers == 0) {
            igMemoryPool *pool = getMemoryPool();
            pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleAttribute);
            g_attrStackManagers = igNonRefCountedAttrStackManagerList::_instantiateFromPool(pool);
        }
        g_attrStackManagers->append(this);
        igRegistry *registry = ArkCore->getRegistry();
        bool simpleLightMgr = _simpleLightMgr;
        registry->getValue(igRegistry::SECTION_SG, "simpleLightManagementState", simpleLightMgr, 0, 0);
        _simpleLightMgr = simpleLightMgr;
    }
}

void igAttrStackManager::userRelease()
{
    g_attrStackManagers->removeByValue(this, 0);
    if (g_attrStackManagers->getCount() == 0) {
        g_attrStackManagers->release();
        g_attrStackManagers = 0;
    }
    igObject::userRelease();
}

void igAttrStackManager::userUnregister()
{
    if (g_attrStackManagerAttrMetas != 0) {
        g_attrStackManagerAttrMetas->release();
    }
    g_attrStackManagerAttrMetas = 0;
}

/* Every manager keeps stacks for a concrete attribute class once it is registered. */
void igAttrStackManager::registerClass(igMetaObject *meta)
{
    if (meta->isOfType(igAttr::getClassTypeSafe()) && !meta->_abstractState) {
        if (g_attrStackManagerAttrMetas == 0) {
            g_attrStackManagerAttrMetas = (igObjectList *)igMetaObjectList::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
        }
        if (g_attrStackManagerAttrMetas->find(meta, 0) < 0) {
            g_attrStackManagerAttrMetas->append(meta);
            if (g_attrStackManagers != 0) {
                const int count = g_attrStackManagers->getCount();
                for (int i = 0; i < count; i++) {
                    g_attrStackManagers->get(i)->registerAttribute(meta);
                }
            }
        }
    }
}

void igAttrStackManager::registerAttribute(igMetaObject *meta) {
    if (_defaultManager != 0 && _capabilityManager != 0) {
        int id = meta->_id;
        if (id >= _attrStackIndexTableSize) {
            _attrStackIndexTableSize = id + 4;
            _attrStackIndexTable = (int *)realloc(_attrStackIndexTable, _attrStackIndexTableSize * 4);
        }
        int units = getLightStackCount(meta);
        if (units <= 0) {
            igSmartPointer<igAttr> def = _defaultManager->getSharedDefaultAttr(meta, 0);
            units = def->getUnitCount(_capabilityManager);
            if (units <= 0) {
                units = 1;
            }
        }
        int first = _numAttrStacks;
        int end = first + units;
        _attrDefaults->setCount(end);
        _attrStacks->setCount(end);
        _attrStackIndexTable[id] = first;
        _numAttrStacks = end;
        for (int i = 0; i < units; i++, first++) {
            igSmartPointer<igAttr> def = _defaultManager->getSharedDefaultAttr(meta, i);
            igSmartPointer<igAttrStack> stack = igAttrStack::_instantiateRefFromPool(getMemoryPool());
            stack->_default = def;
            stack->_popProc = 0;
            stack->_lastIncrementalFlushedAttr = def;
            _attrStacks->set(first, stack);
            _attrDefaults->set(first, def);
        }
    }
}

/* Binds the default and capability managers and rebuilds the stacks of every registered attribute type, one for each unit the
 * type has (a light or texture stage, say); the root type is unused. */
void igAttrStackManager::setup(igMetaObject *rootMeta, igAttrDefaultManager *defaultManager, igCapabilityManager *capabilityManager)
{
    _defaultManager = defaultManager;
    _capabilityManager = capabilityManager;
    reset();
    _attrDefaults->removeAll();
    _attrStacks->removeAll();
    _numAttrStacks = 0;
    int count = g_attrStackManagerAttrMetas->getCount();
    for (int i = 0; i < count; i++) {
        registerAttribute((igMetaObject *)g_attrStackManagerAttrMetas->get(i));
    }
}

/* Appends to the list what has changed since the last flush: with the simple light manager the light states switched since, then
 * the attribute now on top of each stack that was touched, unless it is the one flushed last. */
void igAttrStackManager::flushUpdateAttrsNoReset(igNonRefCountedAttrList *al) {
    igAttr **out;
    int updateCount;    /* the stacks that were touched */
    int start = al->getCount();
    int outCount = 0;
    updateCount = _attrIncrementalUpdateList->getCount();
    int total = updateCount + start;
    if (!_simpleLightMgr) {
        al->setCount(total);
        out = (igAttr **)al->_data + start;
    } else {
        int lightCount = _updateLightAttrs->getCount();
        total = total + lightCount;
        al->setCount(total);
        igAttr **lights = (igAttr **)_updateLightAttrs->_data;
        out = (igAttr **)al->_data + start;
        for (; outCount < lightCount; outCount++) out[outCount] = lights[outCount];
        _updateLightAttrs->_count = 0;
    }
    igIntList *updates = _attrIncrementalUpdateList;
    int *indices = (int *)updates->_data;
    igAttrStackList *stackList = _attrStacks;
    igAttrStack **stacks = (igAttrStack **)stackList->_data;
    for (int i = 0; i < updateCount; i++) {
        igAttrStack *stack = stacks[indices[i]];
        igAttr *attr = stack->getTopOrDefault();
        stack->_hasChangedFromLastIncrementalFlush = 0;
        if (attr != stack->_lastIncrementalFlushedAttr) {
            out[outCount++] = attr;
            stack->_lastIncrementalFlushedAttr = attr;
        }
    }
    total = outCount + start;
    al->setCount(total);
    _attrIncrementalUpdateList->_count = 0;
}

void igAttrStackManager::flushUpdateAttrs(igNonRefCountedAttrList *al) {
    al->_count = 0;
    flushUpdateAttrsNoReset(al);
}

void igAttrStackManager::flushAttrs(igNonRefCountedAttrList *al) {
    int count, outCount;
    igAttr **attrs;
    al->_count = 0;
    count = _attrRootUpdateList->getCount();
    igIntList *next = _nextAttrUpdateList;
    next->setCount(count);
    outCount = 0;
    al->setCount(count);
    int *handles = (int *)_attrRootUpdateList->_data;
    int *nextHandles = (int *)_nextAttrUpdateList->_data;
    attrs = (igAttr **)al->_data;
    igAttrStack **stacks = (igAttrStack **)_attrStacks->_data;
    for (int i = 0; i < count; i++) {
        int handle = handles[i];
        igAttrStack *stack = stacks[handle];
        igAttr *attr = stack->getTopOrDefault();
        if (attr != stack->_default) {
            nextHandles[outCount] = handle;
            attrs[outCount] = attr;
            outCount++;
        } else {
            stack->_hasChangedFromRoot = 0;
        }
    }
    al->setCount(outCount);
    _nextAttrUpdateList->setCount(outCount);
    {
        igSmartPointer<igIntList> swapped(_nextAttrUpdateList);
        _nextAttrUpdateList = _attrRootUpdateList;
        _attrRootUpdateList = swapped;
    }
    _stackChanged = false;
}

void igAttrStackManager::pushLightState(igLightStateAttr *ls, bool override)
{
    int handle;
    igLightAttr *light = ls->getLight();
    if (light == 0) {
        return;
    }
    if (_simpleLightMgr == 1) {
        _updateLightAttrs->append(ls);
        return;
    }
    int index = _lightAttrAddrs->sortedFind(light);
    if (index != -1) {
        handle = getAttrHandle(ls, _lightAttrStackAddrs->get(index));
    } else {
        int offset = _lightAttrAddrs->getCount();
        if (offset >= getMaxLightStateCount()) {
            return;
        }
        index = _lightAttrAddrs->sortedAdd(light);
        _lightAttrStackAddrs->insert(index, offset);
        handle = getAttrHandle(ls, offset);
        igLightStateAttr *defaultState = (igLightStateAttr *)_attrDefaults->get(handle);
        defaultState->_light = light;
        ((igLightStateAttr *)_attrDefaults->get(handle))->setState(false);
    }
    if (override) {
        fastPushOverride(ls, handle);
    } else {
        fastPushAttr(ls, handle);
    }
}

void igAttrStackManager::popLightState(igLightStateAttr *ls, bool override)
{
    igLightAttr *light = ls->_light;
    if (light == 0) {
        return;
    }
    if (_simpleLightMgr == 1) {
        igLightStateAttr *undo = _lightDisableAttrPool->allocate();
        light = ls->_light;
        undo->_light = light;
        undo->setState(!ls->_enabled);
        _updateLightAttrs->append(undo);
        return;
    }
    const int index = _lightAttrAddrs->sortedFind(light);
    if (index == -1) {
        return;
    }
    const int handle = getAttrHandle(ls, _lightAttrStackAddrs->get(index));
    if (override) {
        fastPopOverride(ls, handle);
    } else {
        fastPopAttr(ls, handle);
    }
}

void igAttrStackManager::clearLightHandles() {
    int count, i;
    count = _lightAttrAddrs->getCount();
    for (i = 0; i < count; i++) {
        igAttrStack *stack = _attrStacks->get(i + _attrStackIndexTable[igLightStateAttr::getClassMeta()->_id]);
        ((igLightStateAttr *)stack->_default.get())->_light = 0;
    }
    _lightAttrAddrs->_count = 0;
    _lightAttrStackAddrs->_count = 0;
}

bool igAttrStackManager::getLightState(igLightAttr *light)
{
    if (light == 0) {
        return false;
    }
    const int index = _lightAttrAddrs->sortedFind(light);
    if (index != -1) {
        const int offset = _lightAttrStackAddrs->get(index);
        igLightStateAttr *state = (igLightStateAttr *)getTopOrDefault(igLightStateAttr::getClassTypeSafe(), offset);
        return state->_enabled;
    }
    return false;
}

void igAttrStackManager::pushAttr(const igAttr *attribute)
{
    fastPushAttr(attribute);
}

void igAttrStackManager::popAttr(const igAttr *attribute)
{
    fastPopAttr(attribute);
}

void igAttrStackManager::popAttr(igMetaObject *meta)
{
    fastPopAttr(meta);
}

void igAttrStackManager::popAttr(igMetaObject *meta, int unitID)
{
    fastPopAttr(meta, unitID);
}

void igAttrStackManager::pushOverride(const igAttr *override)
{
    fastPushOverride(override);
}

void igAttrStackManager::popOverride(const igAttr *override)
{
    fastPopOverride(override);
}

/* Records a changed stack: its handle goes on the incremental and the root update lists once each until they
 * are flushed, and the manager is marked changed. */
void igAttrStackManager::updateAttrUpdateList(igAttrStack *attrStack, int attrHandle) {
    if (!attrStack->_hasChangedFromLastIncrementalFlush) {
        _attrIncrementalUpdateList->append(attrHandle);
        attrStack->_hasChangedFromLastIncrementalFlush = true;
    }
    if (!attrStack->_hasChangedFromRoot) {
        _attrRootUpdateList->append(attrHandle);
        attrStack->_hasChangedFromRoot = true;
    }
    _stackChanged = true;
}
}
}
