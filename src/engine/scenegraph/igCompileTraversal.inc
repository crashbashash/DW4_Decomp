namespace Gap {
namespace Sg {

void igCompileTraversal::registerClass(igMetaObject *meta)
{
    _registerClass(travProcs, meta);
}

void igCompileTraversal::userRegister()
{
    travProcs = igTraversalFunctionList::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
}

void igCompileTraversal::userUnregister()
{
    igObject::release(travProcs);
}

void igCompileTraversal::userConstruct(int flag)
{
    igCommonTraversal::userConstruct(flag);
    if (flag == 0) {
        cacheTravProcs();
    }
}

void igCompileTraversal::reset()
{
    _mvmList->removeAll();
    _xformInfoList->removeAll();
    _transformList->removeAll();
    _bmpaList->removeAll();
    _containsShader = false;
    _isSkin = false;
}

void igCompileTraversal::userDestruct()
{
    igCommonTraversal::userDestruct();
    reset();
}

void igCompileTraversal::_registerClass(igTraversalFunctionList *tpl, igMetaObject *meta)
{
    igCommonTraversal::_registerClass(tpl, meta);
    if (igMetaObject_IsOfType(meta, igProjectiveShadowShader::getClassMeta())) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseProjectiveShadowShader);
        return;
    }
    if (igMetaObject_IsOfType(meta, g_igDOFShader_metaObject)) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseDOFShader);
        return;
    }
    if (igMetaObject_IsOfType(meta, igEnvironmentMapShader2::getClassMeta())) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseEnvironmentMapShader2);
        return;
    }
    if (igMetaObject_IsOfType(meta, g_igMultiTextureShader_metaObject)) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseMultiTextureShader);
        return;
    }
    if (igMetaObject_IsOfType(meta, g_igCartoonShader_metaObject)) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseCartoonShader);
        return;
    }
    if (igMetaObject_IsOfType(meta, g_igBumpMapShader_metaObject)) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseBumpMapShader);
        return;
    }
    if (igMetaObject_IsOfType(meta, igPlanarShadowShader::getClassMeta())) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraversePlanarShadowShader);
        return;
    }
    if (igMetaObject_IsOfType(meta, g_igShader_metaObject)) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseShader);
        return;
    }
    if (igMetaObject_IsOfType(meta, igGeometry::getClassMeta())) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseGeometry);
        return;
    }
    if (igMetaObject_IsOfType(meta, Gap::Sg::igJoint::getClassMeta())) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseJointTransform);
        return;
    }
    if (igMetaObject_IsOfType(meta, igTransform::getClassMeta())) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseTransform);
        return;
    }
    if (igMetaObject_IsOfType(meta, Gap::Sg::igCompiledGraph::getClassMeta())) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseCompiledGraph);
        return;
    }
    if (igMetaObject_IsOfType(meta, igModelViewMatrixBoneSelect::getClassMeta())) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseModelViewMatrixBoneSelect);
        return;
    }
    if (igMetaObject_IsOfType(meta, igBlendMatrixSelect::getClassMeta())) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseBlendMatrixSelect);
        return;
    }
    if (igMetaObject_IsOfType(meta, igActor::getClassMeta())) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseActor);
        return;
    }
    if (igMetaObject_IsOfType(meta, igSegment::getClassMeta())) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseSegment);
    }
}

/* Starts the lists with the viewer's matrix, the parent of the transforms at the root. */
void igCompileTraversal::begin(igNode *root)
{
    if (_vc != 0) {
        _attrStack->getDefaultAttr(igClearAttr::getClassMeta())->synchronizeDefault(_vc);
    }
    {
        igSmartPointer<igModelViewMatrixAttr> matrix(igModelViewMatrixAttr::_instantiateFromPool(getMemoryPool()));
        igSmartPointer<igCompiledTransform> info(Gap::Sg::igCompiledTransform::_instantiateFromPool(getMemoryPool()));
        info->_source = 0;
        info->_parentIdx = -1;
        info->_boneIndex = 0;
        _currentBoneIndex = 1;
        float identity[16];
        igMatrix44f_SetIdentity(identity);
        setViewMatrix((const igMatrix44f *)identity);
        matrix->setMatrix(_viewMat);
        _mvmList->append(matrix);
        _xformInfoList->append(info);
        _attrStack->pushAttr(matrix);
    }
    if (_userTimeState) {
        pushTime(_timeLong);
    }
    igTraversal::begin(root);
}

