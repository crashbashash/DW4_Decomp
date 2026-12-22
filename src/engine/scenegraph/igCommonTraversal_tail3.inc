namespace Gap {
namespace Sg {

igDisplayListAttr *igCommonTraversal::getOutput()
{
    return _sorter->getOutput(_attrStack);
}

void igCommonTraversal::setFrustum(float left, float right, float bottom, float top, float nearval, float farval)
{
    igMatrix44f_MakeFrustum(_projMat.m, left, right, bottom, top, nearval, farval);
}

/* A negative field of view is found from the other one and the aspect ratio. */
void igCommonTraversal::setPerspective(float hfov, float vfov, float aspect, float zNear, float zFar)
{
    float horizontal;
    float bottom;
    float left;
    float vertical;
    horizontal = 0.0174532924f * hfov;
    vertical = 0.0174532924f * vfov;
    if (hfov < 0.0f) {
        horizontal = 2.0f * atanf((aspect * (zNear * tanf(0.5f * vertical))) / zNear);
    } else {
        vertical = 2.0f * atanf(((zNear * tanf(0.5f * horizontal)) / aspect) / zNear);
    }
    left = zNear * -tanf(0.5f * horizontal);
    bottom = zNear * -tanf(0.5f * vertical);
    setFrustum(left, -left, bottom, -bottom, zNear, zFar);
}

void igCommonTraversal::reset()
{
    if (!_sorter->_outputCreated) {
        _sorter->closeDisplayList(_attrStack);
    }
    _timeBuffered = false;
    _attrStack->reset();
    _sorter->reset();
    _matrixPool->reset();
    _blendMatrixPool->reset();
    _texMatPool->reset();
    _vertexBlendMatListPool->reset();
    _blendMatricesAttrPool->reset();
    _matrixObjectPool->reset();
    _projectionMatrixPool->reset();
    _timePool->reset();
    _boneMatrixPaletteList->removeAll();
    _blendMatrixPaletteList->removeAll();
}

void igCommonTraversal::setViewMatrix(const igMatrix44f *mat)
{
    igMatrix44f_Copy(_viewMat.m, mat->m);
    igMatrix44f_Invert(_viewMatInv.m, mat->m);
}

void igCommonTraversal::setup(igAttrDefaultManager *defaultManager, igCapabilityManager *capabilityManager)
{
    _capabilityManager = capabilityManager;
    _defaultManager = defaultManager;
    _attrStack->setup(igAttr::getClassMeta(), _defaultManager, _capabilityManager);
}

static inline void setContext(::igVisualContextCapabilityManager *manager, igVisualContext *vc)
{
    igObject::ref(vc);
    igObject::release((igObject *)manager->_visualContext);
    manager->_visualContext = (int)vc;
}

void igCommonTraversal::setVisualContext(igVisualContext *vc)
{
    _vc = vc;
    bool changed;
    changed = false;
    if (vc == 0) {
        _defaultManager = igGenericAttrDefaultManager::_instantiateRefFromPool(getMemoryPool());
        _capabilityManager = igGenericCapabilityManager::_instantiateRefFromPool(getMemoryPool());
        changed = true;
    } else {
        if (_defaultManager == 0) {
            igSmartPointer<igVisualContextAttrDefaultManager> manager(igVisualContextAttrDefaultManager::_instantiateFromPool(getMemoryPool()));
            manager->setVisualContext(vc);
            _defaultManager = manager;
            changed = true;
        }
        if (_capabilityManager == 0) {
            igSmartPointer< ::igVisualContextCapabilityManager> manager((::igVisualContextCapabilityManager *)igVisualContextCapabilityManager_Create(getMemoryPool()));
            setContext(manager, vc);
            _capabilityManager = (igCapabilityManager *)manager.get();
            changed = true;
        }
    }
    if (changed) {
        setup(_defaultManager, _capabilityManager);
    }
}

igModelViewMatrixAttr *igCommonTraversal::pushMatrix(igMatrix44f *m)
{
    igModelViewMatrixAttr *attr = _matrixPool->allocate();
    attr->setMatrix(*m);
    _attrStack->pushAttr(attr);
    return attr;
}

void igCommonTraversal::popMatrix()
{
    _attrStack->popAttr(igModelViewMatrixAttr::getClassMeta());
}

void igCommonTraversal::begin(igNode *root)
{
    if (_vc != 0) {
        _attrStack->getDefaultAttr(igClearAttr::getClassTypeSafe())->synchronizeDefault(_vc);
        _attrStack->getDefaultAttr(igProjectionMatrixAttr::getClassTypeSafe())->synchronizeDefault(_vc);
    }
    pushMatrix(&_viewMat);
    if (_userTimeState) {
        pushTime(_timeLong);
    }
    _defaultTimeAttr->_time = getTime();
    _attrStack->fastPushAttr(_defaultTimeAttr);
    igTraversal::begin(root);
}

void igCommonTraversal::pushTime(long long t)
{
    _timeStack->push(t);
}

void igCommonTraversal::end(igNode *root)
{
    popMatrix();
    if (_userTimeState) {
        popTime();
    }
    _attrStack->fastPopAttr(_defaultTimeAttr);
    igTraversal::end(root);
}

void igCommonTraversal::popTime()
{
    _timeStack->drop();
}
}
}

