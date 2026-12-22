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
        _setFunction(tpl, meta, igCompileTraverseProjectiveShadowShader);
        return;
    }
    if (igMetaObject_IsOfType(meta, g_igDOFShader_metaObject)) {
        _setFunction(tpl, meta, igCompileTraverseDOFShader);
        return;
    }
    if (igMetaObject_IsOfType(meta, igEnvironmentMapShader2::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseEnvironmentMapShader2);
        return;
    }
    if (igMetaObject_IsOfType(meta, g_igMultiTextureShader_metaObject)) {
        _setFunction(tpl, meta, igCompileTraverseMultiTextureShader);
        return;
    }
    if (igMetaObject_IsOfType(meta, g_igCartoonShader_metaObject)) {
        _setFunction(tpl, meta, igCompileTraverseCartoonShader);
        return;
    }
    if (igMetaObject_IsOfType(meta, g_igBumpMapShader_metaObject)) {
        _setFunction(tpl, meta, igCompileTraverseBumpMapShader);
        return;
    }
    if (igMetaObject_IsOfType(meta, igPlanarShadowShader::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraversePlanarShadowShader);
        return;
    }
    if (igMetaObject_IsOfType(meta, g_igShader_metaObject)) {
        _setFunction(tpl, meta, igCompileTraverseShader);
        return;
    }
    if (igMetaObject_IsOfType(meta, igGeometry::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseGeometry);
        return;
    }
    if (igMetaObject_IsOfType(meta, Gap::Sg::igJoint::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseJoint);
        return;
    }
    if (igMetaObject_IsOfType(meta, igTransform::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseTransform);
        return;
    }
    if (igMetaObject_IsOfType(meta, Gap::Sg::igCompiledGraph::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseCompiledGraph);
        return;
    }
    if (igMetaObject_IsOfType(meta, igModelViewMatrixBoneSelect::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseModelViewMatrixBoneSelect);
        return;
    }
    if (igMetaObject_IsOfType(meta, igBlendMatrixSelect::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseBlendMatrixSelect);
        return;
    }
    if (igMetaObject_IsOfType(meta, igActor::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseActor);
        return;
    }
    if (igMetaObject_IsOfType(meta, igSegment::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseSegment);
    }
}

