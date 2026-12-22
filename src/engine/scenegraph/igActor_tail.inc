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
    const int result = igTraversal_TraverseChildren((igTraversal *)traversal, (igNode *)billboard);
    traversal->_attrStack->popAttr(attr);
    if (result == 2) {
        return 2;
    }
    return 0;
}

int igCommonTraversal_TraverseOverrideAttrSet(igCommonTraversal *self, igOverrideAttrSet *set) {
    igAttrStackManager *manager;
    int result;
    igAttr **p;
    int n;
    int slot;
    igAttrList *attrs;
    igAttr **end;
    int popSlot;
    AttrObjectStack *stack;
    AttrObjectStack *popStack;
    igAttr **begin;
    attrs = (igAttrList *)set->_attributes;
    manager = (igAttrStackManager *)self->_attrStack;
    p = (igAttr **)attrs->_data;
    end = p + attrs->_count;
    for (; p < end; p++) {
        igAttr *attr = *p;
        slot = attr->_cachedUnitID + ((int *)manager->_attrStackIndexTable)[attr->_cachedAttrIndex];
        stack = ((AttrObjectStackList *)manager->_attrStacks)->_data[slot];
        if (stack->_cachedOverride < 0) {
            stack->_cachedOverride = stack->_count;
        }
        {
            igObject *pushed = attr;
            n = stack->getCount();
            if (n < stack->_capacity) {
                stack->_count++;
            } else {
                ((Gap::Core::igDataList *)stack)->resizeAndSetCount(n + 1, 4);
            }
            stack->set(n, &pushed);
        }
        igAttrStackManager_MarkStackChanged((igAttrStackManager *)manager, (igAttrStack *)stack, slot);
    }
    if (set->_trigger) {
        ((Gap::Sg::igAttrStackManager *)self->_attrStack)->flushUpdateAttrs((Gap::Attrs::igNonRefCountedAttrList *)(igNonRefCountedAttrList *)self->_flushedAttrs);
        List_AppendWords((igDataList *)(*(int *)((char *)((igSorter *)self->_sorter)->_dlist + 12)), ((igObjectList *)self->_flushedAttrs)->_count, (const int *)(((igObjectList *)self->_flushedAttrs)->_data));
    }
    result = igTraversal_TraverseChildren((igTraversal *)self, (igNode *)set);
    if (p != 0) {
        begin = (igAttr **)attrs->_data;
        for (p--; p >= begin; p--) {
            igAttr *attr = *p;
            igObject *top;
            void (*pop)(igObject *, int);
            popSlot = attr->_cachedUnitID + ((int *)manager->_attrStackIndexTable)[attr->_cachedAttrIndex];
            popStack = ((AttrObjectStackList *)manager->_attrStacks)->_data[popSlot];
            top = popStack->get(popStack->_count - 1);
            pop = popStack->_popProc;
            if (pop != 0 && top == attr) {
                pop(top, manager->_popProcData);
            }
            popStack->_count--;
            if (popStack->_count == popStack->_cachedOverride) {
                popStack->_cachedOverride = -1;
            }
            igAttrStackManager_MarkStackChanged((igAttrStackManager *)manager, (igAttrStack *)popStack, popSlot);
        }
    }
    if (result == 2) {
        return 2;
    }
    return 0;
}

