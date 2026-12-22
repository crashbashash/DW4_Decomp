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
    if (igMetaObject_IsOfType(meta, g_igJoint_metaObject)) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseJointTransform);
        return;
    }
    if (igMetaObject_IsOfType(meta, igTransform::getClassMeta())) {
        _setFunction(tpl, meta, (igTraversalFunction *)igCompileTraversal_TraverseTransform);
        return;
    }
    if (igMetaObject_IsOfType(meta, g_igCompiledGraph_metaObject)) {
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
        igSmartPointer<igCompiledTransform> info(igCompiledTransform_Create(getMemoryPool()));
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
        info = igCompiledTransform_Create(traversal->getMemoryPool());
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
        if (self->isOfType(g_igJoint_metaObject)) {
            if (traversal->_jointChainCount_ == 1) {
                info->_isJointChainStart = true;
            }
            info->_invJoint = (igMatrix44f *)((char *)self + g_igJoint_inverseOriginalTransformField->_offset);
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
    result = igTraversal_TraverseChildren((igTraversal *)traversal, (igNode *)self);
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
            igSmartPointer<Gap::Sg::igCompiledTransform> info(igCompiledTransform_Create(traversal->getMemoryPool()));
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
                igSmartPointer<Gap::Sg::igCompiledTransform> info(igCompiledTransform_Create(traversal->getMemoryPool()));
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
    ((Gap::Core::igObjectList *)traversal->_environmentShader2List.p)->append(shader);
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
    info = igCompiledTransform_Create(traversal->getMemoryPool());
    info->_parentIdx = select->_matrixIndex;
    traversal->_mvmList->append(mvm);
    traversal->_xformInfoList->append(info);
    mvm->release();
    info->release();
    manager->pushAttr(mvm);
    result = igTraversal_TraverseChildren((igTraversal *)traversal, (igNode *)select);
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
    int result = igCommonTraversal_TraverseAttrSet((igCommonTraversal *)traversal, (igAttrSet *)select);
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
    if (igTraversal_TraverseChildren((igTraversal *)traversal, (igNode *)graph) == 2) {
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

template <class T> static inline void setValueAt(igTDataList<T> *list, int i, T value) {
    if (list->_count != 0 && i >= 0 && i < list->_count) {
        list->_data[i] = value;
    }
}
template <class T> static inline void appendValue(igTDataList<T> *list, T value) {
    int n = list->_count;
    if (n < list->_capacity) {
        list->_count = list->count() + 1;
    } else {
        ((Gap::Core::igDataList *)list)->resizeAndSetCount(n + 1, 4);
    }
    list->_data[n] = value;
}

static inline void appendAttr(igTDataList<Gap::Attrs::igAttr *> *const &list, Gap::Attrs::igAttr *attr) {
    int n;
    igTDataList<Gap::Attrs::igAttr *> *attrs = list;
    n = attrs->_count;
    if (n < attrs->_capacity) {
        attrs->_count = attrs->count() + 1;
    } else {
        ((Gap::Core::igDataList *)attrs)->resizeAndSetCount(n + 1, 4);
    }
    attrs->_data[n] = attr;
}

/* Appends a display list's attributes to the graph's, nested display lists expanded in place. */
void igCompiledGraph_AppendDisplayList(Gap::Sg::igCompiledGraph *graph, Gap::Attrs::igDisplayListAttr *displayList) {
    int i;
    int n;
    n = displayList->_contents->_count;
    for (i = 0; i < n; i++) {
        int count;
        Gap::Attrs::igAttr *attr = displayList->_contents->getArray()[i];
        if (attr->isOfType(Gap::Attrs::igDisplayListAttr::getClassMeta()) != 0) {
            igCompiledGraph_AppendDisplayList(graph, (Gap::Attrs::igDisplayListAttr *)attr);
        } else {
            igTDataList<Gap::Attrs::igAttr *> *attributes = graph->_attributes;
            count = attributes->_count;
            if (count < attributes->_capacity) {
                attributes->_count = attributes->count() + 1;
            } else {
                ((Gap::Core::igDataList *)attributes)->resizeAndSetCount(count + 1, 4);
            }
            attributes->_data[count] = attr;
        }
    }
}

void igAttrSet_ShareCompiledAttrs(Gap::Sg::igCompiledGraph *graph, igCompileTraversal *traversal) {
    igTDataList<Gap::Attrs::igAttr *> *defaults =
        (igTDataList<Gap::Attrs::igAttr *> *)((igAttrStackManager *)traversal->_attrStack)->_attrDefaults;
    int i;
    int count;
    if (graph->_defaultAttrMode == 0) {
        i = 0;
        while (i < graph->_attributes->_count) {
            if (defaults->find(graph->_attributes->_data[i]) != -1) {
                List_RemoveWordAt((igDataList *)graph->_attributes, i);
            } else {
                i++;
            }
        }
        return;
    }
    i = graph->_attributes->_count;
    if (graph->_defaultAttrMode == 1) {
        while (i != 0) {
            i--;
            if (defaults->find(graph->_attributes->_data[i]) == -1) {
                break;
            }
            List_RemoveWordAt((igDataList *)graph->_attributes, graph->_attributes->_count - 1);
        }
    }
    count = graph->_attributes->_count;
    for (i = 0; i < count; i++) {
        Gap::Attrs::igAttr *attr = graph->_attributes->_data[i];
        if (defaults->find(attr) != -1) {
            bool unique;
            appendValue((igTDataList<Gap::Attrs::igAttr **> *)graph->_defaultAttrSlots, &graph->_attributes->_data[i]);
            int shared = graph->_sharedAttrs->_count;
            unique = true;
            if (Gap::Attrs::igLightStateAttr::getClassMeta() != attr->getMeta()) {
                int j;
                for (j = 0; j < shared; j++) {
                    Gap::Attrs::igAttr *other = (Gap::Attrs::igAttr *)graph->_sharedAttrs->get(j);
                    if (other->isAlikeShallow(attr)) {
                        setValueAt(graph->_attributes, i, other);
                        appendAttr((igTDataList<Gap::Attrs::igAttr *> *)graph->_defaultAttrs, other);
                        unique = false;
                        break;
                    }
                }
            }
            if (unique) {
                Gap::Attrs::igAttr *copy = (Gap::Attrs::igAttr *)attr->cloneViaMetadata(0);
                setValueAt(graph->_attributes, i, copy);
                appendAttr((igTDataList<Gap::Attrs::igAttr *> *)graph->_defaultAttrs, copy);
                graph->_sharedAttrs->append(copy);
                copy->release();
            }
        }
    }
}

/* Records every place in the graph's attribute list that holds one of the traversal's model-view matrices,
 * with the matrix's index. */
void igCompiledGraph_RecordMatrixSlots(Gap::Sg::igCompiledGraph *graph, igCompileTraversal *traversal) {
    typedef igTDataList<Gap::Attrs::igAttr *> AttrList;
    int index;
    igTDataList<int> *indices;
    int n;
    int i;
    int j;
    Gap::Attrs::igAttr **slot;
    Gap::Attrs::igAttr *matrix;
    int index2;
    igTDataList<Gap::Attrs::igAttr **> *slots;
    n = ((AttrList *)traversal->_mvmList)->count();
    for (i = 0; i < n; i++) {
        matrix = ((AttrList *)traversal->_mvmList)->_data[i];
        j = graph->_attributes->find(matrix);
        while (j != -1) {
            indices = (igTDataList<int> *)graph->_matrixIndices;
            index = indices->_count;
            if (index < indices->_capacity) {
                indices->_count = indices->count() + 1;
            } else {
                ((Gap::Core::igDataList *)indices)->resizeAndSetCount(index + 1, 4);
            }
            indices->_data[index] = i;
            slot = graph->_attributes->_data + j;
            slots = (igTDataList<Gap::Attrs::igAttr **> *)graph->_matrixSlots;
            index2 = slots->_count;
            if (index2 < slots->_capacity) {
                slots->_count = slots->count() + 1;
            } else {
                ((Gap::Core::igDataList *)slots)->resizeAndSetCount(index2 + 1, 4);
            }
            slots->_data[index2] = slot;
            j = graph->_attributes->find(matrix, j + 1);
        }
    }
}

typedef igTDataList<void *> MatrixObjectPtrList;

/* Gives every blend-matrix list a palette of its own, its matrices replaced by their indices in the
 * traversal's matrix-object list, records the palettes, and puts the graph's copy of the matrix-optimization
 * state in place of the traversal's. */
int igCompiledGraph_BuildBlendPalettes(Gap::Sg::igCompiledGraph *graph, igCompileTraversal *traversal) {
    int count = graph->_attributes->_count;
    int i;
    for (i = 0; i < count; i++) {
        Gap::Attrs::igAttr *attr = graph->_attributes->_data[i];
        if (attr->isOfType(g_igVertexBlendMatrixListAttr_metaObject) != 0) {
            Gap::Sg::igBlendListRecord *record = Gap::Sg::igBlendListRecord::_instantiateFromPool(((Gap::Core::igObject *)traversal)->getMemoryPool());
            Gap::Attrs::igBlendMatrixPaletteAttr *palette;
            unsigned int n;
            int j;
            graph->_blendRecords->append(record);
            record->release();
            palette = Gap::Attrs::igBlendMatrixPaletteAttr::_instantiateFromPool(((Gap::Core::igObject *)traversal)->getMemoryPool());
            record->_attr = palette;
            palette->release();
            record->_fwdPtr = (Gap::Attrs::igAttr *)&graph->_attributes->_data[i];
            setValueAt(graph->_attributes, i, (Gap::Attrs::igAttr *)palette);
            igVertexBlendMatrixListAttr *blendList = (igVertexBlendMatrixListAttr *)attr;
            n = ((MatrixObjectPtrList *)blendList->_matrixList)->_count;
            setMatrixCount(palette, n);
            for (j = 0; j < (int)n; j++) {
                int index = ((MatrixObjectPtrList *)traversal->_moList)->find(((MatrixObjectPtrList *)blendList->_matrixList)->_data[j]);
                if (index == -1) {
                    index = 0;
                }
                ((int *)palette->_matrixIndices)[(unsigned int)j] = index;
            }
        } else if (attr->isOfType(Gap::Attrs::igBlendMatrixPaletteAttr::getClassMeta()) != 0) {
            Gap::Sg::igBlendListRecord *record = Gap::Sg::igBlendListRecord::_instantiateFromPool(((Gap::Core::igObject *)traversal)->getMemoryPool());
            graph->_blendRecords->append(record);
            record->release();
            record->_attr = (Gap::Attrs::igBlendMatrixPaletteAttr *)attr;
            record->_fwdPtr = (Gap::Attrs::igAttr *)&graph->_attributes->_data[i];
            setValueAt(graph->_attributes, i, attr);
        } else if (Gap::Attrs::igMatrixOptStateAttr::getClassMeta() == attr->getMeta()) {
            Gap::Attrs::igAttr *state = graph->_matrixOptimization;
            setValueAt(graph->_attributes, i, state);
        }
    }
    return 0;
}

/* Compiles the graph's children for the visual context: 0 on success, 1 without children, 3 when the subtree
 * holds a shader, 4 when nothing was compiled; the result is kept in _status. */
int igCompiledGraph_Compile(Gap::Sg::igCompiledGraph *self, Gap::Gfx::igVisualContext *vc) {
    Gap::Attrs::igDisplayListAttr *output;
    if (self->_attributes->_count > 0) {
        self->reset();
    }
    Gap::Sg::igCompileTraversal *traversal = (Gap::Sg::igCompileTraversal *)FUN_001a2ef0((int)((Gap::Core::igObject *)vc)->getMemoryPool());
    traversal->setVisualContext(vc);
    self->_matrixOptimization = (Gap::Attrs::igMatrixOptStateAttr *)traversal->_matrixOptimization->cloneViaMetadata(0);
    self->_matrixOptimization->release();
    igMatrix44f viewMatrix;
    igMatrix44f_SetIdentity(viewMatrix.m);
    Gap::Sg::igGroup *group = Gap::Sg::igGroup::_instantiateFromPool(traversal->getMemoryPool());
    int count = self->getChildCount();
    if (count == 0) {
        group->release();
        traversal->release();
        return self->_status = 1;
    }
    for (int i = 0; i < count; i++) {
        group->appendChild(self->getChild(i));
    }
    traversal->setViewMatrix(&viewMatrix);
    traversal->apply(group);
    output = (Gap::Attrs::igDisplayListAttr *)((igCommonTraversalDispatchView *)traversal)->getOutput();
    group->release();
    if (traversal->_containsShader) {
        traversal->release();
        return self->_status = 3;
    }
    igCompiledGraph_AppendDisplayList(self, output);
    if (self->_attributes->_count == 0) {
        traversal->release();
        return self->_status = 4;
    }
    int i;
    int n = traversal->_mvmList->_count;
    for (i = 0; i < n; i++) {
        self->_mvmList->append(traversal->_mvmList->get(i));
    }
    n = traversal->_xformInfoList->_count;
    for (i = 0; i < n; i++) {
        self->_xformInfoList->append(traversal->_xformInfoList->get(i));
    }
    self->_moCount = traversal->_moList->_count;
    if (g_compileKeepBound != 0 && traversal->_bound != 0 && self->_bound == 0) {
        Gap::Math::igAABox *box = Gap::Math::igAABox::_instantiateFromPool(traversal->getMemoryPool());
        box->_min = traversal->_bound->_min;
        box->_max = traversal->_bound->_max;
        self->_bound = box;
        box->release();
    }
    n = ((Gap::Core::igObjectList *)traversal->_environmentShader2List.p)->_count;
    for (i = 0; i < n; i++) {
        ((Gap::Core::igObjectList *)self->_environmentShader2List.p)->append(((Gap::Core::igObjectList *)traversal->_environmentShader2List.p)->get(i));
    }
    igAttrSet_ShareCompiledAttrs(self, (igCompileTraversal *)traversal);
    igCompiledGraph_RecordMatrixSlots(self, (igCompileTraversal *)traversal);
    int status = self->_status = igCompiledGraph_BuildBlendPalettes(self, (igCompileTraversal *)traversal);
    if (status != 0) {
        self->reset();
        self->_status = status;
        traversal->release();
        return status;
    }
    traversal->release();
    return 0;
}

static inline int hasFree(const igObjectPool *pool) {
    const int count = pool->_count;
    return pool->_freeIndex < count;
}
static inline igObject *nextPooled(igObjectPool *pool, void *create) {
    int index;
    if (!hasFree(pool)) {
        ((Gap::Sg::igObjectPool *)pool)->grow((Gap::Core::igObject *(*)(igMemoryPoolView *))create);
    }
    index = pool->_freeIndex;
    pool->_freeIndex = index + 1;
    return ((igObject **)pool->_data)[index];
}

static inline void multiplyInPlace(igMatrix44f &product, const igMatrix44f &a, const igMatrix44f &b) {
    float *p = product.m;
    const float *x = a.m;
    const float *y = b.m;
    MultiplyMatrices(p, x, y);
}

static inline igMatrix44f *matrixOf(const igMetaField *field, Gap::Core::igObject *object) { return (igMatrix44f *)((char *)object + field->_offset); }
static inline bool isCompiled(const Gap::Sg::igCompiledGraph *graph) { return graph->_attributes->_count > 0 ? true : false; }

static inline int isZero(int count) { return count == 0; }
static inline igObject *entryOf(AttrObjectStack *stack, int index) { return stack->_data[index]; }
static inline igObject *topOfStack(AttrObjectStack *stack) {
    int count = stack->_count;
    if (isZero(count)) {
        return 0;
    }
    return entryOf(stack, count - 1);
}
static inline igObject *topFor(const Gap::Sg::igAttrStackManager *manager, const igMetaObject *meta) {
    return topOfStack(((AttrObjectStackList *)manager->_attrStacks.p)->get(manager->getAttrHandle(meta)));
}
static inline igObject *currentOf(AttrObjectStack *stack) {
    if (stack->_cachedOverride >= 0) {
        return entryOf(stack, stack->_cachedOverride);
    }
    if (stack->_count != 0) {
        return entryOf(stack, stack->_count - 1);
    }
    return (igObject *)stack->_default;
}
static inline igMatrix44f *lastPalette(const Gap::Sg::igNonRefCountedTransformList *palettes) {
    return palettes->_count > 0 ? (igMatrix44f *)palettes->get(palettes->_count - 1) : 0;
}
/* The kit's sortedFind (alchemy-kit_202309 igCore/igTDataList.h), and the typed list's two forwards to it. */
static inline igLightAttr *const *lightArray(const Gap::Attrs::igNonRefCountedAttrList *list) { return (igLightAttr *const *)(void *)list->_data; }
static inline int sortedFindValue(const Gap::Attrs::igNonRefCountedAttrList *list, igLightAttr *const &value) {
    int left, right, middle;
    igLightAttr *curVal;
    left = middle = 0;
    right = (int)list->_count - 1;
    while (left < right) {
        middle = (left + right) >> 1;
        curVal = lightArray(list)[middle];
        if (curVal < value) {
            left = middle + 1;
        } else if (curVal > value) {
            right = middle - 1;
        } else {
            return middle;
        }
    }
    if (list->_count == 0) {
        return -1;
    }
    curVal = lightArray(list)[left];
    if ((value < curVal) || (value > curVal)) {
        return -1;
    }
    return left;
}
static inline int sortedFindObject(const Gap::Attrs::igNonRefCountedAttrList *list, const igLightAttr *object) {
    return sortedFindValue(list, (igLightAttr *const &)object);
}
static inline int sortedFindLight(const Gap::Attrs::igNonRefCountedAttrList *list, const igLightAttr *light) {
    return sortedFindObject(list, (igLightAttr *const &)light);
}
/* The kit's igAttrStackManager::getLightAttrHandle. */
static inline int getLightAttrHandle(const Gap::Sg::igAttrStackManager *manager, Gap::Attrs::igLightStateAttr *lightState) {
    igLightAttr *light = (igLightAttr *)lightState->_light.p;
    const int place = sortedFindLight(manager->_lightAttrAddrs, light);
    const int offset = manager->_lightAttrStackAddrs->get(place);
    return manager->getAttrHandle(lightState, offset);
}
static inline void setBlendMatrixCount(Gap::Attrs::igBlendMatricesAttr *attr, unsigned int count) {
    if (attr->_matrixCacheCapacity < count) {
        if (attr->_matrixCache != 0) {
            attr->free((void *)attr->_matrixCache);
        }
        attr->_matrixCache = (int)attr->mallocAligned(count << 6, 16);
        attr->_matrixCacheCapacity = count;
    }
    attr->_currentMatrixCount = count;
}

/* Brings a compiled graph up to date with the traversal: compiles it when it has not been, stores the current
 * attributes in the slots that share them, and gives the graph fresh model-view and blend matrices, from the bone
 * palette when one is pushed and from the graph's own transforms otherwise. Returns the graph's status, 0 when it
 * can be drawn compiled.
 * Byte-only order: the function-level locals are declared in the order their stack slots and saved registers take. */
int igCompiledGraph_Update(Gap::Sg::igCompiledGraph *graph, Gap::Sg::igCompileTraversal *traversal) {
    int mvmCount;
    Gap::Sg::igCompiledTransform *info;
    igMatrix44f *base;
    Gap::Attrs::igModelViewMatrixAttr *local;
    long long time;
    int indexCount;
    igMatrix44f *bones;
    int i;
    int slot;
    Gap::Core::igNonRefCountedObjectList *objects;

    if (graph->getStatus() != 0) {
        return graph->_status;
    }
    if (!isCompiled(graph)) {
        int status = igCompiledGraph_Compile(graph, traversal->_vc);
        if (status != 0) {
            return status;
        }
    }
    base = &((Gap::Attrs::igModelViewMatrixAttr *)topFor(traversal->_attrStack, Gap::Attrs::igModelViewMatrixAttr::getClassMeta()))->_m;
    time = traversal->getTimeAsLong();
    graph->_currentMvms->_count = 0;
    int slotCount = graph->_defaultAttrSlots->_count;
    for (i = 0; i < slotCount; i++) {
        Gap::Attrs::igAttr *attr = graph->_defaultAttrs->get(i);
        if (Gap::Attrs::igLightStateAttr::getClassMeta() == ((Gap::Core::igObject *)attr)->getMeta()) {
            continue;
        }
        Gap::Sg::igAttrStackManager *manager = traversal->_attrStack;
        int handle;
        if (Gap::Attrs::igLightStateAttr::getClassMeta() == ((Gap::Core::igObject *)attr)->getMeta()) {
            handle = getLightAttrHandle(manager, (Gap::Attrs::igLightStateAttr *)attr);
        } else {
            handle = manager->getAttrHandle(attr);
        }
        AttrObjectStack *stack = ((AttrObjectStackList *)traversal->_attrStack->_attrStacks.p)->get(handle);
        Gap::Attrs::igAttr **slot = graph->_defaultAttrSlots->get(i);
        *slot = (Gap::Attrs::igAttr *)currentOf(stack);
    }
    int shaderCount = graph->_environmentShader2List->_count;
    for (int i = 0; i < shaderCount; i++) {
        ((igTDataList<Gap::Sg::igEnvironmentMapShader2 *> *)graph->_environmentShader2List.p)->_data[i]->update(traversal);
    }
    bones = lastPalette(traversal->_boneMatrixPaletteList);
    indexCount = graph->_matrixIndices->_count;
    mvmCount = graph->_mvmList->_count;
    slot = 0;
    if (bones == 0) {
        objects = (Gap::Core::igNonRefCountedObjectList *)traversal->_matrixObjectList.p;
        objects->_count = 0;
        igObjectPool *objectPool = (igObjectPool *)traversal->_matrixObjectPool.p;
        int objectCount = graph->_moCount;
        for (i = 0; i < objectCount; i++) {
            Gap::Core::igObject *object = (Gap::Core::igObject *)nextPooled(objectPool, (void *)Gap::Utils::igMatrixObject::_instantiateFromPool);
            objects->append(object);
        }
        Gap::Attrs::igModelViewMatrixAttr *mvm = (Gap::Attrs::igModelViewMatrixAttr *)nextPooled((igObjectPool *)traversal->_matrixPool.p, (void *)Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool);
        graph->_currentMvms->append(mvm);
        igMatrix44f_Copy(mvm->_m.m, base->m);
        while (slot < indexCount && graph->_matrixIndices->get(slot) == 0) {
            *graph->_matrixSlots->get(slot++) = mvm;
        }
        for (i = 1; i < mvmCount; i++) {
            local = ((igTDataList<Gap::Attrs::igModelViewMatrixAttr *> *)graph->_mvmList.p)->get(i);
            info = ((igTDataList<Gap::Sg::igCompiledTransform *> *)graph->_xformInfoList.p)->_data[i];
            Gap::Attrs::igModelViewMatrixAttr *mvm = (Gap::Attrs::igModelViewMatrixAttr *)nextPooled((igObjectPool *)traversal->_matrixPool.p, (void *)Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool);
            graph->_currentMvms->append(mvm);
            Gap::Sg::igTransformSource *source = info->_source;
            if (source != 0) {
                source->getMatrix(local->_m, time);
            }
            if (info->_parentIdx >= 0) {
                multiplyInPlace(mvm->_m, local->_m, ((Gap::Attrs::igModelViewMatrixAttr **)graph->_currentMvms->_data)[info->_parentIdx]->_m);
            } else {
                igMatrix44f_Copy(mvm->_m.m, local->_m.m);
            }
            while (slot < indexCount && graph->_matrixIndices->get(slot) == i) {
                *graph->_matrixSlots->get(slot++) = mvm;
            }
            if (info->_invJoint != 0) {
                multiplyInPlace(*matrixOf(g_igMatrixObject_mMetaField, objects->get(info->_moIdx)), *info->_invJoint, mvm->_m);
            }
        }
        int count = graph->_blendRecords->_count;
        for (i = 0; i < count; i++) {
            Gap::Sg::igBlendListRecord *record = ((igTDataList<Gap::Sg::igBlendListRecord *> *)graph->_blendRecords)->_data[i];
            Gap::Attrs::igBlendMatrixPaletteAttr *palette = record->_attr.p;
            Gap::Attrs::igBlendMatricesAttr *blend = (Gap::Attrs::igBlendMatricesAttr *)nextPooled((igObjectPool *)traversal->_blendMatricesAttrPool.p, (void *)Gap::Attrs::igBlendMatricesAttr::_instantiateFromPool);
            setBlendMatrixCount(blend, palette->_currentMatrixCount);
            unsigned int j;
            int *index = (int *)palette->_matrixIndices;
            igMatrix44f *out = (igMatrix44f *)blend->_matrixCache;
            for (j = 0; j < palette->_currentMatrixCount; j++) {
                igMatrix44f_Copy(out->m, matrixOf(g_igMatrixObject_mMetaField, objects->get(*index++))->m);
                out++;
            }
            *(Gap::Attrs::igAttr **)record->_fwdPtr = blend;
        }
        return 0;
    }
    for (i = 0; i < mvmCount; i++) {
        info = ((igTDataList<Gap::Sg::igCompiledTransform *> *)graph->_xformInfoList.p)->_data[i];
        Gap::Attrs::igModelViewMatrixAttr *mvm = (Gap::Attrs::igModelViewMatrixAttr *)nextPooled((igObjectPool *)traversal->_matrixPool.p, (void *)Gap::Attrs::igModelViewMatrixAttr::_instantiateFromPool);
        graph->_currentMvms->append(mvm);
        if (info->_boneIndex <= 0) {
            igMatrix44f_Copy(mvm->_m.m, bones->m);
        } else {
            igMatrix44f_Multiply(mvm->_m.m, bones[info->_boneIndex].m, bones->m);
        }
        while (slot < indexCount && graph->_matrixIndices->get(slot) == i) {
            *graph->_matrixSlots->get(slot++) = mvm;
        }
    }
    int count = graph->_blendRecords->_count;
    igMatrix44f *blends = lastPalette(traversal->_blendMatrixPaletteList);
    for (i = 0; i < count; i++) {
        Gap::Sg::igBlendListRecord *record = ((igTDataList<Gap::Sg::igBlendListRecord *> *)graph->_blendRecords)->_data[i];
        Gap::Attrs::igBlendMatrixPaletteAttr *palette = record->_attr.p;
        Gap::Attrs::igBlendMatricesAttr *blend = (Gap::Attrs::igBlendMatricesAttr *)nextPooled((igObjectPool *)traversal->_blendMatricesAttrPool.p, (void *)Gap::Attrs::igBlendMatricesAttr::_instantiateFromPool);
        setBlendMatrixCount(blend, palette->_currentMatrixCount);
        unsigned int j;
        int *index = (int *)palette->_matrixIndices;
        igMatrix44f *out = (igMatrix44f *)blend->_matrixCache;
        for (j = 0; j < palette->_currentMatrixCount; j++) {
            igMatrix44f_Copy(out->m, blends[*index++].m);
            out++;
        }
        *(Gap::Attrs::igAttr **)record->_fwdPtr = blend;
    }
    return 0;
}