/* Starts the lists with the viewer's matrix, the parent of the transforms at the root. */
void igCompileTraversal::begin(igNode *root)
{
    if (_vc != 0) {
        _attrStack->getDefaultAttr(igClearAttr::getClassMeta())->synchronizeDefault(_vc);
    }
    {
        igSmartPointer<igModelViewMatrixAttr> matrix = igModelViewMatrixAttr::_instantiateRefFromPool(getMemoryPool());
        igSmartPointer<igCompiledTransform> info = Gap::Sg::igCompiledTransform::_instantiateRefFromPool(getMemoryPool());
        info->_source = 0;
        info->_parentIdx = -1;
        info->_boneIndex = 0;
        _currentBoneIndex = 1;
        igMatrix44f identity;
        setViewMatrix(&identity);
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

IG_TRAVERSAL_RETURN igCompileTraverseTransform(igTraversal *trav, igObject *object) {
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    igTransform *transform = (igTransform *)object;
    return compileChildrenAndPopMatrix(compileTransformMatrix(transform, traversal), transform, traversal);
}

/* Compiles one transform: its matrix attribute (model-view for the plain target, vertex-blend for a blend
 * unit) is made, pushed on the attribute stack and kept on the transform; returns the compiled matrix. */
igMatrix44f *compileTransformMatrix(igTransform *self, igCompileTraversal *traversal) {
    self->update(traversal->getTime());
    int target = self->_target;
    igAttrStackManager *manager = traversal->_attrStack;
    const igMatrix44f *base = 0;
    if (target == 0) {
        ::igObject *top = topAttr(((AttrObjectStackList *)manager->_attrStacks.p)->_data[manager->getAttrHandle(Gap::Attrs::igModelViewMatrixAttr::getClassMeta())]);
        Gap::Attrs::igModelViewMatrixAttr *mvm = Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool(traversal->getMemoryPool());
        igCompiledTransform *info = igCompiledTransform::_instantiateFromPool(traversal->getMemoryPool());
        traversal->_transformList->append(self);
        const char *name = self->getName();
        if (name != 0) {
            info->_name->set(name);
        }
        info->_source = self->_transformInput;
        if (info->_source == 0) {
            mvm->setMatrix(self->_m);
        }
        info->_parentIdx = traversal->_mvmList->find((Gap::Attrs::igModelViewMatrixAttr *)top, 0);
        info->_boneIndex = traversal->_currentBoneIndex;
        traversal->_currentBoneIndex = traversal->_currentBoneIndex + 1;
        if (self->isOfType(igJoint::getClassMeta())) {
            if (traversal->_jointChainCount_ == 1) {
                info->_isJointChainStart = true;
            }
            info->_invJoint = (igMatrix44f *)((char *)self + igJoint::k_inverseOriginalTransform->_offset);
            info->_moIdx = traversal->_moList->_count;
            traversal->_moList->append(((igJoint *)self)->_blendingMatrix);
        }
        traversal->_mvmList->append(mvm);
        traversal->_xformInfoList->append(info);
        mvm->release();
        info->release();
        manager->pushAttr(mvm);
        self->_mvm = mvm;
        return &mvm->_m;
    }
    int unit = target - 1;
    ::igObject *top = topAttr(((AttrObjectStackList *)manager->_attrStacks.p)->_data[manager->getAttrHandle(Gap::Attrs::igVertexBlendMatrixAttr::getClassMeta(), unit)]);
    if (top != 0) {
        base = (const igMatrix44f *)((char *)top + g_igVertexBlendMatrixAttr_mField[0]->_offset);
    }
    Gap::Attrs::igVertexBlendMatrixAttr *attr = traversal->_blendMatrixPool->allocate();
    attr->setUnitID((short)unit);
    if (base != 0) {
        ((igMatrix44f *)((char *)attr + g_igVertexBlendMatrixAttr_mField[0]->_offset))->multiply(self->_m, *base);
    } else {
        attr->setMatrix(self->_m);
    }
    manager->pushAttr(attr);
    self->_mvm = attr;
    return (igMatrix44f *)((char *)attr + g_igVertexBlendMatrixAttr_mField[0]->_offset);
}

IG_TRAVERSAL_RETURN compileChildrenAndPopMatrix(igMatrix44f *matrix, igTransform *self, igCompileTraversal *traversal) {
    IG_TRAVERSAL_RETURN result;
    igAttrStackManager *manager;
    manager = traversal->_attrStack.p;
    int target = self->_target;
    result = igTraverseGroup(traversal, self);
    if (target == 0) {
        manager->popAttr(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
    } else {
        manager->popAttr(Gap::Attrs::igVertexBlendMatrixAttr::getClassMeta(), target - 1);
    }
    return result == IG_TRAVERSAL_STOP ? IG_TRAVERSAL_STOP : IG_TRAVERSAL_CONTINUE;
}

/* The first joint of a chain keeps the index of the matrix the chain hangs from. */
IG_TRAVERSAL_RETURN igCompileTraverseJoint(igTraversal *base, igObject *object) {
    igJoint *joint = (igJoint *)object;
    IG_TRAVERSAL_RETURN result;
    igCompileTraversal *traversal = (igCompileTraversal *)base;
    traversal->_jointChainCount_++;
    if (traversal->_jointChainCount_ == 1) {
        traversal->_jointBaseMvmIndex = traversal->_mvmList->find((Gap::Attrs::igModelViewMatrixAttr *)traversal->_attrStack->getTop(Gap::Attrs::igModelViewMatrixAttr::getClassMeta()), 0);
    }
    result = igCompileTraverseTransform((igCompileTraversal *)base, joint);
    traversal->_jointChainCount_--;
    return result;
}
}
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

namespace Gap {
namespace Sg {

/* Extends the compiled bound by the geometry and hands it to the sorter. A geometry whose vertices blend by a matrix
 * list, or by a bone palette, gets an identity model-view matrix of its own in the compiled lists. */
IG_TRAVERSAL_RETURN igCompileTraverseGeometry(igTraversal *trav, igObject *object) {
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    igGeometry *geometry = (igGeometry *)object;
    if (!geometry->_trigger) {
        return IG_TRAVERSAL_CONTINUE;
    }
    int count = geometry->_attributes->_count;
    igVec3f min;
    igVec3f max;
    min[0] = min[1] = min[2] = 1e20f;
    max[0] = max[1] = max[2] = -1e20f;
    Gap::Attrs::igAttrList *attrs = geometry->_attributes;
    int i;
    /* matching construct: `found` declared after `i` gives it s3 (retail); declared first the two swap s3 and s4 */
    bool found = false;
    for (i = 0; i < count; i++) {
        igVec3f attrMin;
        igVec3f attrMax;
        Gap::Attrs::igAttr *attr = attrs->get(i);
        if (attr->isOfType(Gap::Attrs::igGeometryAttr::getClassMeta())) {
            getGeometryBound((Gap::Attrs::igGeometryAttr *)attr, &attrMin, &attrMax);
            extendBox(min, max, attrMin, attrMax);
            found = true;
        } else if (igGeometryAttr2::getClassMeta() == attr->getMeta()) {
            getGeometryBound((igGeometryAttr2 *)attr, &attrMin, &attrMax);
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
    if (geometry->_flags & igNode::IS_INVISIBLE) {
        return IG_TRAVERSAL_CONTINUE;
    }
    {
        /* matching construct: the meta in a local before the stack test, and `hasList` before `restore` (s4 and s3); with
         * the getter called at both uses the function is 8 bytes longer */
        igMetaObject *listMeta = Gap::Attrs::igVertexBlendMatrixListAttr::getClassMeta();
        bool hasList = !traversal->_attrStack->getStack(listMeta)->isEmpty();
        Gap::Attrs::igAttr *restore = 0;
        bool pushed = false;
        if (hasList) {
            igSmartPointer<igCompiledTransform> info = igCompiledTransform::_instantiateRefFromPool(traversal->getMemoryPool());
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
            igNonRefCountedTransformList *palettes = traversal->_boneMatrixPaletteList;
            igTransform *palette = palettes->_count > 0 ? palettes->get(palettes->_count - 1) : 0;
            if (palette != 0) {
                igSmartPointer<Gap::Attrs::igModelViewMatrixAttr> mvm = Gap::Attrs::igModelViewMatrixAttr::_instantiateRefFromPool(traversal->getMemoryPool());
                igSmartPointer<igCompiledTransform> info = igCompiledTransform::_instantiateRefFromPool(traversal->getMemoryPool());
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
    return IG_TRAVERSAL_CONTINUE;
}

/* A graph with a shader is not compiled: its functions stop the traversal. */
IG_TRAVERSAL_RETURN igCompileTraverseProjectiveShadowShader(igTraversal *trav, igObject *object) {
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    traversal->_containsShader = true;
    return IG_TRAVERSAL_STOP;
}

IG_TRAVERSAL_RETURN igCompileTraverseDOFShader(igTraversal *trav, igObject *object) {
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    traversal->_containsShader = true;
    return IG_TRAVERSAL_STOP;
}

IG_TRAVERSAL_RETURN igCompileTraverseMultiTextureShader(igTraversal *trav, igObject *object) {
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    traversal->_containsShader = true;
    return IG_TRAVERSAL_STOP;
}

IG_TRAVERSAL_RETURN igCompileTraverseCartoonShader(igTraversal *trav, igObject *object) {
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    traversal->_containsShader = true;
    return IG_TRAVERSAL_STOP;
}

IG_TRAVERSAL_RETURN igCompileTraverseBumpMapShader(igTraversal *trav, igObject *object) {
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    traversal->_containsShader = true;
    return IG_TRAVERSAL_STOP;
}

IG_TRAVERSAL_RETURN igCompileTraversePlanarShadowShader(igTraversal *trav, igObject *object) {
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    traversal->_containsShader = true;
    return IG_TRAVERSAL_STOP;
}

IG_TRAVERSAL_RETURN igCompileTraverseShader(igTraversal *trav, igObject *object) {
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    traversal->_containsShader = true;
    return IG_TRAVERSAL_STOP;
}

IG_TRAVERSAL_RETURN igCompileTraverseEnvironmentMapShader2(igTraversal *trav, igObject *object) {
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    igEnvironmentMapShader2 *shader = (igEnvironmentMapShader2 *)object;
    traversal->_environmentShader2List->append(shader);
    shader->shade(traversal);
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCompileTraverseModelViewMatrixBoneSelect(igTraversal *trav, igObject *object) {
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    igModelViewMatrixBoneSelect *select = (igModelViewMatrixBoneSelect *)object;
    Gap::Attrs::igModelViewMatrixAttr *mvm;
    igCompiledTransform *info;
    igAttrStackManager *manager;
    IG_TRAVERSAL_RETURN result;
    manager = traversal->_attrStack;
    traversal->_isSkin = true;
    mvm = Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool(traversal->getMemoryPool());
    info = igCompiledTransform::_instantiateFromPool(traversal->getMemoryPool());
    info->_parentIdx = select->_matrixIndex;
    traversal->_mvmList->append(mvm);
    traversal->_xformInfoList->append(info);
    mvm->release();
    info->release();
    manager->pushAttr(mvm);
    result = igTraverseGroup(traversal, select);
    manager->popAttr(mvm);
    if (result == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}
}
}

static inline void setMatrixCount(Gap::Attrs::igBlendMatrixPaletteAttr *palette, unsigned int count) {
    if (palette->_capacity < count) {
        if (palette->_matrixCache != 0) {
            palette->free(palette->_matrixCache);
        }
        if (palette->_matrixIndices != 0) {
            palette->free(palette->_matrixIndices);
        }
        palette->_matrixIndices = (int *)palette->malloc(count * sizeof(int));
        palette->_capacity = count;
    }
    palette->_currentMatrixCount = count;
}

namespace Gap {
namespace Sg {

/* Keeps the indices of the matrices the geometry blends by in a palette of the compiled graph. */
IG_TRAVERSAL_RETURN igCompileTraverseBlendMatrixSelect(igTraversal *trav, igObject *object) {
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    igBlendMatrixSelect *select = (igBlendMatrixSelect *)object;
    Gap::Attrs::igBlendMatrixPaletteAttr *palette;
    igAttrStackManager *manager;
    manager = traversal->_attrStack;
    traversal->_isSkin = true;
    palette = Gap::Attrs::igBlendMatrixPaletteAttr::_instantiateFromPool(traversal->getMemoryPool());
    traversal->_bmpaList->append(palette);
    palette->release();
    setMatrixCount(palette, select->_blendMatrixIndices->_count);
    int i = 0;
    while (i < select->_blendMatrixIndices->_count) {
        palette->_matrixIndices[i] = select->_blendMatrixIndices->get(i);
        i++;
    }
    manager->pushAttr(palette);
    IG_TRAVERSAL_RETURN result = igCommonTraverseAttributeSet(traversal, select);
    manager->popAttr(palette);
    if (result == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCompileTraverseCompiledGraph(igTraversal *trav, igObject *object) {
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    igCompiledGraph *graph = (igCompiledGraph *)object;
    if (graph->_attributes->_count > 0) {
        graph->reset();
    }
    if (igTraverseGroup(traversal, graph) == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCompileTraverseActor(igTraversal *traversal, igObject *object) {
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCompileTraverseSegment(igTraversal *traversal, igObject *object) {
    return IG_TRAVERSAL_CONTINUE;
}
}
}