void igCompileTraversal::end(igNode *root)
{
    popMatrix();
    _sorter->closeDisplayList(_attrStack);
    if (_userTimeState) {
        popTime();
    }
    igTraversal::end(root);
}
}
}

int igCompileTraversal_TraverseTransform(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igTransform *transform) {
    return igTransform_CompileChildrenAndPopMatrix(igTransform_CompilePushMatrix(transform, traversal), transform, traversal);
}

/* Compiles one transform: its matrix attribute (model-view for the plain target, vertex-blend for a blend
 * unit) is made, pushed on the attribute stack and kept on the transform; returns the compiled matrix. */
float *igTransform_CompilePushMatrix(Gap::Sg::igTransform *self, Gap::Sg::igCompileTraversal *traversal) {
    /* matching construct: regalloc.py — top, mvm, info and the matrix-object list's append index declared ahead
     * of manager and base (allocator ids); that append is written out over the flat list */
    igObject *top;
    Gap::Attrs::igModelViewMatrixAttr *mvm;
    Gap::Sg::igCompiledTransform *info;
    int index;
    self->update(traversal->getTime());
    int target = self->_target;
    Gap::Sg::igAttrStackManager *manager = traversal->_attrStack;
    float *base = 0;
    if (target == 0) {
        top = topAttr(((AttrObjectStackList *)manager->_attrStacks.p)->_data[manager->getAttrHandle(Gap::Attrs::igModelViewMatrixAttr::getClassMeta())]);
        mvm = Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool(traversal->getMemoryPool());
        info = Gap::Sg::igCompiledTransform::_instantiateFromPool(traversal->getMemoryPool());
        traversal->_transformList->append(self);
        const char *name = self->getName();
        if (name != 0) {
            igStringObj_Set(info->_name, name);
        }
        info->_source = self->_transformInput;
        if (info->_source == 0) {
            mvm->setMatrix(self->_m);
        }
        info->_parentIdx = traversal->_mvmList->find((Gap::Attrs::igModelViewMatrixAttr *)top, 0);
        info->_boneIndex = traversal->_currentBoneIndex;
        traversal->_currentBoneIndex = traversal->_currentBoneIndex + 1;
        if (self->isOfType(Gap::Sg::igJoint::getClassMeta())) {
            if (traversal->_jointChainCount_ == 1) {
                info->_isJointChainStart = true;
            }
            info->_invJoint = (igMatrix44f *)((char *)self + Gap::Sg::igJoint::k_inverseOriginalTransform->_offset);
            info->_moIdx = traversal->_moList->_count;
            igObject *matrixObject = (igObject *)((Gap::Sg::igJoint *)self)->_blendingMatrix.p;
            igTDataList<igObject *> *objects = (igTDataList<igObject *> *)traversal->_moList.p;
            index = objects->getCount();
            if (index < objects->_capacity) {
                objects->_count = objects->_count + 1;
            } else {
                ((Gap::Core::igDataList *)objects)->resizeAndSetCount(index + 1, 4);
            }
            objects->_data[index] = matrixObject;
        }
        traversal->_mvmList->append(mvm);
        traversal->_xformInfoList->append(info);
        mvm->release();
        info->release();
        manager->pushAttr(mvm);
        self->_mvm = mvm;
        return (float *)&mvm->_m;
    }
    int unit = target - 1;
    top = topAttr(((AttrObjectStackList *)manager->_attrStacks.p)->_data[manager->getAttrHandle(Gap::Attrs::igVertexBlendMatrixAttr::getClassMeta(), unit)]);
    if (top != 0) {
        base = (float *)((char *)top + g_igVertexBlendMatrixAttr_mField[0]->_offset);
    }
    Gap::Attrs::igVertexBlendMatrixAttr *attr = (Gap::Attrs::igVertexBlendMatrixAttr *)takePooled((igObjectPool *)traversal->_blendMatrixPool.p, (void *)Gap::Attrs::igVertexBlendMatrixAttr::_instantiateFromPool);
    attr->setUnitID((short)unit);
    if (base != 0) {
        igMatrix44f_Multiply((float *)((char *)attr + g_igVertexBlendMatrixAttr_mField[0]->_offset), (float *)&self->_m, base);
    } else {
        attr->setMatrix(self->_m);
    }
    manager->pushAttr(attr);
    self->_mvm = attr;
    return (float *)((char *)attr + g_igVertexBlendMatrixAttr_mField[0]->_offset);
}

