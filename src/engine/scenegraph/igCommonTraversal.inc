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
            { igActor::getClassMeta(), igCommonTraverseActor },
            { igProjectiveShadowShader::getClassMeta(), igCommonTraverseProjectiveShadowShader },
            { g_igSelfShadowShader_metaObject, igCommonTraverseSelfShadowShader },
            { g_igDOFShader_metaObject, igCommonTraverseDOFShader },
            { igSegment::getClassMeta(), igCommonTraverseSegment },
            { igEnvironmentMapShader2::getClassMeta(), igCommonTraverseEnvironmentMapShader2 },
            { g_igInverseKinematicsHandle_metaObject, igCommonTraverseInverseKinematicsHandle },
            { g_igInverseKinematicsSolver_metaObject, igCommonTraverseInverseKinematicsSolver },
            { g_igInverseKinematicsJoint_metaObject, igCommonTraverseInverseKinematicsJoint },
            { g_igMultiTextureShader_metaObject, igCommonTraverseMultiTextureShader },
            { g_igMultiResolutionMeshInstance_metaObject, igCommonTraverseMultiResolutionMeshInstance },
            { g_igCartoonShader_metaObject, igCommonTraverseCartoonShader },
            { g_igBumpMapShader_metaObject, igCommonTraverseBumpMapShader },
            { Gap::Sg::igJoint::getClassMeta(), igCommonTraverseJoint },
            { g_igMorphInstance_metaObject, igCommonTraverseMorphInstance },
            { g_igMorphInstance2_metaObject, igCommonTraverseMorphInstance2 },
            { igLod::getClassMeta(), igCommonTraverseLod },
            { igLightStateSet::getClassMeta(), igCommonTraverseLightStateSet },
            { igLightSet::getClassMeta(), igCommonTraverseLightSet },
            { igGeometry::getClassMeta(), igCommonTraverseGeometry },
            { igPlanarShadowShader::getClassMeta(), igCommonTraversePlanarShadowShader },
            { g_igShader_metaObject, igCommonTraverseShader },
            { g_igShader2_metaObject, igCommonTraverseShader2 },
            { igBlendMatrixSelect::getClassMeta(), igCommonTraverseBlendMatrixSelect },
            { igOverrideAttrSet::getClassMeta(), igCommonTraverseOverrideAttributeSet },
            { igAttrSet::getClassMeta(), igCommonTraverseAttributeSet },
            { igTransform::getClassMeta(), igCommonTraverseTransform },
            { igBillboard::getClassMeta(), igCommonTraverseBillboard },
            { igSwitch::getClassMeta(), igCommonTraverseSwitch },
            { igTransformRecorder::getClassMeta(), igCommonTraverseTransformRecorder },
            { g_igTimeTransform_metaObject, igCommonTraverseTimeTransform },
            { Gap::Sg::igCompiledGraph::getClassMeta(), igCommonTraverseCompiledGraph },
            { igModelViewMatrixBoneSelect::getClassMeta(), igCommonTraverseModelViewMatrixBoneSelect },
            { g_igTimeSwitch_metaObject, igCommonTraverseTimeSwitch },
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
    Gap::Attrs::igVertexBlendMatrixListAttr::arkRegister();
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
    _viewMat = *mat;
    _viewMatInv.invert(*mat);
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
            igSmartPointer<igVisualContextAttrDefaultManager> manager = igVisualContextAttrDefaultManager::_instantiateRefFromPool(getMemoryPool());
            manager->setVisualContext(vc);
            _defaultManager = manager;
            changed = true;
        }
        if (_capabilityManager == 0) {
            igSmartPointer<igVisualContextCapabilityManager> manager = igVisualContextCapabilityManager::_instantiateRefFromPool(getMemoryPool());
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

/* Orders the override names. */
static int compareSegmentNames(igStringObj *const *a, igStringObj *const *b) {
    return strcmp((*a)->getBuffer(), (*b)->getBuffer());
}

/* The names stay sorted, and the list of each name's overrides stands at the name's index. */
void igCommonTraversal::pushSegmentOverride(const char *segmentName, igNode *override)
{
    igNodeList *stack;
    igMemoryPoolView *pool = getMemoryPool();
    pool = g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleTemporary);
    igStringObj *name = igStringObj::_instantiateFromPool(pool);
    name->set(segmentName);
    name->toLower();
    igObjectList *names = (igObjectList *)_segmentOverrideNames.get();
    int index = names->sortedFind((igObject *)name, (igCompareFunction *)compareSegmentNames);
    if (index < 0) {
        igObjectList *sorted = (igObjectList *)_segmentOverrideNames.get();
        index = sorted->sortedAdd((igObject *)name, (igCompareFunction *)compareSegmentNames);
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
    index = _segmentOverrideNames->sortedFindByValue(segmentName, strcasecmp);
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
    const int index = _segmentOverrideNames->sortedFindByValue(segmentName, strcasecmp);
    if (index < 0) {
        return 0;
    }
    igNodeList *stack = _segmentOverrideStacks->get(index);
    return stack->get(stack->_count - 1);
}

IG_TRAVERSAL_RETURN igCommonTraverseSwitch(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    int i;
    igSwitch *group = (igSwitch *)object;
    Gap::Core::igBitMask *mask = group->_childMask;
    int count = group->getChildCount();
    for (i = 0; i < count; i++) {
        if (mask->isOn(i)) {
            const IG_TRAVERSAL_RETURN result = traversal->dispatch(group->getChild(i));
            if (result == IG_TRAVERSAL_PRUNE) {
                break;
            }
            if (result == IG_TRAVERSAL_STOP) {
                return IG_TRAVERSAL_STOP;
            }
        }
    }
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseMorphInstance(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igGeometry *instance = (igGeometry *)object;
    if (instance->_flags & igNode::IS_INVISIBLE) {
        return IG_TRAVERSAL_CONTINUE;
    }
    ((igMorphInstance *)instance)->update(traversal->getTime());
    return igCommonTraverseGeometry(traversal, instance);
}

IG_TRAVERSAL_RETURN igCommonTraverseMorphInstance2(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igGeometry *instance = (igGeometry *)object;
    if (instance->_flags & igNode::IS_INVISIBLE) {
        return IG_TRAVERSAL_CONTINUE;
    }
    ((igMorphInstance2 *)instance)->update(traversal->getTime());
    traversal->_attrStack->pushAttr(traversal->_normalizeNormalsEnable);
    const IG_TRAVERSAL_RETURN result = igCommonTraverseGeometry(traversal, instance);
    traversal->_attrStack->popAttr(traversal->_normalizeNormalsEnable);
    return result;
}

/* Draws the mesh at a resolution chosen by the distance of its centre from the viewer: full up to the near one,
 * none from the far one on, and between them by the instance's falloff. */
IG_TRAVERSAL_RETURN igCommonTraverseMultiResolutionMeshInstance(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igMultiResolutionMeshInstance *instance = (igMultiResolutionMeshInstance *)object;
    igVec3f viewCenter;
    igVec3f center = instance->_center;
    Gap::Attrs::igModelViewMatrixAttr *mvm = (Gap::Attrs::igModelViewMatrixAttr *)traversal->_attrStack->getTopOrDefault(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
    const igMatrix44f &matrix = mvm->_m;
    if (instance->_flags & igNode::IS_INVISIBLE) {
        return IG_TRAVERSAL_CONTINUE;
    }
    viewCenter.transformPoint(center, matrix);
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
    return igCommonTraverseGeometry(traversal, (igGeometry *)instance);
}

/* Makes the matrix of a transform for its target, pushes it on the attribute stack and keeps it on the
 * transform. */
igMatrix44f *pushTransformMatrix(igTransform *self, igCommonTraversal *traversal) {
    self->update(traversal->getTime());
    int target = self->_target;
    const igMatrix44f *parent = 0;
    Gap::Sg::igAttrStackManager *manager = traversal->_attrStack;
    switch (target) {
    case 0: {
        Gap::Attrs::igModelViewMatrixAttr *top = (Gap::Attrs::igModelViewMatrixAttr *)manager->getTop(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
        if (top != 0) {
            parent = &top->_m;
        }
        Gap::Attrs::igModelViewMatrixAttr *attr = traversal->_matrixPool->allocate();
        if (parent != 0) {
            attr->_m.multiply(self->_m, *parent);
        } else {
            attr->setMatrix(self->_m);
        }
        manager->fastPushAttr(attr);
        self->_mvm = attr;
        return &attr->_m;
    }
    case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: {
        int unit = target - 9;
        Gap::Attrs::igTextureMatrixAttr *top = (Gap::Attrs::igTextureMatrixAttr *)manager->getTop(Gap::Attrs::igTextureMatrixAttr::getClassMeta(), unit);
        if (top != 0) {
            parent = &top->_m;
        }
        Gap::Attrs::igTextureMatrixAttr *attr = traversal->_texMatPool->allocate();
        attr->setOutputElementCount(-1);
        attr->setProjectiveState(false);
        attr->setUnitID((short)unit);
        if (parent != 0) {
            attr->getMatrix()->multiply(self->_m, *parent);
        } else {
            attr->setMatrix(self->_m);
        }
        manager->fastPushAttr(attr);
        self->_mvm = attr;
        return attr->getMatrix();
    }
    default: {
        int blendIndex = target - 1;
        Gap::Attrs::igVertexBlendMatrixAttr *top = (Gap::Attrs::igVertexBlendMatrixAttr *)manager->getTop(Gap::Attrs::igVertexBlendMatrixAttr::getClassMeta(), blendIndex);
        if (top != 0) {
            parent = top->getMatrix();
        }
        Gap::Attrs::igVertexBlendMatrixAttr *attr = traversal->_blendMatrixPool->allocate();
        attr->setUnitID((short)blendIndex);
        if (parent != 0) {
            attr->getMatrix()->multiply(self->_m, *parent);
        } else {
            attr->setMatrix(self->_m);
        }
        manager->fastPushAttr(attr);
        self->_mvm = attr;
        return attr->getMatrix();
    }
    }
}

IG_TRAVERSAL_RETURN traverseChildrenAndPopMatrix(igMatrix44f *matrix, igTransform *self, igCommonTraversal *traversal) {
    int target;
    IG_TRAVERSAL_RETURN result;
    igAttrStackManager *manager;
    int unit;
    igMetaObject *meta;
    manager = traversal->_attrStack;
    target = self->_target;
    result = igTraverseGroup(traversal, self);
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
    if (result == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseActor(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igActor *actor = (igActor *)object;
    return actor->traverse(traversal);
}

inline void igActor::pushMatrixPalettes(igCommonTraversal *trav) {
    trav->pushBoneMatrixPalette(getBoneMatrixCacheArray());
    trav->pushBlendMatrixPalette(getBlendMatrixCacheArray(), getAnimationSystem()->getJointCount());
}

inline void igActor::popMatrixPalettes(igCommonTraversal *trav) {
    trav->popBoneMatrixPalette();
    trav->popBlendMatrixPalette();
}

inline IG_TRAVERSAL_RETURN igActor::render(igCommonTraversal *trav) {
    IG_TRAVERSAL_RETURN result;
    pushMatrixPalettes(trav);
    if (_appearance) {
        result = _appearance->traverse(trav);
    } else {
        result = IG_TRAVERSAL_CONTINUE;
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
IG_TRAVERSAL_RETURN igActor::traverse(igCommonTraversal *trav) {
    igMatrix44f *animation;
    igAnimationHierarchy *hierarchy;
    igAnimationModifierList *modifiers;
    igMatrix44f *bones;
    if (_update) {
        _mvmWhenTraversed = *currentModelViewMatrix(trav)->getMatrix();
        _inverseViewWhenTraversed = trav->_viewMatInv;
        if (_modifierList->getCount() == 0 && _forceActorCacheUse == 0) {
            _actorCacheUsed = 0;
        } else {
            _actorCacheUsed = 1;
        }
        const igMatrix44f *world = &_mvmWhenTraversed;
        const igMatrix44f *root = (const igMatrix44f *)((char *)this + k_transform->_offset);
        getBoneMatrixCacheArray()->multiply(*root, *world);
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
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseJoint(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igJoint *joint = (igJoint *)object;
    igAttrStack *stack = traversal->_attrStack->getStack(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
    if (!stack->isEmpty()) {
        const igMatrix44f *combined = ((Gap::Attrs::igModelViewMatrixAttr *)stack->getTop())->getMatrix();
        joint->traverseJoint(traversal, *combined, traversal->getTime());
    } else {
        igMatrix44f identity;
        joint->traverseJoint(traversal, identity, traversal->getTime());
    }
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseInverseKinematicsHandle(igTraversal *base, igObject *object) {
    igInverseKinematicsHandle *handle = (igInverseKinematicsHandle *)object;
    igCommonTraversal *traversal = (igCommonTraversal *)base;
    igMatrix44f *matrix = pushTransformMatrix(handle, traversal);
    *(igMatrix44f *)((char *)handle + g_igInverseKinematicsHandle_matrixField->_offset) = *matrix;
    return traverseChildrenAndPopMatrix(matrix, handle, traversal);
}

/* Traverses the joint of an inverse kinematics chain, whose handle finds the matrix it started from in the joint. */
IG_TRAVERSAL_RETURN igCommonTraverseInverseKinematicsJoint(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igJoint *joint = (igJoint *)object;
    joint->update(traversal->getTime());
    igAttrStack *stack = traversal->_attrStack->getStack(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
    const igMatrix44f *parent = 0;
    Gap::Attrs::igModelViewMatrixAttr *mvm = (Gap::Attrs::igModelViewMatrixAttr *)(stack->isEmpty() ? 0 : stack->getTop());
    if (mvm != 0) {
        parent = &mvm->_m;
    }
    igMatrix44f *start = (igMatrix44f *)((char *)joint + g_igInverseKinematicsJoint_matrixField->_offset);
    if (parent != 0) {
        *start = *parent;
    } else {
        start->makeIdentity();
    }
    return igCommonTraverseJoint(traversal, joint);
}

/* Solves the chains, then draws each from its first joint, with the matrix the handle left in the joint pushed. */
IG_TRAVERSAL_RETURN igCommonTraverseInverseKinematicsSolver(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igInverseKinematicsSolver *solver = (igInverseKinematicsSolver *)object;
    solver->solve();
    igAttrStackManager *manager = traversal->_attrStack;
    const int count = solver->_handles->_count;
    for (int i = 0; i < count; i++) {
        igJoint *joint = igInverseKinematicsHandle_GetJoint((igInverseKinematicsHandle *)solver->_handles->get(i), 0);
        const igMatrix44f &start = *(const igMatrix44f *)((char *)joint + g_igInverseKinematicsJoint_matrixField->_offset);
        Gap::Attrs::igModelViewMatrixAttr *attr = traversal->_matrixPool->allocate();
        attr->setMatrix(start);
        manager->pushAttr(attr);
        igCommonTraverseInverseKinematicsJoint(traversal, joint);
        manager->popAttr(attr);
    }
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseBillboard(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igBillboard *billboard = (igBillboard *)object;
    igMatrix44f transform(0);
    igMatrix44f model(0);
    const igMatrix44f *viewInverse = &traversal->_viewMatInv;
    Gap::Attrs::igModelViewMatrixAttr *top = (Gap::Attrs::igModelViewMatrixAttr *)traversal->_attrStack->getTop(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
    if (top != 0) {
        model.multiply(top->_m, *viewInverse);
        billboard->computeTransform(&transform, &model, viewInverse);
    } else {
        billboard->computeTransform(&transform, &g_matrix44Identity, viewInverse);
    }
    Gap::Attrs::igModelViewMatrixAttr *attr = traversal->_matrixPool->allocate();
    billboard->_mvm = attr;
    attr->_m.multiply(transform, traversal->_viewMat);
    traversal->_attrStack->pushAttr(attr);
    const IG_TRAVERSAL_RETURN result = igTraverseGroup(traversal, billboard);
    traversal->_attrStack->popAttr(attr);
    if (result == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseOverrideAttributeSet(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igOverrideAttrSet *set = (igOverrideAttrSet *)object;
    Gap::Attrs::igAttrList *attrs = set->_attributes;
    igAttrStackManager *manager = traversal->_attrStack;
    Gap::Attrs::igAttr *const *p = attrs->getArray();
    Gap::Attrs::igAttr *const *limit = p + attrs->_count;
    for (; p < limit; p++) {
        manager->fastPushOverride(*p);
    }
    if (set->_trigger) {
        traversal->_attrStack->flushUpdateAttrs(traversal->_flushedAttrs);
        traversal->_sorter->_dlist->append(traversal->_flushedAttrs->getArray(), traversal->_flushedAttrs->_count);
    }
    const IG_TRAVERSAL_RETURN result = igTraverseGroup(traversal, set);
    if (p != 0) {
        limit = attrs->getArray();
        for (p--; p >= limit; p--) {
            manager->fastPopOverride(*p);
        }
    }
    if (result == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseAttributeSet(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igAttrSet *set = (igAttrSet *)object;
    Gap::Attrs::igAttrList *attrs = set->_attributes;
    igAttrStackManager *manager = traversal->_attrStack;
    Gap::Attrs::igAttr *const *p = attrs->getArray();
    Gap::Attrs::igAttr *const *limit = p + attrs->_count;
    for (; p < limit; p++) {
        manager->fastPushAttr(*p);
    }
    if (set->_trigger) {
        traversal->_attrStack->flushUpdateAttrs(traversal->_flushedAttrs);
        traversal->_sorter->_dlist->append(traversal->_flushedAttrs->getArray(), traversal->_flushedAttrs->_count);
    }
    const IG_TRAVERSAL_RETURN result = igTraverseGroup(traversal, set);
    if (p != 0) {
        limit = attrs->getArray();
        for (p--; p >= limit; p--) {
            manager->fastPopAttr(*p);
        }
    }
    if (result == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}
}
}

/* A vertex-blend matrix list attribute's list of matrix objects. */
static inline Gap::Core::igObjectList *matrixList(Gap::Attrs::igVertexBlendMatrixListAttr *attr) {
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

namespace Gap {
namespace Sg {

IG_TRAVERSAL_RETURN igCommonTraverseGeometry(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igGeometry *geometry = (igGeometry *)object;
    bool blended;
    bool pushedModelView;
    Gap::Attrs::igVertexBlendMatrixListAttr *blendList;
    int count;
    Gap::Attrs::igModelViewMatrixAttr *modelView;
    if (!geometry->_trigger) {
        return IG_TRAVERSAL_CONTINUE;
    }
    if (geometry->_flags & igNode::IS_INVISIBLE) {
        return IG_TRAVERSAL_CONTINUE;
    }
    igMetaObject *listMeta = Gap::Attrs::igVertexBlendMatrixListAttr::getClassMeta();
    blendList = 0;
    blended = !traversal->_attrStack->getStack(listMeta)->isEmpty();
    pushedModelView = false;
    modelView = 0;
    if (blended) {
        modelView = Gap::Attrs::igModelViewMatrixAttr::getIdentityAttr();
        traversal->_attrStack->pushAttr(modelView);
        igVertexBlendMatrixListAttrPool *listPool = traversal->_vertexBlendMatListPool;
        igMatrixObjectPool *matrixPool = traversal->_matrixObjectPool;
        Gap::Attrs::igVertexBlendMatrixListAttr *source = (Gap::Attrs::igVertexBlendMatrixListAttr *)traversal->_attrStack->getTop(listMeta);
        blendList = listPool->allocate();
        count = matrixList(source)->getCount();
        matrixList(blendList)->setCount(count);
        matrixList(blendList)->setCapacityToCount();
        if (blendList->_currentMatrixCount < count) {
            blendList->_matrixCache = (igMatrix44f *)Memory_ReallocateAligned(blendList->_matrixCache, count << 6, 16);
            blendList->_currentMatrixCount = count;
        }
        blendList->setSkeletonTransform(*(const igMatrix44f *)((const char *)source + Gap::Attrs::igVertexBlendMatrixListAttr::k_skeletonTransform->_offset),
                                        *(const igMatrix44f *)((const char *)source + Gap::Attrs::igVertexBlendMatrixListAttr::k_skeletonInverseTransform->_offset));
        for (int i = 0; i < count; i++) {
            Gap::Utils::igMatrixObject *matrix = matrixPool->allocate();
            matrix->_m = *((Gap::Utils::igMatrixObject *)matrixList(source)->get(i))->getMatrix();
            matrixList(blendList)->set(i, matrix);
        }
        traversal->_attrStack->pushAttr((Gap::Attrs::igAttr *)blendList);
    } else if (((Gap::Attrs::igVertexBlendStateAttr *)traversal->_attrStack->getTopOrDefault(Gap::Attrs::igVertexBlendStateAttr::getClassMeta()))->_enabled) {
        igNonRefCountedTransformList *palettes = traversal->_boneMatrixPaletteList;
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
    return IG_TRAVERSAL_CONTINUE;
}

/* Draws the children once for each pass that is on, with the pass's attributes and matrix pushed; where the passes
 * inherit, they stay pushed until the last is drawn. */
IG_TRAVERSAL_RETURN igCommonTraverseShader(igTraversal *trav, igObject *object) {
    igCommonTraversal *self = (igCommonTraversal *)trav;
    igShader *shader = (igShader *)object;
    Gap::Attrs::igAttrList *attrs;
    int attrCount;
    int childCount;
    const igMatrix44f *matrix;
    const igMatrix44f *base;
    int j;
    int i;
    Gap::Attrs::igModelViewMatrixAttr *modelView;
    int passCount;
    Gap::Attrs::igAttrList *inherited;
    childCount = shader->getChildCount();
    if (childCount == 0) {
        return IG_TRAVERSAL_CONTINUE;
    }
    base = self->getTopMatrix();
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
                product.multiply(*matrix, *(const igMatrix44f *)base);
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
        case igShader::ONE_PER_PASS:
            self->dispatch((Gap::Core::igObject *)shader->getChild(i % childCount));
            break;
        case igShader::ALL_PER_PASS:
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
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseTransform(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igTransform *transform = (igTransform *)object;
    return traverseChildrenAndPopMatrix(pushTransformMatrix(transform, traversal), transform, traversal);
}

/* Hands the lights to the sorter and keeps their position and direction in the world, which the shaders read. */
IG_TRAVERSAL_RETURN igCommonTraverseLightSet(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igLightSet *lightSet = (igLightSet *)object;
    igVec3f position;
    igVec3f direction;
    igMatrix44f matrix(0);
    int i;
    traversal->_sorter->addLightSet(lightSet, traversal->_attrStack);
    matrix.multiply(*traversal->getTopMatrix(), traversal->_viewMatInv);
    for (i = 0; i < lightSet->_lights->_count; i++) {
        Gap::Attrs::igLightAttr *light = lightSet->_lights->get(i);
        position.transformPoint(light->getPosition(), matrix);
        light->_cachedPosition = position;
        if (light->_lightType == IG_GFX_LIGHT_TYPE_DIRECTIONAL || light->_lightType == IG_GFX_LIGHT_TYPE_SPOT) {
            direction.transformVector(light->getDirection(), matrix);
            light->_cachedDirection = direction;
        }
    }
    return IG_TRAVERSAL_CONTINUE;
}

/* Draws the graph from its compiled attributes, or its children where it can not be compiled. */
IG_TRAVERSAL_RETURN igCommonTraverseCompiledGraph(igTraversal *trav, igObject *object) {
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    igCompiledGraph *graph = (igCompiledGraph *)object;
    igSorter *sorter = traversal->_sorter;
    sorter->closeDisplayList(traversal->_attrStack);
    const int status = graph->update(traversal);
    if (status == 0) {
        sorter->_dlist->append(graph->_attributes->getArray(), graph->_attributes->_count);
        return IG_TRAVERSAL_CONTINUE;
    }
    if (status == 4 || status == 1) {
        return IG_TRAVERSAL_CONTINUE;
    }
    if (igTraverseGroup(traversal, graph) == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseLightStateSet(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igLightStateSet *set = (igLightStateSet *)object;
    int i;
    int count = set->_lightEnables->_count;
    for (i = 0; i < count; i++) {
        traversal->_attrStack->pushLightState(set->_lightEnables->get(i));
    }
    igTraverseGroup(traversal, set);
    for (count = count - 1; count >= 0; count--) {
        traversal->_attrStack->popLightState(set->_lightEnables->get(count));
    }
    return IG_TRAVERSAL_CONTINUE;
}

/* Draws the child for the distance of the levels' centre from the viewer; the ranges are squared distances. */
IG_TRAVERSAL_RETURN igCommonTraverseLod(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igLod *lod = (igLod *)object;
    igVec3f viewCenter;
    igVec3f center = lod->_center;
    viewCenter.transformPoint(center, *traversal->getTopMatrix());
    igNode *child = lod->select(viewCenter[0] * viewCenter[0] + viewCenter[1] * viewCenter[1] + viewCenter[2] * viewCenter[2]);
    if (child != 0) {
        if (traversal->dispatch(child) == IG_TRAVERSAL_STOP) {
            return IG_TRAVERSAL_STOP;
        }
        return IG_TRAVERSAL_CONTINUE;
    }
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseBumpMapShader(igTraversal *base, igObject *object) {
    igBumpMapShader *shader = (igBumpMapShader *)object;
    igCommonTraversal *traversal = (igCommonTraversal *)base;
    traversal->_attrStack->pushOverride(traversal->_matrixOptimization);
    shader->shade(traversal);
    traversal->_attrStack->popOverride(traversal->_matrixOptimization);
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseCartoonShader(igTraversal *base, igObject *object) {
    igCartoonShader *shader = (igCartoonShader *)object;
    igCommonTraversal *traversal = (igCommonTraversal *)base;
    traversal->_attrStack->pushAttr(traversal->_matrixOptimization);
    shader->shade(traversal);
    traversal->_attrStack->popAttr(traversal->_matrixOptimization);
    return IG_TRAVERSAL_CONTINUE;
}

/* Draws the children once per pass, with the pass's attributes pushed. The first time, the passes are made for the
 * number of texture stages the hardware has, at most two where a pass from the third on is not a plain texture. */
IG_TRAVERSAL_RETURN igCommonTraverseMultiTextureShader(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igMultiTextureShader *shader = (igMultiTextureShader *)object;
    igAttrStackManager *manager = traversal->_attrStack;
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
        igTraverseGroup(traversal, shader);
        for (int i = attrs->_count - 1; i >= 0; i--) {
            manager->fastPopAttr(data[i]);
        }
    }
    traversal->_sorter->endCompoundRenderPackage();
    if (passCount > 1) {
        traversal->_attrStack->fastPopAttr(traversal->_matrixOptimization);
    }
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraversePlanarShadowShader(igTraversal *base, igObject *object) {
    igPlanarShadowShader *shader = (igPlanarShadowShader *)object;
    igCommonTraversal *traversal = (igCommonTraversal *)base;
    traversal->_attrStack->pushAttr(traversal->_matrixOptimization);
    shader->shade(traversal);
    traversal->_attrStack->popAttr(traversal->_matrixOptimization);
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseProjectiveShadowShader(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igProjectiveShadowShader *shader = (igProjectiveShadowShader *)object;
    shader->shade(traversal);
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseSelfShadowShader(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igSelfShadowShader *shader = (igSelfShadowShader *)object;
    traversal->_attrStack->fastPushAttr(traversal->_matrixOptimization);
    shader->shade(traversal);
    traversal->_attrStack->fastPopAttr(traversal->_matrixOptimization);
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseDOFShader(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igDOFShader *shader = (igDOFShader *)object;
    shader->shade(traversal);
    return IG_TRAVERSAL_CONTINUE;
}

/* Keeps the matrix the recorder's children stand at, in the world and in view space. */
IG_TRAVERSAL_RETURN igCommonTraverseTransformRecorder(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igTransformRecorder *recorder = (igTransformRecorder *)object;
    igMatrix44f world(0);
    world.multiply(*traversal->getTopMatrix(), traversal->_viewMatInv);
    recorder->setMatrix(&world);
    recorder->setMvmMatrix(traversal->getTopMatrix());
    if (igTraverseGroup(traversal, recorder) == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}

void igTransformRecorder::setMvmMatrix(const igMatrix44f *matrix) {
    _mvm = *matrix;
}

void igTransformRecorder::setMatrix(const igMatrix44f *matrix) {
    _m = *matrix;
}

/* Traverses the children at the time the transform makes of the traversal's. */
IG_TRAVERSAL_RETURN igCommonTraverseTimeTransform(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igTimeTransform *transform = (igTimeTransform *)object;
    igAttrStackManager *manager;
    igTimeAttrPool *pool;
    Gap::Attrs::igTimeAttr *attr;
    long long time;
    IG_TRAVERSAL_RETURN result;
    manager = traversal->_attrStack;
    pool = traversal->_timePool;
    attr = pool->allocate();
    time = transform->getTransformedTime(traversal->getTime());
    traversal->pushTime(time);
    attr->set(time);
    manager->pushAttr(attr);
    result = igTraverseGroup(traversal, transform);
    manager->popAttr(attr);
    traversal->popTime();
    if (result == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseShader2(igTraversal *base, igObject *object) {
    igShader2 *shader = (igShader2 *)object;
    igCommonTraversal *traversal = (igCommonTraversal *)base;
    if (shader->configureRequired() && !shader->configure(traversal->_capabilityManager)) {
        return igTraverseGroup(traversal, shader);
    }
    shader->update(traversal);
    const bool useRenderPackage = shader->getRenderPackageState();
    if (useRenderPackage) {
        traversal->_sorter->beginCompoundRenderPackage(shader->isTransparent());
    }
    const IG_TRAVERSAL_RETURN result = shader->shade(traversal);
    if (useRenderPackage) {
        traversal->_sorter->endCompoundRenderPackage();
    }
    return result;
}

IG_TRAVERSAL_RETURN igCommonTraverseEnvironmentMapShader2(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igEnvironmentMapShader2 *shader = (igEnvironmentMapShader2 *)object;
    shader->setRenderPackageState(false);
    shader->shade(traversal);
    return IG_TRAVERSAL_CONTINUE;
}

/* The same with the state on; nothing in the game refers to it. */
IG_TRAVERSAL_RETURN igSelfShadowTraverseEnvironmentMapShader2(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igEnvironmentMapShader2 *shader = (igEnvironmentMapShader2 *)object;
    shader->setRenderPackageState(true);
    shader->shade(traversal);
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCommonTraverseModelViewMatrixBoneSelect(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igModelViewMatrixBoneSelect *select = (igModelViewMatrixBoneSelect *)object;
    igMatrix44f matrix(0);
    igAttrStackManager *manager = traversal->_attrStack;
    igModelViewMatrixAttrPool *pool = traversal->_matrixPool;
    Gap::Attrs::igModelViewMatrixAttr *attr = pool->allocate();
    igNonRefCountedTransformList *palettes = traversal->_boneMatrixPaletteList;
    const int index = select->_matrixIndex;
    igMatrix44f *palette;
    if (palettes->_count > 0) {
        palette = (igMatrix44f *)palettes->get(palettes->_count - 1);
    } else {
        palette = 0;
    }
    if (palette == 0) {
        return IG_TRAVERSAL_CONTINUE;
    }
    if (index < 0) {
        return IG_TRAVERSAL_CONTINUE;
    }
    matrix.multiply(palette[index], *palette);
    attr->setMatrix(matrix);
    manager->pushAttr(attr);
    const IG_TRAVERSAL_RETURN result = igTraverseGroup(traversal, select);
    manager->popAttr(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
    if (result == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}

/* Gathers the matrices the node's geometry blends by from the pushed palette and draws the node under them. */
IG_TRAVERSAL_RETURN igCommonTraverseBlendMatrixSelect(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igBlendMatrixSelect *select = (igBlendMatrixSelect *)object;
    igMatrix44f *out;
    IG_TRAVERSAL_RETURN result;
    igMatrix44f *palette;
    Gap::Attrs::igBlendMatricesAttr *attr;
    igNonRefCountedTransformList *palettes;
    int i;
    igBlendMatricesAttrPool *pool;
    igAttrStackManager *manager;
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
            attr->free(attr->_matrixCache);
        }
        attr->_matrixCache = (igMatrix44f *)attr->mallocAligned(count * sizeof(igMatrix44f), 16);
        attr->_matrixCacheCapacity = count;
    }
    attr->_currentMatrixCount = count;
    out = attr->getMatrixArray();
    for (i = 0; i < select->_blendMatrixIndices->_count; i++, out++) {
        *out = palette[select->_blendMatrixIndices->get(i)];
    }
    manager->pushAttr(attr);
    result = igCommonTraverseAttributeSet(traversal, select);
    manager->popAttr(attr);
    if (result == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}

/* Draws what the segment's name is overridden with, the override switched off below it, or else its children. */
IG_TRAVERSAL_RETURN igCommonTraverseSegment(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igSegment *segment = (igSegment *)object;
    IG_TRAVERSAL_RETURN result;
    igNode *override = traversal->getSegmentOverride(segment->getName());
    if (override != 0) {
        traversal->pushSegmentOverride(segment->getName(), 0);
        result = traversal->dispatch(override);
        traversal->popSegmentOverride(segment->getName());
    } else {
        result = igTraverseGroup(traversal, segment);
    }
    return result;
}

IG_TRAVERSAL_RETURN igCommonTraverseTimeSwitch(igTraversal *traversal, igObject *object) {
    igTimeSwitch *node = (igTimeSwitch *)object;
    const long long time = traversal->getTime();
    igSmartPointer<igNode> child(node->getNode((double)(time / 1000000000) + (double)(time % 1000000000) / 1000000000), kRetainReference);
    if (child == 0) {
        return IG_TRAVERSAL_CONTINUE;
    }
    return traversal->dispatch(child);
}
}
}
