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

void igAttrStackManager::userConstruct(int flag)
{
    igObject::userConstruct(flag);
    if (flag == 0) {
        if (g_attrStackManagers == 0) {
            igMemoryPoolView *pool = getMemoryPool();
            pool = g_useOwnerAllocator != 0 ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleAttribute);
            g_attrStackManagers = igNonRefCountedAttrStackManagerList::_instantiateFromPool(pool);
        }
        g_attrStackManagers->append(this);
        igRegistry *registry = (igRegistry *)g_objectSystem->configRegistry;
        bool simpleLightMgr = _simpleLightMgr;
        registry->getValue(7, "simpleLightManagementState", (unsigned char &)simpleLightMgr, 0, 0);
        _simpleLightMgr = simpleLightMgr;
    }
}

void igAttrStackManager::userDestruct()
{
    g_attrStackManagers->removeByValue(this, 0);
    if (g_attrStackManagers->_count == 0) {
        g_attrStackManagers->release();
        g_attrStackManagers = 0;
    }
    igObject::userDestruct();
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
    if (igMetaObject_IsOfType(meta, igAttr::getClassTypeSafe()) && !meta->_abstractState) {
        if (g_attrStackManagerAttrMetas == 0) {
            g_attrStackManagerAttrMetas = (igObjectList *)Gap::Core::igMetaObjectList::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        }
        if (g_attrStackManagerAttrMetas->find((igObject *)meta, 0) < 0) {
            g_attrStackManagerAttrMetas->append((igObject *)meta);
            if (g_attrStackManagers != 0) {
                const int count = g_attrStackManagers->_count;
                for (int i = 0; i < count; i++) {
                    g_attrStackManagers->get(i)->registerAttribute(meta);
                }
            }
        }
    }
}

void igAttrStackManager::registerAttribute(igMetaObject *meta) {
    if (_defaultManager != 0 && _capabilityManager != 0) {
        int units;
        int end;
        int first;
        int i;
        int id;
        id = meta->_id;
        if (id >= _attrStackIndexTableSize) {
            _attrStackIndexTableSize = id + 4;
            _attrStackIndexTable = (int *)realloc(_attrStackIndexTable, _attrStackIndexTableSize * 4);
        }
        units = igAttrStackManager_GetLightStackCount(meta);
        if (units <= 0) {
            igSmartPointer<igAttr> def = _defaultManager->getSharedDefaultAttr(meta, 0);
            units = def->getUnitCount(_capabilityManager);
            if (units <= 0) {
                units = 1;
            }
        }
        first = _numAttrStacks;
        end = first + units;
        _attrDefaults->setCount(end);
        _attrStacks->setCount(end);
        _attrStackIndexTable[id] = first;
        _numAttrStacks = end;
        for (i = 0; i < units; i++, first++) {
            igSmartPointer<igAttr> def = _defaultManager->getSharedDefaultAttr(meta, i);
            igSmartPointer<igAttrStack> stack(igAttrStack::_instantiateFromPool(getMemoryPool()));
            stack->_default = def;
            stack->_popProc = 0;
            stack->_lastIncrementalFlushedAttr = def;
            _attrStacks->set(first, stack);
            _attrDefaults->set(first, def);
        }
    }
}

/* Binds the default and capability managers and rebuilds one stack for every registered attribute
 * type; the root type is unused. */
void igAttrStackManager::setup(igMetaObject *rootMeta, igAttrDefaultManager *defaultManager, igCapabilityManager *capabilityManager)
{
    int count;
    int i;
    _defaultManager = defaultManager;
    _capabilityManager = capabilityManager;
    reset();
    _attrDefaults->removeAll();
    _attrStacks->removeAll();
    _numAttrStacks = 0;
    count = g_attrStackManagerAttrMetas->_count;
    for (i = 0; i < count; i++) {
        registerAttribute((igMetaObject *)g_attrStackManagerAttrMetas->get(i));
    }
}