int igTransform_CompileChildrenAndPopMatrix(float *matrix, Gap::Sg::igTransform *self, Gap::Sg::igCompileTraversal *traversal) {
    int result;
    Gap::Sg::igAttrStackManager *manager;
    manager = traversal->_attrStack.p;
    int target = self->_target;
    result = igTraversal_TraverseChildren(traversal, self);
    if (target == 0) {
        manager->popAttr(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
    } else {
        manager->popAttr(Gap::Attrs::igVertexBlendMatrixAttr::getClassMeta(), target - 1);
    }
    return result == 2 ? 2 : 0;
}

/* The first joint of a chain keeps the index of the matrix the chain hangs from. */
int igCompileTraversal_TraverseJointTransform(Gap::Sg::igTraversal *base, Gap::Sg::igJoint *joint) {
    int result;
    Gap::Sg::igCompileTraversal *traversal = (Gap::Sg::igCompileTraversal *)base;
    traversal->_jointChainCount_++;
    if (traversal->_jointChainCount_ == 1) {
        traversal->_jointBaseMvmIndex = traversal->_mvmList->find((Gap::Attrs::igModelViewMatrixAttr *)traversal->_attrStack->getTop(Gap::Attrs::igModelViewMatrixAttr::getClassMeta()), 0);
    }
    result = igCompileTraversal_TraverseTransform((Gap::Sg::igCompileTraversal *)base, joint);
    traversal->_jointChainCount_--;
    return result;
}

/* Grows [min, max] to cover [boxMin, boxMax], one component at a time. */
static inline void extendBox(igVec3f &min, igVec3f &max, const igVec3f &boxMin, const igVec3f &boxMax) {
    if (boxMin[0] < min[0]) min[0] = boxMin[0];
    if (boxMax[0] > max[0]) max[0] = boxMax[0];
    if (boxMin[1] < min[1]) min[1] = boxMin[1];
    if (boxMax[1] > max[1]) max[1] = boxMax[1];
    if (boxMin[2] < min[2]) min[2] = boxMin[2];
    if (boxMax[2] > max[2]) max[2] = boxMax[2];
}

/* Extends the compiled bound by the geometry and hands it to the sorter. A geometry whose vertices blend by a matrix
 * list, or by a bone palette, gets an identity model-view matrix of its own in the compiled lists. */
int igCompileTraversal_TraverseGeometry(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igGeometry *geometry) {
    if (!geometry->_trigger) {
        return 0;
    }
    int count = geometry->_attributes->_count;
    igVec3f min;
    igVec3f max;
    min[0] = min[1] = min[2] = 1e20f;
    max[0] = max[1] = max[2] = -1e20f;
    Gap::Attrs::igAttrList *attrs = geometry->_attributes;
    int i;
    /* matching construct: `found` declared after `i` gives it s3 (retail); declared first it takes s0 */
    bool found = false;
    for (i = 0; i < count; i++) {
        igVec3f attrMin;
        igVec3f attrMax;
        Gap::Attrs::igAttr *attr = attrs->get(i);
        if (attr->isOfType(Gap::Attrs::igGeometryAttr::getClassMeta())) {
            igGeometryAttr_GetBound((Gap::Attrs::igGeometryAttr *)attr, &attrMin, &attrMax);
            extendBox(min, max, attrMin, attrMax);
            found = true;
        } else if (igGeometryAttr2::getClassMeta() == attr->getMeta()) {
            igGeometryAttr2_GetBound((igGeometryAttr2 *)attr, &attrMin, &attrMax);
            extendBox(min, max, attrMin, attrMax);
            found = true;
        }
    }
    if (found) {
        if (traversal->_bound == 0) {
            Gap::Math::igAABox *box = Gap::Math::igAABox::_instantiateFromPool(traversal->getMemoryPool());
            traversal->_bound = box;
            traversal->_bound->_min = min;
            traversal->_bound->_max = max;
            box->release();
        } else {
            igVec3f currentMin = traversal->_bound->_min;
            igVec3f currentMax = traversal->_bound->_max;
            extendBox(currentMin, currentMax, min, max);
            traversal->_bound->_min = currentMin;
            traversal->_bound->_max = currentMax;
        }
    }
    if (geometry->_flags & Gap::Sg::igNode::IS_INVISIBLE) {
        return 0;
    }
    {
        /* matching construct: the meta before the stack test, and `hasList` before `restore` (s4 vs s3) */
        igMetaObject *listMeta = g_igVertexBlendMatrixListAttr_metaObject;
        bool hasList = !traversal->_attrStack->getStack(listMeta)->isEmpty();
        Gap::Attrs::igAttr *restore = 0;
        bool pushed = false;
        if (hasList) {
            igSmartPointer<Gap::Sg::igCompiledTransform> info(Gap::Sg::igCompiledTransform::_instantiateFromPool(traversal->getMemoryPool()));
            info->_source = 0;
            info->_parentIdx = -2;
            info->_boneIndex = -1;
            info->_isNode = false;
            Gap::Attrs::igModelViewMatrixAttr *mvm = Gap::Attrs::igModelViewMatrixAttr::getIdentityAttr();
            traversal->_mvmList->append(mvm);
            traversal->_xformInfoList->append(info);
            traversal->_attrStack->pushAttr(mvm);
            restore = traversal->_attrStack->getTop(listMeta);
            traversal->_attrStack->pushAttr(restore);
        } else if (((Gap::Attrs::igVertexBlendStateAttr *)traversal->_attrStack->getTopOrDefault(Gap::Attrs::igVertexBlendStateAttr::getClassMeta()))->_enabled) {
            Gap::Sg::igNonRefCountedTransformList *palettes = traversal->_boneMatrixPaletteList;
            Gap::Sg::igTransform *palette = palettes->_count > 0 ? palettes->get(palettes->_count - 1) : 0;
            if (palette != 0) {
                igSmartPointer<Gap::Attrs::igModelViewMatrixAttr> mvm(Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool(traversal->getMemoryPool()));
                igSmartPointer<Gap::Sg::igCompiledTransform> info(Gap::Sg::igCompiledTransform::_instantiateFromPool(traversal->getMemoryPool()));
                info->_source = 0;
                info->_parentIdx = 0;
                info->_boneIndex = -1;
                info->_isNode = false;
                mvm->setMatrix(g_matrix44Identity);
                traversal->_mvmList->append(mvm);
                traversal->_xformInfoList->append(info);
                traversal->_attrStack->pushAttr(mvm);
                pushed = true;
            }
        }
        traversal->_sorter->addGeometry(geometry, traversal->_attrStack);
        if (hasList) {
            traversal->_attrStack->popAttr(restore);
            traversal->_attrStack->popAttr(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
        } else if (pushed) {
            traversal->_attrStack->popAttr(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
        }
    }
    return 0;
}

/* A graph with a shader is not compiled: its functions stop the traversal. */
int igCompileTraversal_TraverseProjectiveShadowShader(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igProjectiveShadowShader *shader) {
    traversal->_containsShader = true;
    return 2;
}

int igCompileTraversal_TraverseDOFShader(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igDOFShader *shader) {
    traversal->_containsShader = true;
    return 2;
}

int igCompileTraversal_TraverseMultiTextureShader(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igMultiTextureShader *shader) {
    traversal->_containsShader = true;
    return 2;
}

int igCompileTraversal_TraverseCartoonShader(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igCartoonShader *shader) {
    traversal->_containsShader = true;
    return 2;
}

int igCompileTraversal_TraverseBumpMapShader(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igBumpMapShader *shader) {
    traversal->_containsShader = true;
    return 2;
}

int igCompileTraversal_TraversePlanarShadowShader(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igPlanarShadowShader *shader) {
    traversal->_containsShader = true;
    return 2;
}

int igCompileTraversal_TraverseShader(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igShader *shader) {
    traversal->_containsShader = true;
    return 2;
}

int igCompileTraversal_TraverseEnvironmentMapShader2(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igEnvironmentMapShader2 *shader) {
    traversal->_environmentShader2List->append(shader);
    shader->shade(traversal);
    return 0;
}

int igCompileTraversal_TraverseModelViewMatrixBoneSelect(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igModelViewMatrixBoneSelect *select) {
    Gap::Attrs::igModelViewMatrixAttr *mvm;
    Gap::Sg::igCompiledTransform *info;
    Gap::Sg::igAttrStackManager *manager;
    int result;
    manager = traversal->_attrStack;
    traversal->_isSkin = true;
    mvm = Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool(traversal->getMemoryPool());
    info = Gap::Sg::igCompiledTransform::_instantiateFromPool(traversal->getMemoryPool());
    info->_parentIdx = select->_matrixIndex;
    traversal->_mvmList->append(mvm);
    traversal->_xformInfoList->append(info);
    mvm->release();
    info->release();
    manager->pushAttr(mvm);
    result = igTraversal_TraverseChildren(traversal, select);
    manager->popAttr(mvm);
    if (result == 2) {
        return 2;
    }
    return 0;
}

static inline void setMatrixCount(Gap::Attrs::igBlendMatrixPaletteAttr *palette, unsigned int count) {
    if (palette->_capacity < count) {
        if (palette->_matrixCache != 0) {
            palette->free((void *)palette->_matrixCache);
        }
        if (palette->_matrixIndices != 0) {
            palette->free((void *)palette->_matrixIndices);
        }
        palette->_matrixIndices = (int)palette->malloc(count * 4);
        palette->_capacity = count;
    }
    palette->_currentMatrixCount = count;
}

/* Keeps the indices of the matrices the geometry blends by in a palette of the compiled graph. */
int igCompileTraversal_TraverseBlendMatrixSelect(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igBlendMatrixSelect *select) {
    Gap::Attrs::igBlendMatrixPaletteAttr *palette;
    Gap::Sg::igAttrStackManager *manager;
    manager = traversal->_attrStack;
    traversal->_isSkin = true;
    palette = Gap::Attrs::igBlendMatrixPaletteAttr::_instantiateFromPool(traversal->getMemoryPool());
    traversal->_bmpaList->append(palette);
    palette->release();
    setMatrixCount(palette, select->_blendMatrixIndices->_count);
    int i = 0;
    while (i < select->_blendMatrixIndices->_count) {
        ((int *)palette->_matrixIndices)[i] = select->_blendMatrixIndices->get(i);
        i++;
    }
    manager->pushAttr(palette);
    int result = igCommonTraversal_TraverseAttrSet(traversal, select);
    manager->popAttr(palette);
    if (result == 2) {
        return 2;
    }
    return 0;
}

int igCompileTraversal_TraverseCompiledGraph(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igCompiledGraph *graph) {
    if (graph->_attributes->_count > 0) {
        graph->reset();
    }
    if (igTraversal_TraverseChildren(traversal, graph) == 2) {
        return 2;
    }
    return 0;
}

int igCompileTraversal_TraverseActor(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igActor *actor) {
    return 0;
}

int igCompileTraversal_TraverseSegment(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igSegment *segment) {
    return 0;
}
