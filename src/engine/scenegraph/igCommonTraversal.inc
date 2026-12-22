namespace Gap {
namespace Sg {

void igCommonTraversal::registerClass(igMetaObject *meta)
{
    _registerClass(travProcs, meta);
}

void igCommonTraversal::_registerClass(igTraversalFunctionList *tpl, igMetaObject *meta)
{
    igTraversal::_registerClass(tpl, meta);
    if (igMetaObject_IsOfType(meta, igNode::getClassTypeSafe())) {
        struct TraversalEntry {
            igMetaObject *meta;
            igTraversalFunction *function;
        } functions[] = {
            { igActor::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseActor },
            { igProjectiveShadowShader::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseProjectiveShadowShader },
            { g_igSelfShadowShader_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseSelfShadowShader },
            { g_igDOFShader_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseDOFShader },
            { igSegment::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseSegment },
            { igEnvironmentMapShader2::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseEnvironmentMapShader2 },
            { g_igInverseKinematicsHandle_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseInverseKinematicsHandle },
            { g_igInverseKinematicsSolver_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseInverseKinematicsSolver },
            { g_igInverseKinematicsJoint_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseInverseKinematicsJoint },
            { g_igMultiTextureShader_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseMultiTextureShader },
            { g_igMultiResolutionMeshInstance_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseMultiResolutionMeshInstance },
            { g_igCartoonShader_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseCartoonShader },
            { g_igBumpMapShader_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseBumpMapShader },
            { Gap::Sg::igJoint::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseJointTransform },
            { g_igMorphInstance_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseMorphInstance },
            { g_igMorphInstance2_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseMorphInstance2 },
            { igLod::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseLod },
            { igLightStateSet::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseLightStateSet },
            { igLightSet::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseLightSet },
            { igGeometry::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseGeometry },
            { igPlanarShadowShader::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraversePlanarShadowShader },
            { g_igShader_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseShader },
            { g_igShader2_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseShader2 },
            { igBlendMatrixSelect::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseBlendMatrixSelect },
            { igOverrideAttrSet::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseOverrideAttrSet },
            { igAttrSet::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseAttrSet },
            { igTransform::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseTransform },
            { igBillboard::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseBillboard },
            { igSwitch::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseSwitch },
            { igTransformRecorder::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseTransformRecorder },
            { g_igTimeTransform_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseTimeTransform },
            { Gap::Sg::igCompiledGraph::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseCompiledGraph },
            { igModelViewMatrixBoneSelect::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseModelViewMatrixBoneSelect },
            { g_igTimeSwitch_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseTimeSwitch },
        };
        for (int i = 0; i < 34; i++) {
            const TraversalEntry &entry = functions[i];
            if (entry.meta != 0 && igMetaObject_IsOfType(meta, entry.meta)) {
                _setFunction(tpl, meta, entry.function);
                return;
            }
        }
    }
}

void igCommonTraversal::userConstruct(int flag) {
    igTraversal::userConstruct(flag);
    if (flag == 0) {
        cacheTravProcs();
        _matrixOptimization->setState(false);
        _normalizeNormalsEnable->setState(true);
    }
}

void igCommonTraversal::userRegister() {
    travProcs = igTraversalFunctionList::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    Gap::Attrs::igAttr::arkRegister();
    Gap::Attrs::igTextureBindAttr::arkRegister();
    Gap::Attrs::igModelViewMatrixAttr::arkRegister();
    Gap::Attrs::igVertexBlendMatrixAttr::arkRegister();
    Gap::Attrs::igTextureMatrixAttr::arkRegister();
    Gap::Attrs::igVertexBlendStateAttr::arkRegister();
    igVertexBlendMatrixListAttr_EnsureRegistered();
}

void igCommonTraversal::userUnregister() {
    igObject::release(travProcs);
}

void igCommonTraversal::userDestruct()
{
    igTraversal::userDestruct();
}

igDisplayListAttr *igCommonTraversal::getOutput()
{
    return _sorter->getOutput(_attrStack);
}

void igCommonTraversal::setFrustum(float left, float right, float bottom, float top, float nearval, float farval)
{
    _projMat.makePerspectiveProjection(left, right, bottom, top, nearval, farval);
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
            igSmartPointer<igVisualContextCapabilityManager> manager(igVisualContextCapabilityManager::_instantiateFromPool(getMemoryPool()));
            manager->setVisualContext(vc);
            _capabilityManager = manager;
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
    return igCommonTraversal_TraverseGeometry(traversal, instance);
}

int igCommonTraversal_TraverseMorphInstance2(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igGeometry *instance) {
    if (instance->_flags & Gap::Sg::igNode::IS_INVISIBLE) {
        return 0;
    }
    ((Gap::Sg::igMorphInstance2 *)instance)->update(traversal->getTime());
    traversal->_attrStack->pushAttr(traversal->_normalizeNormalsEnable);
    const int result = igCommonTraversal_TraverseGeometry(traversal, instance);
    traversal->_attrStack->popAttr(traversal->_normalizeNormalsEnable);
    return result;
}

/* Draws the mesh at a resolution chosen by the distance of its centre from the viewer: full up to the near one,
 * none from the far one on, and between them by the instance's falloff. */
int igCommonTraversal_TraverseMultiResolutionMeshInstance(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igMultiResolutionMeshInstance *instance) {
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
        instance->setResolution(1.0f);
    } else if (!(distance < farDistance)) {
        instance->setResolution(0.0f);
    } else {
        const float resolution = (farDistance - distance) / (farDistance - nearDistance);
        if (instance->_falloff == 0) {
            instance->setResolution(resolution);
        } else if (instance->_falloff == 1) {
            instance->setResolution(resolution * resolution);
        } else if (instance->_falloff == 2) {
            instance->setResolution(sqrtf(resolution));
        }
    }
    return igCommonTraversal_TraverseGeometry(traversal, (Gap::Sg::igGeometry *)instance);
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
    result = igTraversal_TraverseChildren(traversal, self);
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

namespace Gap {
namespace Sg {

inline void igActor::pushMatrixPalettes(igCommonTraversal *trav) {
    trav->pushBoneMatrixPalette(getBoneMatrixCacheArray());
    trav->pushBlendMatrixPalette(getBlendMatrixCacheArray(), getAnimationSystem()->getJointCount());
}

inline void igActor::popMatrixPalettes(igCommonTraversal *trav) {
    trav->popBoneMatrixPalette();
    trav->popBlendMatrixPalette();
}

inline int igActor::render(igCommonTraversal *trav) {
    int result;
    pushMatrixPalettes(trav);
    if (_appearance) {
        result = _appearance->traverse(trav);
    } else {
        result = 0;
    }
    popMatrixPalettes(trav);
    return result;
}

/* The model-view matrix on top of the traversal's stack. */
static inline igModelViewMatrixAttr *currentModelViewMatrix(igCommonTraversal *trav) {
    igAttrStack *stack = trav->_attrStack->getStack(igModelViewMatrixAttr::getClassMeta());
    if (stack->getCount() == 0) {
        return 0;
    }
    return (igModelViewMatrixAttr *)stack->getTop();
}

/* Animates and draws the actor. The matrix palettes go into the actor's own arrays when its bones are modified or the
 * caller asks for them, else into the animation system's, which several actors may share and only the first updates. */
int igActor::traverse(igCommonTraversal *trav) {
    igMatrix44f *animation;
    igAnimationHierarchy *hierarchy;
    igAnimationModifierList *modifiers;
    igMatrix44f *bones;
    if (_update) {
        igMatrix44f_Copy(_mvmWhenTraversed.m, currentModelViewMatrix(trav)->getMatrix()->m);
        igMatrix44f_Copy(_inverseViewWhenTraversed.m, trav->_viewMatInv.m);
        if (_modifierList->getCount() == 0 && _forceActorCacheUse == 0) {
            _actorCacheUsed = 0;
        } else {
            _actorCacheUsed = 1;
        }
        const igMatrix44f *world = &_mvmWhenTraversed;
        const igMatrix44f *root = (const igMatrix44f *)((char *)this + k_transform->_offset);
        igMatrix44f_Multiply(getBoneMatrixCacheArray()->m, root->m, world->m);
        animation = _animationSystem->update(trav, this);
        if (_actorCacheUsed == 0) {
            if (_animationSystem->getHierarchyUpdated()) {
                goto updated;
            }
            _animationSystem->setHierarchyUpdated(true);
        }
        hierarchy = _animationSystem->_animHierarchy;
        modifiers = _modifierList;
        bones = getBoneMatrixCacheArray();
        hierarchy->update(trav, this, animation, bones, getBlendMatrixCacheArray(), modifiers);
    }
updated:
    if (_render) {
        return render(trav);
    }
    return 0;
}
}
}

int igCommonTraversal_TraverseJointTransform(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igJoint *joint) {
    Gap::Sg::igAttrStack *stack = traversal->_attrStack->getStack(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
    if (!stack->isEmpty()) {
        const igMatrix44f *combined = ((Gap::Attrs::igModelViewMatrixAttr *)stack->getTop())->getMatrix();
        joint->traverseJoint(traversal, *combined, traversal->getTime());
    } else {
        igMatrix44f identity;
        joint->traverseJoint(traversal, identity, traversal->getTime());
    }
    return 0;
}

int igCommonTraversal_TraverseInverseKinematicsHandle(Gap::Sg::igTraversal *base, Gap::Sg::igInverseKinematicsHandle *handle) {
    Gap::Sg::igCommonTraversal *traversal = (Gap::Sg::igCommonTraversal *)base;
    float *matrix = igTransform_PushMatrix(handle, traversal);
    igMatrix44f_Copy((float *)((char *)handle + g_igInverseKinematicsHandle_matrixField->_offset), matrix);
    return igTransform_TraverseChildrenAndPopMatrix(matrix, handle, traversal);
}

/* Traverses the joint of an inverse kinematics chain, whose handle finds the matrix it started from in the joint. */
int igCommonTraversal_TraverseInverseKinematicsJoint(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igJoint *joint) {
    joint->update(traversal->getTime());
    Gap::Sg::igAttrStack *stack = traversal->_attrStack->getStack(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
    const float *parent = 0;
    Gap::Attrs::igModelViewMatrixAttr *mvm = (Gap::Attrs::igModelViewMatrixAttr *)(stack->isEmpty() ? 0 : stack->getTop());
    if (mvm != 0) {
        parent = mvm->_m.m;
    }
    float *start = (float *)((char *)joint + g_igInverseKinematicsJoint_matrixField->_offset);
    if (parent != 0) {
        igMatrix44f_Copy(start, parent);
    } else {
        igMatrix44f_SetIdentity(start);
    }
    return igCommonTraversal_TraverseJointTransform(traversal, joint);
}

/* Solves the chains, then draws each from its first joint, with the matrix the handle left in the joint pushed. */
int igCommonTraversal_TraverseInverseKinematicsSolver(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igInverseKinematicsSolver *solver) {
    solver->solve();
    Gap::Sg::igAttrStackManager *manager = traversal->_attrStack;
    const int count = solver->_handles->_count;
    for (int i = 0; i < count; i++) {
        Gap::Sg::igJoint *joint = igInverseKinematicsHandle_GetJoint((Gap::Sg::igInverseKinematicsHandle *)solver->_handles->get(i), 0);
        const igMatrix44f &start = *(const igMatrix44f *)((char *)joint + g_igInverseKinematicsJoint_matrixField->_offset);
        Gap::Attrs::igModelViewMatrixAttr *attr = traversal->_matrixPool->allocate();
        attr->setMatrix(start);
        manager->pushAttr(attr);
        igCommonTraversal_TraverseInverseKinematicsJoint(traversal, joint);
        manager->popAttr(attr);
    }
    return 0;
}

int igCommonTraversal_TraverseBillboard(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igBillboard *billboard) {
    float transform[16];
    float model[16];
    const igMatrix44f *viewInverse = &traversal->_viewMatInv;
    Gap::Attrs::igModelViewMatrixAttr *top = (Gap::Attrs::igModelViewMatrixAttr *)traversal->_attrStack->getTop(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
    if (top != 0) {
        igMatrix44f_Multiply(model, top->_m.m, viewInverse->m);
        billboard->computeTransform((igMatrix44f *)transform, (igMatrix44f *)model, viewInverse);
    } else {
        billboard->computeTransform((igMatrix44f *)transform, &g_matrix44Identity, viewInverse);
    }
    Gap::Attrs::igModelViewMatrixAttr *attr = traversal->_matrixPool->allocate();
    billboard->_mvm = attr;
    igMatrix44f_Multiply(attr->_m.m, transform, traversal->_viewMat.m);
    traversal->_attrStack->pushAttr(attr);
    const int result = igTraversal_TraverseChildren(traversal, billboard);
    traversal->_attrStack->popAttr(attr);
    if (result == 2) {
        return 2;
    }
    return 0;
}

int igCommonTraversal_TraverseOverrideAttrSet(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igOverrideAttrSet *set) {
    Gap::Attrs::igAttrList *attrs = set->_attributes;
    Gap::Sg::igAttrStackManager *manager = traversal->_attrStack;
    Gap::Attrs::igAttr *const *p = attrs->getArray();
    Gap::Attrs::igAttr *const *limit = p + attrs->_count;
    for (; p < limit; p++) {
        manager->fastPushOverride(*p);
    }
    if (set->_trigger) {
        traversal->_attrStack->flushUpdateAttrs(traversal->_flushedAttrs);
        traversal->_sorter->_dlist->append(traversal->_flushedAttrs->getArray(), traversal->_flushedAttrs->_count);
    }
    const int result = igTraversal_TraverseChildren(traversal, set);
    if (p != 0) {
        limit = attrs->getArray();
        for (p--; p >= limit; p--) {
            manager->fastPopOverride(*p);
        }
    }
    if (result == 2) {
        return 2;
    }
    return 0;
}

int igCommonTraversal_TraverseAttrSet(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igAttrSet *set) {
    Gap::Attrs::igAttrList *attrs = set->_attributes;
    Gap::Sg::igAttrStackManager *manager = traversal->_attrStack;
    Gap::Attrs::igAttr *const *p = attrs->getArray();
    Gap::Attrs::igAttr *const *limit = p + attrs->_count;
    for (; p < limit; p++) {
        manager->fastPushAttr(*p);
    }
    if (set->_trigger) {
        traversal->_attrStack->flushUpdateAttrs(traversal->_flushedAttrs);
        traversal->_sorter->_dlist->append(traversal->_flushedAttrs->getArray(), traversal->_flushedAttrs->_count);
    }
    const int result = igTraversal_TraverseChildren(traversal, set);
    if (p != 0) {
        limit = attrs->getArray();
        for (p--; p >= limit; p--) {
            manager->fastPopAttr(*p);
        }
    }
    if (result == 2) {
        return 2;
    }
    return 0;
}

/* A vertex-blend matrix list attribute's list of matrix objects. */
static inline Gap::Core::igObjectList *matrixList(igVertexBlendMatrixListAttr *attr) {
    return (Gap::Core::igObjectList *)attr->_matrixList;
}

static inline AttrObjectStack *attrStackFor(Gap::Sg::igAttrStackManager *manager, const igMetaObject *meta) {
    return (AttrObjectStack *)manager->getStack(manager->getAttrHandle(meta));
}

static inline igObject *currentAttr(AttrObjectStack *stack) {
    if (stack->_cachedOverride >= 0) {
        return stack->get(stack->_cachedOverride);
    }
    if (stack->_count != 0) {
        return stack->get(stack->_count - 1);
    }
    return (igObject *)stack->_default;
}

int igCommonTraversal_TraverseGeometry(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igGeometry *geometry) {
    bool blended;
    bool pushedModelView;
    igVertexBlendMatrixListAttr *blendList;
    int count;
    Gap::Attrs::igModelViewMatrixAttr *modelView;
    if (!geometry->_trigger) {
        return 0;
    }
    if (geometry->_flags & Gap::Sg::igNode::IS_INVISIBLE) {
        return 0;
    }
    igMetaObject *listMeta = g_igVertexBlendMatrixListAttr_metaObject;
    blendList = 0;
    blended = !traversal->_attrStack->getStack(listMeta)->isEmpty();
    pushedModelView = false;
    modelView = 0;
    if (blended) {
        modelView = Gap::Attrs::igModelViewMatrixAttr::getIdentityAttr();
        traversal->_attrStack->pushAttr(modelView);
        igObjectPool *listPool = (igObjectPool *)(Gap::Sg::igVertexBlendMatrixListAttrPool *)traversal->_vertexBlendMatListPool;
        Gap::Sg::igMatrixObjectPool *matrixPool = traversal->_matrixObjectPool;
        igVertexBlendMatrixListAttr *source = (igVertexBlendMatrixListAttr *)traversal->_attrStack->getTop(listMeta);
        blendList = (igVertexBlendMatrixListAttr *)takePooled(listPool, (void *)igVertexBlendMatrixListAttr_Create);
        count = matrixList(source)->getCount();
        matrixList(blendList)->setCount(count);
        matrixList(blendList)->setCapacityToCount();
        if (blendList->_currentMatrixCount < count) {
            blendList->_matrixCache = (int)Memory_ReallocateAligned((void *)blendList->_matrixCache, count << 6, 16);
            blendList->_currentMatrixCount = count;
        }
        FUN_001419f0(blendList, (const float *)((char *)source + g_igVertexBlendMatrixListAttr_skeletonTransformMetaField->_offset),
                     (const float *)((char *)source + g_igVertexBlendMatrixListAttr_skeletonInverseTransformMetaField->_offset));
        for (int i = 0; i < count; i++) {
            Gap::Utils::igMatrixObject *matrix = matrixPool->allocate();
            igMatrix44f_Copy(matrix->_m.m, ((Gap::Utils::igMatrixObject *)matrixList(source)->get(i))->getMatrix()->m);
            matrixList(blendList)->set(i, matrix);
        }
        traversal->_attrStack->pushAttr((Gap::Attrs::igAttr *)blendList);
    } else if (((Gap::Attrs::igVertexBlendStateAttr *)traversal->_attrStack->getTopOrDefault(Gap::Attrs::igVertexBlendStateAttr::getClassMeta()))->_enabled) {
        Gap::Sg::igNonRefCountedTransformList *palettes = traversal->_boneMatrixPaletteList;
        igMatrix44f *matrix = 0;
        if (palettes->_count > 0) {
            matrix = (igMatrix44f *)palettes->get(palettes->_count - 1);
        }
        if (matrix != 0) {
            modelView = traversal->_matrixPool->allocate();
            modelView->setMatrix(*matrix);
            traversal->_attrStack->pushAttr(modelView);
            pushedModelView = true;
        }
    }
    traversal->_sorter->addGeometry(geometry, traversal->_attrStack);
    if (blended) {
        traversal->_attrStack->popAttr((Gap::Attrs::igAttr *)blendList);
        traversal->_attrStack->popAttr(modelView);
    } else if (pushedModelView) {
        traversal->_attrStack->popAttr(modelView);
    }
    return 0;
}

/* Draws the children once for each pass that is on, with the pass's attributes and matrix pushed; where the passes
 * inherit, they stay pushed until the last is drawn. */
int igCommonTraversal_TraverseShader(Gap::Sg::igCommonTraversal *self, Gap::Sg::igShader *shader) {
    Gap::Attrs::igAttrList *attrs;
    int attrCount;
    int childCount;
    const igMatrix44f *matrix;
    char *base;
    int j;
    int i;
    Gap::Attrs::igModelViewMatrixAttr *modelView;
    int passCount;
    Gap::Attrs::igAttrList *inherited;
    childCount = shader->getChildCount();
    if (childCount == 0) {
        return 0;
    }
    base = topOf(stackOf(((TraversalStateHolder *)self)->_state))->_matrix;
    self->_attrStack->pushAttr(self->_matrixOptimization);
    passCount = shader->getPassCount();
    for (i = 0; i < passCount; i++) {
        if (!shader->getPassState(i)) {
            continue;
        }
        modelView = shader->getModelViewMatrix(i);
        if (modelView != 0) {
            matrix = shader->getMatrix(i);
            if (base != 0) {
                igMatrix44f product;
                igMatrix44f_Multiply((float *)&product, (const float *)matrix, (const float *)base);
                modelView->setMatrix(product);
            } else {
                modelView->setMatrix(*matrix);
            }
            self->_attrStack->pushAttr(modelView);
        }
        attrs = shader->getPassAttrs(i);
        attrCount = attrs->getCount();
        for (j = 0; j < attrCount; j++) {
            self->_attrStack->pushAttr(attrs->get(j));
        }
        switch (shader->_childMode) {
        case Gap::Sg::igShader::ONE_PER_PASS:
            self->dispatch((Gap::Core::igObject *)shader->getChild(i % childCount));
            break;
        case Gap::Sg::igShader::ALL_PER_PASS:
            for (j = 0; j < childCount; j++) {
                self->dispatch((Gap::Core::igObject *)shader->getChild(j));
            }
            break;
        }
        if (!shader->_passInherit) {
            for (j = attrCount - 1; j >= 0; j--) {
                self->_attrStack->popAttr(attrs->get(j));
            }
            if (modelView != 0) {
                self->_attrStack->popAttr(modelView);
            }
        }
    }
    if (shader->_passInherit) {
        for (i = passCount - 1; i >= 0; i--) {
            if (shader->getPassState(i)) {
                inherited = shader->getPassAttrs(i);
                for (j = inherited->getCount() - 1; j >= 0; j--) {
                    self->_attrStack->popAttr(inherited->get(j));
                }
                modelView = shader->getModelViewMatrix(i);
                if (modelView != 0) {
                    self->_attrStack->popAttr(modelView);
                }
            }
        }
    }
    self->_attrStack->popAttr(self->_matrixOptimization);
    return 0;
}

int igCommonTraversal_TraverseTransform(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igTransform *transform) {
    return igTransform_TraverseChildrenAndPopMatrix(igTransform_PushMatrix(transform, traversal), transform, traversal);
}

/* Hands the lights to the sorter and keeps their position and direction in the world, which the shaders read. */
int igCommonTraversal_TraverseLightSet(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igLightSet *lightSet) {
    igVec3f position;
    igVec3f direction;
    float matrix[16];
    int i;
    traversal->_sorter->addLightSet(lightSet, traversal->_attrStack);
    igMatrix44f_Multiply(matrix, ((Gap::Attrs::igModelViewMatrixAttr *)traversal->_attrStack->getTopOrDefault(Gap::Attrs::igModelViewMatrixAttr::getClassMeta()))->_m.m, traversal->_viewMatInv.m);
    for (i = 0; i < lightSet->_lights->_count; i++) {
        Gap::Attrs::igLightAttr *light = lightSet->_lights->get(i);
        Vec3f_TransformProjective(position.vec, light->getPosition().vec, matrix);
        light->_cachedPosition = position;
        if (light->_lightType == IG_GFX_LIGHT_TYPE_DIRECTIONAL || light->_lightType == IG_GFX_LIGHT_TYPE_SPOT) {
            Vec3f_TransformDirection(direction.vec, light->getDirection().vec, matrix);
            light->_cachedDirection = direction;
        }
    }
    return 0;
}

/* Draws the graph from its compiled attributes, or its children where it can not be compiled. */
int igCommonTraversal_TraverseCompiledGraph(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igCompiledGraph *graph) {
    Gap::Sg::igSorter *sorter = traversal->_sorter;
    sorter->closeDisplayList(traversal->_attrStack);
    const int status = graph->update(traversal);
    if (status == 0) {
        sorter->_dlist->append(graph->_attributes->getArray(), graph->_attributes->_count);
        return 0;
    }
    if (status == 4 || status == 1) {
        return 0;
    }
    if (igTraversal_TraverseChildren(traversal, graph) == 2) {
        return 2;
    }
    return 0;
}

int igCommonTraversal_TraverseLightStateSet(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igLightStateSet *set) {
    int i;
    int count = set->_lightEnables->_count;
    for (i = 0; i < count; i++) {
        traversal->_attrStack->pushLightState(set->_lightEnables->get(i));
    }
    igTraversal_TraverseChildren(traversal, set);
    for (count = count - 1; count >= 0; count--) {
        traversal->_attrStack->popLightState(set->_lightEnables->get(count));
    }
    return 0;
}

/* Draws the child for the distance of the levels' centre from the viewer; the ranges are squared distances. */
int igCommonTraversal_TraverseLod(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igLod *lod) {
    igVec3f viewCenter;
    igVec3f center = lod->_center;
    Vec3f_TransformProjective(viewCenter.vec, center.vec, ((Gap::Attrs::igModelViewMatrixAttr *)traversal->_attrStack->getTopOrDefault(Gap::Attrs::igModelViewMatrixAttr::getClassMeta()))->_m.m);
    Gap::Sg::igNode *child = lod->select(viewCenter[0] * viewCenter[0] + viewCenter[1] * viewCenter[1] + viewCenter[2] * viewCenter[2]);
    if (child != 0) {
        if (traversal->dispatch(child) == 2) {
            return 2;
        }
        return 0;
    }
    return 0;
}

int igCommonTraversal_TraverseBumpMapShader(Gap::Sg::igTraversal *base, Gap::Sg::igBumpMapShader *shader) {
    Gap::Sg::igCommonTraversal *traversal = (Gap::Sg::igCommonTraversal *)base;
    traversal->_attrStack->pushOverride(traversal->_matrixOptimization);
    shader->shade(traversal);
    traversal->_attrStack->popOverride(traversal->_matrixOptimization);
    return 0;
}

int igCommonTraversal_TraverseCartoonShader(Gap::Sg::igTraversal *base, Gap::Sg::igCartoonShader *shader) {
    Gap::Sg::igCommonTraversal *traversal = (Gap::Sg::igCommonTraversal *)base;
    traversal->_attrStack->pushAttr(traversal->_matrixOptimization);
    shader->shade(traversal);
    traversal->_attrStack->popAttr(traversal->_matrixOptimization);
    return 0;
}

/* Draws the children once per pass, with the pass's attributes pushed. The first time, the passes are made for the
 * number of texture stages the hardware has, at most two where a pass from the third on is not a plain texture. */
int igCommonTraversal_TraverseMultiTextureShader(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igMultiTextureShader *shader) {
    Gap::Sg::igAttrStackManager *manager = traversal->_attrStack;
    if (!shader->_isOptimized) {
        shader->_numTextureStages = traversal->_capabilityManager->getCapability(IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES_PSX2);
        int i;
        int count = shader->_attrLists->_count;
        if (count > 2 && shader->_numTextureStages > 2) {
            for (i = 2; i < count; i++) {
                int function = ((Gap::Attrs::igTextureFunctionAttr *)shader->getAttr(i, 1))->_mode;
                if (function == 1 || function == 4 || function == 2) {
                    shader->_numTextureStages = 2;
                    break;
                }
            }
        }
        shader->optimizePasses();
    }
    int passCount = shader->_platformAttrLists->_count;
    if (passCount > 1) {
        traversal->_attrStack->fastPushAttr(traversal->_matrixOptimization);
    }
    traversal->_sorter->beginCompoundRenderPackage(false);
    for (int pass = 0; pass < passCount; pass++) {
        Gap::Attrs::igAttrList *attrs = shader->_platformAttrLists->get(pass);
        Gap::Attrs::igAttr *const *data = attrs->getArray();
        for (int i = 0; i < attrs->_count; i++) {
            manager->fastPushAttr(data[i]);
        }
        igTraversal_TraverseChildren(traversal, shader);
        for (int i = attrs->_count - 1; i >= 0; i--) {
            manager->fastPopAttr(data[i]);
        }
    }
    traversal->_sorter->endCompoundRenderPackage();
    if (passCount > 1) {
        traversal->_attrStack->fastPopAttr(traversal->_matrixOptimization);
    }
    return 0;
}

int igCommonTraversal_TraversePlanarShadowShader(Gap::Sg::igTraversal *base, Gap::Sg::igPlanarShadowShader *shader) {
    Gap::Sg::igCommonTraversal *traversal = (Gap::Sg::igCommonTraversal *)base;
    traversal->_attrStack->pushAttr(traversal->_matrixOptimization);
    shader->shade(traversal);
    traversal->_attrStack->popAttr(traversal->_matrixOptimization);
    return 0;
}

int igCommonTraversal_TraverseProjectiveShadowShader(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igProjectiveShadowShader *shader) {
    shader->shade(traversal);
    return 0;
}

int igCommonTraversal_TraverseSelfShadowShader(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igSelfShadowShader *shader) {
    traversal->_attrStack->fastPushAttr(traversal->_matrixOptimization);
    shader->shade(traversal);
    traversal->_attrStack->fastPopAttr(traversal->_matrixOptimization);
    return 0;
}

int igCommonTraversal_TraverseDOFShader(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igDOFShader *shader) {
    shader->shade(traversal);
    return 0;
}

/* Keeps the matrix the recorder's children stand at, in the world and in view space. */
int igCommonTraversal_TraverseTransformRecorder(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igTransformRecorder *recorder) {
    float world[16];
    igMatrix44f_Multiply(world, ((Gap::Attrs::igModelViewMatrixAttr *)traversal->_attrStack->getTopOrDefault(Gap::Attrs::igModelViewMatrixAttr::getClassMeta()))->_m.m, traversal->_viewMatInv.m);
    recorder->setMatrix((const igMatrix44f *)world);
    recorder->setMvmMatrix(&((Gap::Attrs::igModelViewMatrixAttr *)traversal->_attrStack->getTopOrDefault(Gap::Attrs::igModelViewMatrixAttr::getClassMeta()))->_m);
    if (igTraversal_TraverseChildren(traversal, recorder) == 2) {
        return 2;
    }
    return 0;
}

namespace Gap {
namespace Sg {

void igTransformRecorder::setMvmMatrix(const igMatrix44f *matrix) {
    igMatrix44f_Copy(_mvm.m, matrix->m);
}

void igTransformRecorder::setMatrix(const igMatrix44f *matrix) {
    igMatrix44f_Copy(_m.m, matrix->m);
}
}
}

/* Traverses the children at the time the transform makes of the traversal's. */
int igCommonTraversal_TraverseTimeTransform(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igTimeTransform *transform) {
    Gap::Sg::igAttrStackManager *manager;
    Gap::Sg::igTimeAttrPool *pool;
    Gap::Attrs::igTimeAttr *attr;
    long long time;
    int result;
    manager = traversal->_attrStack;
    pool = traversal->_timePool;
    attr = pool->allocate();
    time = transform->getTransformedTime(traversal->getTime());
    traversal->pushTime(time);
    attr->set(time);
    manager->pushAttr(attr);
    result = igTraversal_TraverseChildren(traversal, transform);
    manager->popAttr(attr);
    traversal->popTime();
    if (result == 2) {
        return 2;
    }
    return 0;
}

int igCommonTraversal_TraverseShader2(Gap::Sg::igTraversal *base, Gap::Sg::igShader2 *shader) {
    Gap::Sg::igCommonTraversal *traversal = (Gap::Sg::igCommonTraversal *)base;
    if (shader->configureRequired() && !shader->configure(traversal->_capabilityManager)) {
        return igTraversal_TraverseChildren(traversal, shader);
    }
    shader->update(traversal);
    const bool useRenderPackage = shader->getRenderPackageState();
    if (useRenderPackage) {
        traversal->_sorter->beginCompoundRenderPackage(shader->isTransparent());
    }
    const int result = shader->shade(traversal);
    if (useRenderPackage) {
        traversal->_sorter->endCompoundRenderPackage();
    }
    return result;
}

int igCommonTraversal_TraverseEnvironmentMapShader2(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igEnvironmentMapShader2 *shader) {
    shader->setRenderPackageState(false);
    shader->shade(traversal);
    return 0;
}

/* The same with the state on; nothing in the game refers to it. */
int igSelfShadowShader_TraverseEnvironmentMapShader2(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igEnvironmentMapShader2 *shader) {
    shader->setRenderPackageState(true);
    shader->shade(traversal);
    return 0;
}

int igCommonTraversal_TraverseModelViewMatrixBoneSelect(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igModelViewMatrixBoneSelect *select) {
    float matrix[16];
    Gap::Sg::igAttrStackManager *manager = traversal->_attrStack;
    Gap::Sg::igModelViewMatrixAttrPool *pool = traversal->_matrixPool;
    Gap::Attrs::igModelViewMatrixAttr *attr = pool->allocate();
    Gap::Sg::igNonRefCountedTransformList *palettes = traversal->_boneMatrixPaletteList;
    const int index = select->_matrixIndex;
    igMatrix44f *palette;
    if (palettes->_count > 0) {
        palette = (igMatrix44f *)palettes->get(palettes->_count - 1);
    } else {
        palette = 0;
    }
    if (palette == 0) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    igMatrix44f_Multiply(matrix, palette[index].m, palette->m);
    attr->setMatrix((const igMatrix44f &)matrix);
    manager->pushAttr(attr);
    const int result = igTraversal_TraverseChildren(traversal, select);
    manager->popAttr(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
    if (result == 2) {
        return 2;
    }
    return 0;
}

/* Gathers the matrices the node's geometry blends by from the pushed palette and draws the node under them. */
int igCommonTraversal_TraverseBlendMatrixSelect(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igBlendMatrixSelect *select) {
    igMatrix44f *out;
    int result;
    igMatrix44f *palette;
    Gap::Attrs::igBlendMatricesAttr *attr;
    Gap::Sg::igNonRefCountedTransformList *palettes;
    int i;
    Gap::Sg::igBlendMatricesAttrPool *pool;
    Gap::Sg::igAttrStackManager *manager;
    manager = traversal->_attrStack;
    pool = traversal->_blendMatricesAttrPool;
    attr = pool->allocate();
    palettes = traversal->_blendMatrixPaletteList;
    palette = 0;
    if (palettes->_count > 0) {
        palette = (igMatrix44f *)palettes->get(palettes->_count - 1);
    }
    const unsigned int count = select->_blendMatrixIndices->_count;
    if (attr->_matrixCacheCapacity < count) {
        if (attr->_matrixCache != 0) {
            attr->free((void *)attr->_matrixCache);
        }
        attr->_matrixCache = (int)attr->mallocAligned(count * sizeof(igMatrix44f), 16);
        attr->_matrixCacheCapacity = count;
    }
    attr->_currentMatrixCount = count;
    out = attr->getMatrixArray();
    for (i = 0; i < select->_blendMatrixIndices->_count; i++, out++) {
        igMatrix44f_Copy(out->m, palette[select->_blendMatrixIndices->get(i)].m);
    }
    manager->pushAttr(attr);
    result = igCommonTraversal_TraverseAttrSet(traversal, select);
    manager->popAttr(attr);
    if (result == 2) {
        return 2;
    }
    return 0;
}

/* Draws what the segment's name is overridden with, the override switched off below it, or else its children. */
int igCommonTraversal_TraverseSegment(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igSegment *segment) {
    int result;
    Gap::Sg::igNode *override = traversal->getSegmentOverride(segment->getName());
    if (override != 0) {
        traversal->pushSegmentOverride(segment->getName(), 0);
        result = traversal->dispatch(override);
        traversal->popSegmentOverride(segment->getName());
    } else {
        result = igTraversal_TraverseChildren(traversal, segment);
    }
    return result;
}

int igCommonTraversal_TraverseTimeSwitch(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igTimeSwitch *node) {
    const long long time = traversal->getTime();
    igSmartPointer<Gap::Sg::igNode> child(node->getNode((double)(time / 1000000000) + (double)(time % 1000000000) / 1000000000), kRetainReference);
    if (child == 0) {
        return 0;
    }
    return traversal->dispatch(child);
}