void igAttrStackManager::flushUpdateAttrsNoReset(igNonRefCountedAttrList *al) {
    igIntList *updates;
    igAttr **out;
    int updateCount;
    int lightCount;
    int top;
    igAttr *attr;
    int outCount;
    int *indices;
    igAttrStack *stack;
    igAttrStackList *stackList;
    igAttrStack **stacks;
    int total;
    int start;
    igAttr **lights;
    int i;
    start = al->_count;
    outCount = 0;
    updateCount = _attrIncrementalUpdateList->_count;
    total = updateCount + start;
    if (_simpleLightMgr == 0) {
        al->setCount(total);
        out = (igAttr **)al->_data + start;
    } else {
        lightCount = _updateLightAttrs->_count;
        total = total + lightCount;
        al->setCount(total);
        lights = (igAttr **)_updateLightAttrs->_data;
        out = (igAttr **)al->_data + start;
        for (; outCount < lightCount; outCount++) out[outCount] = lights[outCount];
        _updateLightAttrs->_count = 0;
    }
    updates = _attrIncrementalUpdateList;
    indices = (int *)updates->_data;
    stackList = _attrStacks;
    stacks = (igAttrStack **)stackList->_data;
    for (i = 0; i < updateCount; i++) {
        stack = stacks[indices[i]];
        if (stack->_cachedOverride >= 0) attr = ((igAttr **)stack->_data)[stack->_cachedOverride];
        else if ((top = stack->_count) != 0) { top = top - 1; attr = ((igAttr **)stack->_data)[top]; }
        else attr = stack->_default;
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
    igIntList *next;
    int count, outCount;
    igAttr **attrs;
    int *handles;
    int *nextHandles;
    igAttrStack **stacks;
    int i;
    al->_count = 0;
    count = _attrRootUpdateList->_count;
    next = _nextAttrUpdateList;
    next->setCount(count);
    outCount = 0;
    al->setCount(count);
    handles = (int *)_attrRootUpdateList->_data;
    nextHandles = (int *)_nextAttrUpdateList->_data;
    attrs = (igAttr **)al->_data;
    stacks = (igAttrStack **)_attrStacks->_data;
    for (i = 0; i < count; i++) {
        int handle = handles[i];
        igAttrStack *stack = stacks[handle];
        igAttr *attr;
        int stackCount;
        if (stack->_cachedOverride >= 0) attr = ((igAttr **)stack->_data)[stack->_cachedOverride];
        else { stackCount = stack->_count; if (stackCount != 0) { int top = stackCount - 1; attr = ((igAttr **)stack->_data)[top]; } else attr = stack->_default; }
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
    int index;
    int offset;
    igLightAttr *light = ls->getLight();
    if (light == 0) {
        return;
    }
    if (_simpleLightMgr == 1) {
        _updateLightAttrs->append(ls);
        return;
    }
    index = _lightAttrAddrs->sortedFind(light);
    if (index != -1) {
        handle = getAttrHandle(ls, _lightAttrStackAddrs->get(index));
    } else {
        offset = _lightAttrAddrs->_count;
        if (offset >= getSgMaxLightStateCount()) {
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
    count = _lightAttrAddrs->_count;
    for (i = 0; i < count; i++) {
        igAttrStack *stack = _attrStacks->get(i + _attrStackIndexTable[Gap::Attrs::igLightStateAttr::getClassMeta()->_id]);
        /* matching construct: the light pointer is reached through its address, as retail keeps it in a register. */
        igSmartPointer<igLightAttr> *defaultLight = &((igLightStateAttr *)stack->_default.get())->_light;
        defaultLight->clear();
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

static inline bool isUnitLength(float length) { return igAbsf(igAbsf(length) - 1.0f) < 1e-6; }

void igBillboard_BuildRotation(float *matrix, const float *upVector, const float *direction) {
    igVec3f right;
    igVec3f forward;
    igVec3f up;
    igVec3f dir;
    up.set(upVector);
    up.normalize();
    dir.set(direction);
    dir.normalize();
    if (isUnitLength(up.dot(dir))) {
        right.set(1.0f, 0.0f, 0.0f);
        if (isUnitLength(up.dot(right))) {
            forward.set(0.0f, 0.0f, 1.0f);
            right.cross(up, forward);
            right.normalize();
            forward.cross(right, up);
            forward.normalize();
        } else {
            forward.cross(right, up);
            forward.normalize();
            right.cross(up, forward);
            right.normalize();
        }
    } else {
        right.cross(up, dir);
        right.normalize();
        forward.cross(right, *(const igVec3f *)upVector);
        forward.normalize();
    }
    matrix[0] = right[0];
    matrix[1] = right[1];
    matrix[2] = right[2];
    matrix[3] = 0.0f;
    matrix[4] = up[0];
    matrix[5] = up[1];
    matrix[6] = up[2];
    matrix[7] = 0.0f;
    matrix[8] = forward[0];
    matrix[9] = forward[1];
    matrix[10] = forward[2];
    matrix[11] = 0.0f;
    matrix[14] = 0.0f;
    matrix[13] = 0.0f;
    matrix[12] = 0.0f;
    matrix[15] = 1.0f;
}

namespace Gap {
namespace Sg {

/* Turns the billboard to face the camera: `matrix` gets the billboard's rotation for its mode and the
 * model-view position moved by the billboard's origin. */
void igBillboard::computeTransform(igMatrix44f *result, const igMatrix44f *modelMat, const igMatrix44f *viewMatInv) {
    float *matrix = (float *)result;
    const float *modelView = (const float *)modelMat;
    const float *view = (const float *)viewMatInv;
    igVec3f position;
    igVec3f up;
    igVec3f origin;
    igMatrix44f_GetTranslation(modelView, position.vec);
    Vec3f_TransformDirection(origin.vec, _origin.vec, modelView);
    position.add(origin);
    igVec3f viewPosition(view[12], view[13], view[14]);
    igVec3f direction = viewPosition - position;
    switch (_mode) {
    case 1:
        Vec3f_TransformDirection(up.vec, _axis.vec, modelView);
        break;
    case 2: {
        igVec3f side;
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        side.cross(up, direction);
        up.cross(direction, side);
        break;
    }
    case 3:
        if (view != 0) {
            igVec3f viewUp;
            igVec3f side;
            viewUp[0] = 0.0f;
            viewUp[1] = 1.0f;
            viewUp[2] = 0.0f;
            Vec3f_TransformDirection(viewUp.vec, viewUp.vec, view);
            side.cross(viewUp, direction);
            side.scale(1.0f / sqrtf(side.dot(side)));
            up.cross(direction, side);
            up.scale(1.0f / sqrtf(up.dot(up)));
        }
        break;
    case 0:
    default:
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        break;
    }
    igBillboard_BuildRotation(matrix, up.vec, direction.vec);
    igMatrix44f_SetTranslation(matrix, position.vec);
}
}
}

namespace Gap {
namespace Core {

void igBitMask::setAll() {
    unsigned int temp_a2;
    int *temp_a0;

    temp_a2 = _count;
    temp_a0 = (int *)_data;
    switch (temp_a2) {
    case 16:
        temp_a0[15] = -1;
        
    case 15:
        temp_a0[14] = -1;
        
    case 14:
        temp_a0[13] = -1;
        
    case 13:
        temp_a0[12] = -1;
        
    case 12:
        temp_a0[11] = -1;
        
    case 11:
        temp_a0[10] = -1;
        
    case 10:
        temp_a0[9] = -1;
        
    case 9:
        temp_a0[8] = -1;
        
    case 8:
        temp_a0[7] = -1;
        
    case 7:
        temp_a0[6] = -1;
        
    case 6:
        temp_a0[5] = -1;
        
    case 5:
        temp_a0[4] = -1;
        
    case 4:
        temp_a0[3] = -1;
        
    case 3:
        temp_a0[2] = -1;
        
    case 2:
        temp_a0[1] = -1;
        
    case 1:
        temp_a0[0] = -1;
        break;
    case 0:
        break;
    default:
        memset(temp_a0, 0xFF, temp_a2 * 4);
        break;
    }
}

void igBitMask::clearAll() {
    unsigned int temp_a2;
    int *temp_a0;

    temp_a2 = _count;
    temp_a0 = (int *)_data;
    switch (temp_a2) {
    case 16:
        temp_a0[15] = 0;
        
    case 15:
        temp_a0[14] = 0;
        
    case 14:
        temp_a0[13] = 0;
        
    case 13:
        temp_a0[12] = 0;
        
    case 12:
        temp_a0[11] = 0;
        
    case 11:
        temp_a0[10] = 0;
        
    case 10:
        temp_a0[9] = 0;
        
    case 9:
        temp_a0[8] = 0;
        
    case 8:
        temp_a0[7] = 0;
        
    case 7:
        temp_a0[6] = 0;
        
    case 6:
        temp_a0[5] = 0;
        
    case 5:
        temp_a0[4] = 0;
        
    case 4:
        temp_a0[3] = 0;
        
    case 3:
        temp_a0[2] = 0;
        
    case 2:
        temp_a0[1] = 0;
        
    case 1:
        temp_a0[0] = 0;
    case 0:
        break;
    default:
        memset(temp_a0, 0, temp_a2 * 4);
        break;
    }
}

void igBitMask::setBitCount(unsigned int bitCount) {
    unsigned int old;
    int partial;
    int i;
    int n;
    old = _bitCount;
    if (bitCount <= old) {
        _bitCount = bitCount;
        setCount((bitCount + 31) >> 5);
    } else {
        i = _count;
        partial = old & 31;
        _bitCount = bitCount;
        setCount((bitCount + 31) >> 5);
        if (partial != 0) {
            unsigned int mask = ((1 << partial) - 1) & get(i - 1);
            set(i - 1, mask);
        }
        n = _count;
        for (; i < n; i++) {
            set(i, DAT_0048d8d0);
        }
    }
}
}
}