/* Orders the override names. */
int igCommonTraversal_CompareSegmentNames(igStringObj *const *a, igStringObj *const *b) {
    const char *left = (const char *)(*a)->_buffer;
    if (left == 0) {
        left = g_stringObjEmptyText;
    }
    const char *right = (const char *)(*b)->_buffer;
    if (right == 0) {
        right = g_stringObjEmptyText;
    }
    return strcmp(left, right);
}

namespace Gap {
namespace Sg {

/* The names stay sorted, and the list of each name's overrides stands at the name's index. */
void igCommonTraversal::pushSegmentOverride(const char *segmentName, igNode *override)
{
    igNodeList *stack;
    igMemoryPoolView *pool = getMemoryPool();
    pool = g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleTemporary);
    igStringObj *name = (igStringObj *)igStringObj_Create((int)pool);
    igStringObj_Set(name, segmentName);
    igStringObj_ToLower(name);
    igObjectList *names = (igObjectList *)_segmentOverrideNames.get();
    int index = names->sortedFind((igObject *)name, (igCompareFunction *)igCommonTraversal_CompareSegmentNames);
    if (index < 0) {
        igObjectList *sorted = (igObjectList *)_segmentOverrideNames.get();
        index = sorted->sortedAdd((igObject *)name, (igCompareFunction *)igCommonTraversal_CompareSegmentNames);
        stack = igNodeList::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        insertHeld(_segmentOverrideStacks, index, HeldWord((::igObject *)stack));
        stack->release();
    } else {
        stack = _segmentOverrideStacks->get(index);
    }
    stack->append(override);
    name->release();
}

igNode *igCommonTraversal::popSegmentOverride(const char *segmentName)
{
    int index;
    index = igStringObjList_BinarySearch(_segmentOverrideNames, (int)segmentName, (int (*)(char *, int))strcasecmp);
    if (index < 0) {
        return 0;
    }
    igNodeList *stack = _segmentOverrideStacks->get(index);
    igNode *override = stack->get(stack->getCount() - 1);
    stack->remove(stack->_count - 1);
    if (stack->_count == 0) {
        ((igObjectList *)_segmentOverrideNames.get())->remove(index);
        _segmentOverrideStacks->remove(index);
    }
    return override;
}

igNode *igCommonTraversal::getSegmentOverride(const char *segmentName)
{
    if (segmentName == 0 || strlen(segmentName) == 0) {
        return 0;
    }
    const int index = igStringObjList_BinarySearch(_segmentOverrideNames, (int)segmentName, (int (*)(char *, int))strcasecmp);
    if (index < 0) {
        return 0;
    }
    igNodeList *stack = _segmentOverrideStacks->get(index);
    return stack->get(stack->_count - 1);
}
}
}

int igCommonTraversal_TraverseSwitch(Gap::Sg::igCommonTraversal *traversal, Gap::Core::igObject *object) {
    /* matching construct: variant sweep — the locals are declared ahead of their first values */
    int i;
    Gap::Sg::igSwitch *group;
    int count;
    Gap::Core::igBitMask *mask;
    group = (Gap::Sg::igSwitch *)object;
    mask = group->_childMask;
    count = group->getChildCount();
    for (i = 0; i < count; i++) {
        if (mask->isOn(i)) {
            const int result = traversal->dispatch(group->getChild(i));
            if (result == 1) {
                break;
            }
            if (result == 2) {
                return 2;
            }
        }
    }
    return 0;
}

int igCommonTraversal_TraverseMorphInstance(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igGeometry *instance) {
    if (instance->_flags & Gap::Sg::igNode::IS_INVISIBLE) {
        return 0;
    }
    ((Gap::Sg::igMorphInstance *)instance)->update(traversal->getTime());
    return igCommonTraversal_TraverseGeometry((igCommonTraversal *)traversal, (igGeometry *)instance);
}

int igCommonTraversal_TraverseMorphInstance2(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igGeometry *instance) {
    if (instance->_flags & Gap::Sg::igNode::IS_INVISIBLE) {
        return 0;
    }
    FUN_001d1760(instance, traversal->getTime());
    traversal->_attrStack->pushAttr(traversal->_normalizeNormalsEnable);
    const int result = igCommonTraversal_TraverseGeometry((igCommonTraversal *)traversal, (igGeometry *)instance);
    traversal->_attrStack->popAttr(traversal->_normalizeNormalsEnable);
    return result;
}

/* Draws the mesh at a resolution chosen by the distance of its centre from the viewer: full up to the near one,
 * none from the far one on, and between them by the instance's falloff. */
