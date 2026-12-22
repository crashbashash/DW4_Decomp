namespace Gap {
namespace Sg {

igTraversalFunctionList *igCompileTraversal::travProcs;

void igCompileTraversal::registerClass(igMetaObject *meta)
{
    _registerClass(travProcs, meta);
}

void igCompileTraversal::userRegister()
{
    travProcs = igTraversalFunctionList::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
}

void igCompileTraversal::userUnregister()
{
    igObject::release(travProcs);
}

void igCompileTraversal::userInstantiate(bool fromPersistentObject)
{
    igCommonTraversal::userInstantiate(fromPersistentObject);
    if (!fromPersistentObject) {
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

void igCompileTraversal::userRelease()
{
    igCommonTraversal::userRelease();
    reset();
}

/* Gives a class of nodes its function in the list `tpl`. The first class that fits decides, so a derived class stands before
 * its base. */
void igCompileTraversal::_registerClass(igTraversalFunctionList *tpl, igMetaObject *meta)
{
    igCommonTraversal::_registerClass(tpl, meta);
    if (meta->isOfType(igProjectiveShadowShader::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseProjectiveShadowShader);
        return;
    }
    if (meta->isOfType(igDOFShader::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseDOFShader);
        return;
    }
    if (meta->isOfType(igEnvironmentMapShader2::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseEnvironmentMapShader2);
        return;
    }
    if (meta->isOfType(igMultiTextureShader::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseMultiTextureShader);
        return;
    }
    if (meta->isOfType(igCartoonShader::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseCartoonShader);
        return;
    }
    if (meta->isOfType(igBumpMapShader::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseBumpMapShader);
        return;
    }
    if (meta->isOfType(igPlanarShadowShader::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraversePlanarShadowShader);
        return;
    }
    if (meta->isOfType(igShader::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseShader);
        return;
    }
    if (meta->isOfType(igGeometry::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseGeometry);
        return;
    }
    if (meta->isOfType(igJoint::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseJoint);
        return;
    }
    if (meta->isOfType(igTransform::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseTransform);
        return;
    }
    if (meta->isOfType(igCompiledGraph::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseCompiledGraph);
        return;
    }
    if (meta->isOfType(igModelViewMatrixBoneSelect::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseModelViewMatrixBoneSelect);
        return;
    }
    if (meta->isOfType(igBlendMatrixSelect::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseBlendMatrixSelect);
        return;
    }
    if (meta->isOfType(igActor::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseActor);
        return;
    }
    if (meta->isOfType(igSegment::getClassMeta())) {
        _setFunction(tpl, meta, igCompileTraverseSegment);
    }
}

/* What igCompiledTransform::_parentIdx has when a transform hangs from no other, for the viewer's matrix and for the identity
 * of a geometry that blends by a list; igCompiledGraph only asks whether it is negative. */
enum { kViewerHasNoParent = -1, kIdentityHasNoParent = -2 };
/* The place of the viewer's matrix in the lists, and what _boneIndex has for a matrix that is no bone's. */
enum { kViewerMatrixIndex = 0, kNoBone = -1 };

/* Starts the lists with the viewer's matrix, the parent of the transforms at the root. */
void igCompileTraversal::begin(igNode *root)
{
    if (_vc != 0) {
        _attrStack->getDefaultAttr(igClearAttr::getClassMeta())->synchronizeDefault(_vc);
    }
    {
        igSmartPointer<igModelViewMatrixAttr> matrix = igModelViewMatrixAttr::_instantiateRefFromPool(getMemoryPool());
        igSmartPointer<igCompiledTransform> info = igCompiledTransform::_instantiateRefFromPool(getMemoryPool());
        info->_source = 0;
        info->_parentIdx = kViewerHasNoParent;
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
    if (target == igTransform::MODEL_VIEW_MATRIX) {
        igModelViewMatrixAttr *top = (igModelViewMatrixAttr *)manager->getTop(igModelViewMatrixAttr::getClassMeta());
        igModelViewMatrixAttr *mvm = igModelViewMatrixAttr::_instantiateFromPool(traversal->getMemoryPool());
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
        info->_parentIdx = traversal->_mvmList->find(top, 0);
        info->_boneIndex = traversal->_currentBoneIndex;
        traversal->_currentBoneIndex++;
        if (self->isOfType(igJoint::getClassMeta())) {
            if (traversal->_jointChainCount_ == 1) {
                info->_isJointChainStart = true;
            }
            info->_invJoint = (igMatrix44f *)((igJoint *)self)->getInverseOriginalTransform();
            info->_moIdx = traversal->_moList->getCount();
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
    int unit = target - igTransform::VERTEX_BLEND_MATRIX_0;
    igVertexBlendMatrixAttr *top = (igVertexBlendMatrixAttr *)manager->getTop(igVertexBlendMatrixAttr::getClassMeta(), unit);
    if (top != 0) {
        base = top->getMatrix();
    }
    igVertexBlendMatrixAttr *attr = traversal->_blendMatrixPool->allocate();
    attr->setUnitID((short)unit);
    if (base != 0) {
        attr->getMatrix()->multiply(self->_m, *base);
    } else {
        attr->setMatrix(self->_m);
    }
    manager->pushAttr(attr);
    self->_mvm = attr;
    return attr->getMatrix();
}

IG_TRAVERSAL_RETURN compileChildrenAndPopMatrix(igMatrix44f *matrix, igTransform *self, igCompileTraversal *traversal) {
    IG_TRAVERSAL_RETURN result;
    igAttrStackManager *manager = traversal->_attrStack.p;
    int target = self->_target;
    result = igTraverseGroup(traversal, self);
    if (target == igTransform::MODEL_VIEW_MATRIX) {
        manager->popAttr(igModelViewMatrixAttr::getClassMeta());
    } else {
        manager->popAttr(igVertexBlendMatrixAttr::getClassMeta(), target - igTransform::VERTEX_BLEND_MATRIX_0);
    }
    return result == IG_TRAVERSAL_STOP ? IG_TRAVERSAL_STOP : IG_TRAVERSAL_CONTINUE;
}

/* The first joint of a chain keeps the index of the matrix the chain hangs from. */
IG_TRAVERSAL_RETURN igCompileTraverseJoint(igTraversal *trav, igObject *object) {
    igJoint *joint = (igJoint *)object;
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    traversal->_jointChainCount_++;
    if (traversal->_jointChainCount_ == 1) {
        traversal->_jointBaseMvmIndex = traversal->_mvmList->find((igModelViewMatrixAttr *)traversal->_attrStack->getTop(igModelViewMatrixAttr::getClassMeta()), 0);
    }
    IG_TRAVERSAL_RETURN result = igCompileTraverseTransform((igCompileTraversal *)trav, joint);
    traversal->_jointChainCount_--;
    return result;
}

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
    min[0] = min[1] = min[2] = kEmptyBound;
    max[0] = max[1] = max[2] = -kEmptyBound;
    igAttrList *attrs = geometry->_attributes;
    int i;
    /* matching construct: `found` is declared after `i`; the other way round the two swap registers */
    bool found = false;
    for (i = 0; i < count; i++) {
        igVec3f attrMin;
        igVec3f attrMax;
        igAttr *attr = attrs->get(i);
        if (attr->isOfType(igGeometryAttr::getClassMeta())) {
            getGeometryBound((igGeometryAttr *)attr, &attrMin, &attrMax);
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
            igAABox *box = igAABox::_instantiateFromPool(traversal->getMemoryPool());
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
    /* The identity matrix is pushed for the time the sorter takes the geometry. Its entry in the list of transforms has
     * neither a source nor a bone; a negative parent is none. */
    {
        /* matching construct: the class in a local, and `hasList` before `restore`; asked for at both uses it is 8
         * bytes longer */
        igMetaObject *listMeta = igVertexBlendMatrixListAttr::getClassMeta();
        bool hasList = !traversal->_attrStack->getStack(listMeta)->isEmpty();
        igAttr *restore = 0;
        bool pushed = false;
        if (hasList) {
            igSmartPointer<igCompiledTransform> info = igCompiledTransform::_instantiateRefFromPool(traversal->getMemoryPool());
            info->_source = 0;
            info->_parentIdx = kIdentityHasNoParent;
            info->_boneIndex = kNoBone;
            info->_isNode = false;
            igModelViewMatrixAttr *mvm = igModelViewMatrixAttr::getIdentityAttr();
            traversal->_mvmList->append(mvm);
            traversal->_xformInfoList->append(info);
            traversal->_attrStack->pushAttr(mvm);
            restore = traversal->_attrStack->getTop(listMeta);
            traversal->_attrStack->pushAttr(restore);
        } else if (((igVertexBlendStateAttr *)traversal->_attrStack->getTopOrDefault(igVertexBlendStateAttr::getClassMeta()))->_enabled) {
            igMatrix44f *palette = traversal->getCurrentBoneMatrixPalette();
            if (palette != 0) {
                igSmartPointer<igModelViewMatrixAttr> mvm = igModelViewMatrixAttr::_instantiateRefFromPool(traversal->getMemoryPool());
                igSmartPointer<igCompiledTransform> info = igCompiledTransform::_instantiateRefFromPool(traversal->getMemoryPool());
                info->_source = 0;
                info->_parentIdx = kViewerMatrixIndex;
                info->_boneIndex = kNoBone;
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
            traversal->_attrStack->popAttr(igModelViewMatrixAttr::getClassMeta());
        } else if (pushed) {
            traversal->_attrStack->popAttr(igModelViewMatrixAttr::getClassMeta());
        }
    }
    return IG_TRAVERSAL_CONTINUE;
}

/* A graph with a shader is not compiled: the shaders' functions say so in _containsShader and stop the traversal. Only an
 * igEnvironmentMapShader2 may be in it: the compiled graph keeps it and updates it (igCompiledGraph). */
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
    igAttrStackManager *manager = traversal->_attrStack;
    traversal->_isSkin = true;
    igModelViewMatrixAttr *mvm = igModelViewMatrixAttr::_instantiateFromPool(traversal->getMemoryPool());
    igCompiledTransform *info = igCompiledTransform::_instantiateFromPool(traversal->getMemoryPool());
    info->_parentIdx = select->_matrixIndex;
    traversal->_mvmList->append(mvm);
    traversal->_xformInfoList->append(info);
    mvm->release();
    info->release();
    manager->pushAttr(mvm);
    IG_TRAVERSAL_RETURN result = igTraverseGroup(traversal, select);
    manager->popAttr(mvm);
    return stopOrContinue(result);
}
}
}

static inline void setMatrixCount(igBlendMatrixPaletteAttr *palette, unsigned int count) {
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
    igAttrStackManager *manager = traversal->_attrStack;
    traversal->_isSkin = true;
    igBlendMatrixPaletteAttr *palette = igBlendMatrixPaletteAttr::_instantiateFromPool(traversal->getMemoryPool());
    traversal->_bmpaList->append(palette);
    palette->release();
    setMatrixCount(palette, select->_blendMatrixIndices->getCount());
    for (int i = 0; i < select->_blendMatrixIndices->getCount(); i++) {
        palette->_matrixIndices[i] = select->_blendMatrixIndices->get(i);
    }
    manager->pushAttr(palette);
    IG_TRAVERSAL_RETURN result = igCommonTraverseAttributeSet(traversal, select);
    manager->popAttr(palette);
    return stopOrContinue(result);
}

IG_TRAVERSAL_RETURN igCompileTraverseCompiledGraph(igTraversal *trav, igObject *object) {
    igCompileTraversal *traversal = (igCompileTraversal *)trav;
    igCompiledGraph *graph = (igCompiledGraph *)object;
    if (graph->_compiledList->getCount() > 0) {
        graph->reset();
    }
    return stopOrContinue(igTraverseGroup(traversal, graph));
}

IG_TRAVERSAL_RETURN igCompileTraverseActor(igTraversal *traversal, igObject *object) {
    return IG_TRAVERSAL_CONTINUE;
}

IG_TRAVERSAL_RETURN igCompileTraverseSegment(igTraversal *traversal, igObject *object) {
    return IG_TRAVERSAL_CONTINUE;
}
}
}