int igCommonTraversal_TraverseAttrSet(igCommonTraversal *self, igAttrSet *set) {
    igAttrStackManager *manager;
    int result;
    igAttr **p;
    int n;
    int slot;
    igAttrList *attrs;
    igAttr **end;
    int popSlot;
    AttrObjectStack *stack;
    AttrObjectStack *popStack;
    igAttr **begin;
    attrs = (igAttrList *)set->_attributes;
    manager = (igAttrStackManager *)self->_attrStack;
    p = (igAttr **)attrs->_data;
    end = p + attrs->_count;
    for (; p < end; p++) {
        igAttr *attr = *p;
        slot = attr->_cachedUnitID + ((int *)manager->_attrStackIndexTable)[attr->_cachedAttrIndex];
        stack = ((AttrObjectStackList *)manager->_attrStacks)->_data[slot];
        {
            igObject *pushed = attr;
            n = stack->getCount();
            if (n < stack->_capacity) {
                stack->_count = stack->_count + 1;
            } else {
                ((Gap::Core::igDataList *)stack)->resizeAndSetCount(n + 1, 4);
            }
            stack->set(n, &pushed);
        }
        igAttrStackManager_MarkStackChanged((igAttrStackManager *)manager, (igAttrStack *)stack, slot);
    }
    if (set->_trigger != 0) {
        ((Gap::Sg::igAttrStackManager *)self->_attrStack)->flushUpdateAttrs((Gap::Attrs::igNonRefCountedAttrList *)(igNonRefCountedAttrList *)self->_flushedAttrs);
        List_AppendWords((igDataList *)(*(int *)((char *)((igSorter *)self->_sorter)->_dlist + 12)), ((igObjectList *)self->_flushedAttrs)->_count, (const int *)(((igObjectList *)self->_flushedAttrs)->_data));
    }
    result = igTraversal_TraverseChildren((igTraversal *)self, (igNode *)set);
    if (p != 0) {
        begin = (igAttr **)attrs->_data;
        for (p--; p >= begin; p--) {
            igAttr *attr = *p;
            igObject *top;
            void (*pop)(igObject *, int);
            popSlot = attr->_cachedUnitID + ((int *)manager->_attrStackIndexTable)[attr->_cachedAttrIndex];
            popStack = ((AttrObjectStackList *)manager->_attrStacks)->_data[popSlot];
            top = popStack->get(popStack->_count - 1);
            pop = popStack->_popProc;
            if (pop != 0) {
                pop(top, manager->_popProcData);
            }
            popStack->_count = popStack->_count - 1;
            igAttrStackManager_MarkStackChanged((igAttrStackManager *)manager, (igAttrStack *)popStack, popSlot);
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

int igCommonTraversal_TraverseGeometry(igCommonTraversal *self, igGeometry *geometry) {
    bool blended;
    bool pushedModelView;
    igVertexBlendMatrixListAttr *blendList;
    int count;
    igObject *modelView;
    if (!geometry->_trigger) {
        return 0;
    }
    if (geometry->_flags & 0x20) {
        return 0;
    }
    igMetaObject *listMeta = g_igVertexBlendMatrixListAttr_metaObject;
    blendList = 0;
    blended = !(attrStackFor((Gap::Sg::igAttrStackManager *)self->_attrStack, listMeta)->_count == 0);
    pushedModelView = false;
    modelView = 0;
    if (blended) {
        modelView = (igObject *)Gap::Attrs::igModelViewMatrixAttr::getIdentityAttr();
        ((Gap::Sg::igAttrStackManager *)self->_attrStack)->pushAttr((Gap::Attrs::igAttr *)modelView);
        igObjectPool *listPool = (igObjectPool *)self->_vertexBlendMatListPool;
        igObjectPool *matrixPool = (igObjectPool *)self->_matrixObjectPool;
        igVertexBlendMatrixListAttr *source = (igVertexBlendMatrixListAttr *)topAttr(attrStackFor((Gap::Sg::igAttrStackManager *)self->_attrStack, listMeta));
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
            igMatrixObject *matrix = (igMatrixObject *)takePooled(matrixPool, (void *)Gap::Utils::igMatrixObject::_instantiateFromPool);
            igMatrix44f_Copy(matrix->_m, (float *)((char *)matrixList(source)->get(i) + g_igMatrixObject_mMetaField->_offset));
            matrixList(blendList)->set(i, (Gap::Core::igObject *)matrix);
        }
        ((Gap::Sg::igAttrStackManager *)self->_attrStack)->pushAttr((Gap::Attrs::igAttr *)blendList);
    } else if (((Gap::Attrs::igVertexBlendStateAttr *)currentAttr(attrStackFor((Gap::Sg::igAttrStackManager *)self->_attrStack, Gap::Attrs::igVertexBlendStateAttr::getClassMeta())))->_enabled) {
        igTDataList<void *> *palette = (igTDataList<void *> *)self->_boneMatrixPaletteList;
        void *matrix = 0;
        if (palette->_count > 0) {
            matrix = palette->get(palette->_count - 1);
        }
        if (matrix != 0) {
            modelView = takePooled((igObjectPool *)self->_matrixPool, (void *)Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool);
            ((MatrixAttrView *)modelView)->setMatrix((float *)matrix);
            ((Gap::Sg::igAttrStackManager *)self->_attrStack)->pushAttr((Gap::Attrs::igAttr *)modelView);
            pushedModelView = true;
        }
    }
    ((Gap::Sg::igSorter *)self->_sorter)->addGeometry((Gap::Sg::igGeometry *)geometry, (Gap::Sg::igAttrStackManager *)self->_attrStack);
    if (blended) {
        ((Gap::Sg::igAttrStackManager *)self->_attrStack)->popAttr((Gap::Attrs::igAttr *)blendList);
        ((Gap::Sg::igAttrStackManager *)self->_attrStack)->popAttr((Gap::Attrs::igAttr *)modelView);
    } else if (pushedModelView) {
        ((Gap::Sg::igAttrStackManager *)self->_attrStack)->popAttr((Gap::Attrs::igAttr *)modelView);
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
    const int status = igCompiledGraph_Update(graph, traversal);
    if (status == 0) {
        sorter->_dlist->append((Gap::Attrs::igAttr *const *)graph->_attributes->_data, graph->_attributes->_count);
        return 0;
    }
    if (status == 4 || status == 1) {
        return 0;
    }
    if (igTraversal_TraverseChildren((igTraversal *)traversal, (igNode *)graph) == 2) {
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
    igTraversal_TraverseChildren((igTraversal *)traversal, (igNode *)set);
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
        igTraversal_TraverseChildren((igTraversal *)traversal, (igNode *)shader);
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
    FUN_001d6190((struct S_1d6190 *)shader, (char *)traversal);
    return 0;
}

int igCommonTraversal_TraverseSelfShadowShader(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igProjectiveShadowShader *shader) {
    traversal->_attrStack->fastPushAttr(traversal->_matrixOptimization);
    FUN_001d7b70((S0_1d7b70 *)shader, (S1_1d7b70 *)traversal);
    traversal->_attrStack->fastPopAttr(traversal->_matrixOptimization);
    return 0;
}

int igCommonTraversal_TraverseDOFShader(A1_1c03a0 *arg0, DepthOfFieldNode *arg1) {
    FUN_001c03a0(arg1, arg0);
    return 0;
}

/* Keeps the matrix the recorder's children stand at, in the world and in view space. */
int igCommonTraversal_TraverseTransformRecorder(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igTransformRecorder *recorder) {
    float world[16];
    igMatrix44f_Multiply(world, ((Gap::Attrs::igModelViewMatrixAttr *)traversal->_attrStack->getTopOrDefault(Gap::Attrs::igModelViewMatrixAttr::getClassMeta()))->_m.m, traversal->_viewMatInv.m);
    recorder->setMatrix((const igMatrix44f *)world);
    recorder->setMvmMatrix(&((Gap::Attrs::igModelViewMatrixAttr *)traversal->_attrStack->getTopOrDefault(Gap::Attrs::igModelViewMatrixAttr::getClassMeta()))->_m);
    if (igTraversal_TraverseChildren((igTraversal *)traversal, (igNode *)recorder) == 2) {
        return 2;
    }
    return 0;
}