int igCommonTraversal_TraverseMultiResolutionMeshInstance(Gap::Sg::igCommonTraversal *traversal, igMultiResolutionMeshInstance *instance) {
    igVec3f viewCenter;
    igVec3f center = instance->_center;
    Gap::Attrs::igModelViewMatrixAttr *mvm = (Gap::Attrs::igModelViewMatrixAttr *)traversal->_attrStack->getTopOrDefault(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
    const float *matrix = mvm->_m.m;
    if (instance->_flags & Gap::Sg::igNode::IS_INVISIBLE) {
        return 0;
    }
    Vec3f_TransformProjective(viewCenter.vec, center.vec, matrix);
    const float nearDistance = instance->_nearDistance;
    const float farDistance = instance->_farDistance;
    const float distance = viewCenter.length();
    if (distance <= nearDistance || instance->_falloff == 3) {
        FUN_001d1da0(instance, 1.0f);
    } else if (!(distance < farDistance)) {
        FUN_001d1da0(instance, 0.0f);
    } else {
        const float resolution = (farDistance - distance) / (farDistance - nearDistance);
        if (instance->_falloff == 0) {
            FUN_001d1da0(instance, resolution);
        } else if (instance->_falloff == 1) {
            FUN_001d1da0(instance, resolution * resolution);
        } else if (instance->_falloff == 2) {
            FUN_001d1da0(instance, sqrtf(resolution));
        }
    }
    return igCommonTraversal_TraverseGeometry((igCommonTraversal *)traversal, (igGeometry *)instance);
}

/* Makes the matrix of a transform for its target, pushes it on the attribute stack and keeps it on the
 * transform. */
float *igTransform_PushMatrix(Gap::Sg::igTransform *self, Gap::Sg::igCommonTraversal *traversal) {
    /* matching construct: declaration-order search — the order of these locals */
    int unit;
    int blendIndex;
    float *parent;
    Gap::Sg::igAttrStackManager *manager;
    int target;
    self->update(traversal->getTime());
    target = self->_target;
    parent = 0;
    manager = traversal->_attrStack;
    switch (target) {
    case 0: {
        Gap::Attrs::igModelViewMatrixAttr *top = (Gap::Attrs::igModelViewMatrixAttr *)manager->getTop(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
        if (top != 0) {
            parent = top->_m.m;
        }
        Gap::Attrs::igModelViewMatrixAttr *attr = traversal->_matrixPool->allocate();
        if (parent != 0) {
            igMatrix44f_Multiply(attr->_m.m, self->_m.m, parent);
        } else {
            attr->setMatrix(self->_m);
        }
        manager->fastPushAttr(attr);
        self->_mvm = attr;
        return attr->_m.m;
    }
    case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: {
        unit = target - 9;
        Gap::Attrs::igTextureMatrixAttr *top = (Gap::Attrs::igTextureMatrixAttr *)manager->getTop(Gap::Attrs::igTextureMatrixAttr::getClassMeta(), unit);
        if (top != 0) {
            parent = top->_m.m;
        }
        Gap::Attrs::igTextureMatrixAttr *attr = traversal->_texMatPool->allocate();
        attr->setOutputElementCount(-1);
        attr->setProjectiveState(false);
        attr->setUnitID((short)unit);
        if (parent != 0) {
            igMatrix44f_Multiply(attr->getMatrix()->m, self->_m.m, parent);
        } else {
            attr->setMatrix(self->_m);
        }
        manager->fastPushAttr(attr);
        self->_mvm = attr;
        return attr->getMatrix()->m;
    }
    default: {
        blendIndex = target - 1;
        Gap::Attrs::igVertexBlendMatrixAttr *top = (Gap::Attrs::igVertexBlendMatrixAttr *)manager->getTop(Gap::Attrs::igVertexBlendMatrixAttr::getClassMeta(), blendIndex);
        if (top != 0) {
            parent = top->getMatrix()->m;
        }
        Gap::Attrs::igVertexBlendMatrixAttr *attr = traversal->_blendMatrixPool->allocate();
        attr->setUnitID((short)blendIndex);
        if (parent != 0) {
            igMatrix44f_Multiply(attr->getMatrix()->m, self->_m.m, parent);
        } else {
            attr->setMatrix(self->_m);
        }
        manager->fastPushAttr(attr);
        self->_mvm = attr;
        return attr->getMatrix()->m;
    }
    }
}

int igTransform_TraverseChildrenAndPopMatrix(float *matrix, Gap::Sg::igTransform *self, Gap::Sg::igCommonTraversal *traversal) {
    int target;
    int result;
    Gap::Sg::igAttrStackManager *manager;
    int unit;
    igMetaObject *meta;
    manager = traversal->_attrStack;
    target = self->_target;
    result = igTraversal_TraverseChildren((igTraversal *)traversal, (igNode *)self);
    unit = 0;
    switch (target) {
    case 0:
        meta = Gap::Attrs::igModelViewMatrixAttr::getClassMeta();
        break;
    case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        meta = Gap::Attrs::igTextureMatrixAttr::getClassMeta();
        unit = target - 9;
        break;
    default:
        unit = target - 1;
        meta = Gap::Attrs::igVertexBlendMatrixAttr::getClassMeta();
        break;
    }
    manager->fastPopAttr(meta, unit);
    if (result == 2) {
        return 2;
    }
    return 0;
}

int igCommonTraversal_TraverseActor(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igActor *actor) {
    return actor->traverse(traversal);
}
