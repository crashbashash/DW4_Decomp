namespace Gap {
namespace Sg {

igMetaObject *igCompiledGraph::_Meta;

/* Appends a display list's attributes to the graph's, nested display lists expanded in place. */
void igCompiledGraph::appendDisplayList(igDisplayListAttr *displayList)
{
    int i;
    int n;
    n = displayList->_contents->_count;
    for (i = 0; i < n; i++) {
        igAttr *attr = displayList->_contents->get(i);
        if (attr->isOfType(igDisplayListAttr::getClassMeta())) {
            appendDisplayList((igDisplayListAttr *)attr);
        } else {
            _attributes->append(attr);
        }
    }
}

/* Keeps the attributes equal to the traversal's defaults out of the graph, or, in the other modes, records their
 * places and puts copies there, one for all the attributes that are alike. */
void igCompiledGraph::shareDefaultAttrs(igCompileTraversal *traversal)
{
    igAttrList *defaults = traversal->_attrStack->_attrDefaults;
    int i;
    int count;
    if (_defaultAttrMode == 0) {
        i = 0;
        while (i < _attributes->_count) {
            if (defaults->find(_attributes->get(i), 0) != -1) {
                _attributes->remove(i);
            } else {
                i++;
            }
        }
        return;
    }
    i = _attributes->_count;
    if (_defaultAttrMode == 1) {
        while (i != 0) {
            i--;
            if (defaults->find(_attributes->get(i), 0) == -1) {
                break;
            }
            _attributes->removeLast();
        }
    }
    count = _attributes->_count;
    for (i = 0; i < count; i++) {
        igAttr *attr = _attributes->get(i);
        if (defaults->find(attr, 0) != -1) {
            bool unique;
            _defaultAttrSlots->append((igAttr **)_attributes->getArray() + i);
            int shared = _sharedAttrs->_count;
            unique = true;
            if (igLightStateAttr::getClassMeta() != attr->getMeta()) {
                int j;
                for (j = 0; j < shared; j++) {
                    igAttr *other = _sharedAttrs->get(j);
                    if (other->isAlikeShallow(attr)) {
                        _attributes->set(i, other);
                        _defaultAttrs->append(other);
                        unique = false;
                        break;
                    }
                }
            }
            if (unique) {
                igAttr *copy = (igAttr *)attr->cloneViaMetadata(0);
                _attributes->set(i, copy);
                _defaultAttrs->append(copy);
                _sharedAttrs->append(copy);
                copy->release();
            }
        }
    }
}

/* Records every place in the graph's attribute list that holds one of the traversal's model-view matrices,
 * with the matrix's index. */
void igCompiledGraph::recordMatrixSlots(igCompileTraversal *traversal)
{
    int n;
    int i;
    int j;
    igModelViewMatrixAttr *matrix;
    n = traversal->_mvmList->_count;
    for (i = 0; i < n; i++) {
        matrix = traversal->_mvmList->get(i);
        j = _attributes->find(matrix);
        while (j != -1) {
            _matrixIndices->append(i);
            _matrixSlots->append((igAttr **)_attributes->getArray() + j);
            j = _attributes->find(matrix, j + 1);
        }
    }
}

/* Gives every blend-matrix list a palette of its own, its matrices replaced by their indices in the
 * traversal's matrix-object list, records the palettes, and puts the graph's copy of the matrix-optimization
 * state in place of the traversal's. */
int igCompiledGraph::buildBlendPalettes(igCompileTraversal *traversal)
{
    int count = _attributes->_count;
    int i;
    for (i = 0; i < count; i++) {
        igAttr *attr = _attributes->get(i);
        if (attr->isOfType(g_igVertexBlendMatrixListAttr_metaObject)) {
            igBlendListRecord *record = igBlendListRecord::_instantiateFromPool(traversal->getMemoryPool());
            igBlendMatrixPaletteAttr *palette;
            unsigned int n;
            int j;
            _blendRecords->append(record);
            record->release();
            palette = igBlendMatrixPaletteAttr::_instantiateFromPool(traversal->getMemoryPool());
            record->_attr = palette;
            palette->release();
            record->_fwdPtr = (igAttr *)(_attributes->getArray() + i);
            _attributes->set(i, palette);
            n = ((igNonRefCountedMatrixObjectList *)((igVertexBlendMatrixListAttr *)attr)->_matrixList)->_count;
            setMatrixCount(palette, n);
            for (j = 0; j < (int)n; j++) {
                int index = traversal->_moList->find(((igNonRefCountedMatrixObjectList *)((igVertexBlendMatrixListAttr *)attr)->_matrixList)->get(j));
                if (index == -1) {
                    index = 0;
                }
                ((int *)palette->_matrixIndices)[(unsigned int)j] = index;
            }
        } else if (attr->isOfType(igBlendMatrixPaletteAttr::getClassMeta())) {
            igBlendListRecord *record = igBlendListRecord::_instantiateFromPool(traversal->getMemoryPool());
            _blendRecords->append(record);
            record->release();
            record->_attr = (igBlendMatrixPaletteAttr *)attr;
            record->_fwdPtr = (igAttr *)(_attributes->getArray() + i);
            _attributes->set(i, attr);
        } else if (igMatrixOptStateAttr::getClassMeta() == attr->getMeta()) {
            _attributes->set(i, _matrixOptimization);
        }
    }
    return 0;
}

/* Compiles the graph's children for the visual context: 0 on success, 1 without children, 3 when the subtree
 * holds a shader, 4 when nothing was compiled; the result is kept in _status. */
int igCompiledGraph::compile(igVisualContext *vc)
{
    igDisplayListAttr *output;
    if (_attributes->_count > 0) {
        reset();
    }
    igCompileTraversal *traversal = igCompileTraversal::_instantiateFromPool(vc->getMemoryPool());
    traversal->setVisualContext(vc);
    _matrixOptimization = (igMatrixOptStateAttr *)traversal->_matrixOptimization->cloneViaMetadata(0);
    _matrixOptimization->release();
    igMatrix44f viewMatrix;
    igMatrix44f_SetIdentity(viewMatrix.m);
    igGroup *group = igGroup::_instantiateFromPool(traversal->getMemoryPool());
    int count = getChildCount();
    if (count == 0) {
        group->release();
        traversal->release();
        return _status = 1;
    }
    for (int i = 0; i < count; i++) {
        group->appendChild(getChild(i));
    }
    traversal->setViewMatrix(&viewMatrix);
    traversal->apply(group);
    output = (igDisplayListAttr *)((igCommonTraversalDispatchView *)traversal)->getOutput();
    group->release();
    if (traversal->_containsShader) {
        traversal->release();
        return _status = 3;
    }
    appendDisplayList(output);
    if (_attributes->_count == 0) {
        traversal->release();
        return _status = 4;
    }
    int i;
    int n = traversal->_mvmList->_count;
    for (i = 0; i < n; i++) {
        _mvmList->append(traversal->_mvmList->get(i));
    }
    n = traversal->_xformInfoList->_count;
    for (i = 0; i < n; i++) {
        _xformInfoList->append(traversal->_xformInfoList->get(i));
    }
    _moCount = traversal->_moList->_count;
    if (g_compileKeepBound != 0 && traversal->_bound != 0 && _bound == 0) {
        igAABox *box = igAABox::_instantiateFromPool(traversal->getMemoryPool());
        box->_min = traversal->_bound->_min;
        box->_max = traversal->_bound->_max;
        _bound = box;
        box->release();
    }
    n = traversal->_environmentShader2List->_count;
    for (i = 0; i < n; i++) {
        _environmentShader2List->append(traversal->_environmentShader2List->get(i));
    }
    shareDefaultAttrs(traversal);
    recordMatrixSlots(traversal);
    int status = _status = buildBlendPalettes(traversal);
    if (status != 0) {
        reset();
        _status = status;
        traversal->release();
        return status;
    }
    traversal->release();
    return 0;
}

static inline void multiplyInPlace(igMatrix44f &product, const igMatrix44f &a, const igMatrix44f &b)
{
    float *p = product.m;
    const float *x = a.m;
    const float *y = b.m;
    MultiplyMatrices(p, x, y);
}

static inline int hasFree(const igObjectPool *pool) {
    const int count = pool->_count;
    return pool->_freeIndex < count;
}

static inline igObject *nextPooled(igObjectPool *pool, void *create) {
    int index;
    if (!hasFree(pool)) {
        pool->grow((igObject *(*)(igMemoryPoolView *))create);
    }
    index = pool->_freeIndex;
    pool->_freeIndex = index + 1;
    return ((igObject **)pool->_data)[index];
}

/* matching construct: these helpers, and the lists' arrays read without their getters in update(), stand for the kit's
 * inlines (the attribute stack's getTop and getTopOrDefault, the pools' allocate, the lists' get, the matrix object's
 * getMatrix), which give the same code with other registers in this one function. */
static inline int isZero(int count) { return count == 0; }

static inline igAttr *entryOf(const igAttrStack *stack, int index) { return ((igAttr **)stack->_data)[index]; }

static inline igAttr *topOfStack(const igAttrStack *stack) {
    int count = stack->_count;
    if (isZero(count)) {
        return 0;
    }
    return entryOf(stack, count - 1);
}

static inline igAttr *topFor(const igAttrStackManager *manager, const igMetaObject *meta) {
    return topOfStack(((igTDataList<igAttrStack *> *)manager->_attrStacks.p)->get(manager->getAttrHandle(meta)));
}

static inline igAttr *currentOf(const igAttrStack *stack) {
    if (stack->_cachedOverride >= 0) {
        return entryOf(stack, stack->_cachedOverride);
    }
    if (stack->_count != 0) {
        return entryOf(stack, stack->_count - 1);
    }
    return stack->_default;
}

static inline igMatrix44f *matrixOf(const ::igMetaField *field, igMatrixObject *object) { return (igMatrix44f *)((char *)object + field->_offset); }

static inline igMatrix44f *lastPalette(const igNonRefCountedTransformList *palettes)
{
    return palettes->_count > 0 ? (igMatrix44f *)palettes->get(palettes->_count - 1) : 0;
}

static inline void setBlendMatrixCount(igBlendMatricesAttr *attr, unsigned int count)
{
    if (attr->_matrixCacheCapacity < count) {
        if (attr->_matrixCache != 0) {
            attr->free((void *)attr->_matrixCache);
        }
        attr->_matrixCache = (int)attr->mallocAligned(count << 6, 16);
        attr->_matrixCacheCapacity = count;
    }
    attr->_currentMatrixCount = count;
}

/* Brings the graph up to date with the traversal: compiles it when it has not been, stores the current
 * attributes in the slots that share them, and gives the graph fresh model-view and blend matrices, from the bone
 * palette when one is pushed and from the graph's own transforms otherwise. Returns the graph's status, 0 when it
 * can be drawn compiled.
 * Byte-only order: the function-level locals are declared in the order their stack slots and saved registers take. */
int igCompiledGraph::update(igCommonTraversal *traversal)
{
    int mvmCount;
    igCompiledTransform *info;
    igMatrix44f *base;
    igModelViewMatrixAttr *local;
    long long time;
    int indexCount;
    igMatrix44f *bones;
    int i;
    int slot;
    igNonRefCountedMatrixObjectList *objects;

    if (getStatus() != 0) {
        return _status;
    }
    if (!isCompiled()) {
        int status = compile(traversal->_vc);
        if (status != 0) {
            return status;
        }
    }
    base = &((igModelViewMatrixAttr *)topFor(traversal->_attrStack, igModelViewMatrixAttr::getClassMeta()))->_m;
    time = traversal->getTimeAsLong();
    _currentMvms->_count = 0;
    int slotCount = _defaultAttrSlots->_count;
    for (i = 0; i < slotCount; i++) {
        igAttr *attr = _defaultAttrs->get(i);
        if (igLightStateAttr::getClassMeta() == attr->getMeta()) {
            continue;
        }
        igAttrStackManager *manager = traversal->_attrStack;
        int handle;
        if (igLightStateAttr::getClassMeta() == attr->getMeta()) {
            handle = manager->getLightAttrHandle((igLightStateAttr *)attr);
        } else {
            handle = manager->getAttrHandle(attr);
        }
        igAttrStack *stack = ((igAttrStack **)traversal->_attrStack->_attrStacks->_data)[handle];
        igAttr **slot = _defaultAttrSlots->get(i);
        *slot = currentOf(stack);
    }
    int shaderCount = _environmentShader2List->_count;
    for (int i = 0; i < shaderCount; i++) {
        ((igEnvironmentMapShader2 **)_environmentShader2List->_data)[i]->update(traversal);
    }
    bones = lastPalette(traversal->_boneMatrixPaletteList);
    indexCount = _matrixIndices->_count;
    mvmCount = _mvmList->_count;
    slot = 0;
    if (bones == 0) {
        objects = traversal->_matrixObjectList;
        objects->_count = 0;
        igMatrixObjectPool *objectPool = traversal->_matrixObjectPool;
        int objectCount = _moCount;
        for (i = 0; i < objectCount; i++) {
            objects->append((igMatrixObject *)nextPooled(objectPool, (void *)igMatrixObject::_instantiateFromPool));
        }
        igModelViewMatrixAttr *mvm = (igModelViewMatrixAttr *)nextPooled(traversal->_matrixPool, (void *)igModelViewMatrixAttr::_instantiateFromPool);
        _currentMvms->append(mvm);
        igMatrix44f_Copy(mvm->_m.m, base->m);
        while (slot < indexCount && _matrixIndices->get(slot) == 0) {
            *_matrixSlots->get(slot++) = mvm;
        }
        for (i = 1; i < mvmCount; i++) {
            local = ((igModelViewMatrixAttr **)_mvmList->_data)[i];
            info = ((igCompiledTransform **)_xformInfoList->_data)[i];
            igModelViewMatrixAttr *mvm = (igModelViewMatrixAttr *)nextPooled(traversal->_matrixPool, (void *)igModelViewMatrixAttr::_instantiateFromPool);
            _currentMvms->append(mvm);
            igTransformSource *source = info->_source;
            if (source != 0) {
                source->getMatrix(local->_m, time);
            }
            if (info->_parentIdx >= 0) {
                multiplyInPlace(mvm->_m, local->_m, _currentMvms->get(info->_parentIdx)->_m);
            } else {
                igMatrix44f_Copy(mvm->_m.m, local->_m.m);
            }
            while (slot < indexCount && _matrixIndices->get(slot) == i) {
                *_matrixSlots->get(slot++) = mvm;
            }
            if (info->_invJoint != 0) {
                multiplyInPlace(*matrixOf(g_igMatrixObject_mMetaField, objects->get(info->_moIdx)), *info->_invJoint, mvm->_m);
            }
        }
        int count = _blendRecords->_count;
        for (i = 0; i < count; i++) {
            igBlendListRecord *record = ((igBlendListRecord **)_blendRecords->_data)[i];
            igBlendMatrixPaletteAttr *palette = record->_attr;
            igBlendMatricesAttr *blend = (igBlendMatricesAttr *)nextPooled(traversal->_blendMatricesAttrPool, (void *)igBlendMatricesAttr::_instantiateFromPool);
            setBlendMatrixCount(blend, palette->_currentMatrixCount);
            unsigned int j;
            int *index = (int *)palette->_matrixIndices;
            igMatrix44f *out = (igMatrix44f *)blend->_matrixCache;
            for (j = 0; j < palette->_currentMatrixCount; j++) {
                igMatrix44f_Copy(out->m, matrixOf(g_igMatrixObject_mMetaField, objects->get(*index++))->m);
                out++;
            }
            *(igAttr **)record->_fwdPtr = blend;
        }
        return 0;
    }
    for (i = 0; i < mvmCount; i++) {
        info = ((igCompiledTransform **)_xformInfoList->_data)[i];
        igModelViewMatrixAttr *mvm = (igModelViewMatrixAttr *)nextPooled(traversal->_matrixPool, (void *)igModelViewMatrixAttr::_instantiateFromPool);
        _currentMvms->append(mvm);
        if (info->_boneIndex <= 0) {
            igMatrix44f_Copy(mvm->_m.m, bones->m);
        } else {
            igMatrix44f_Multiply(mvm->_m.m, bones[info->_boneIndex].m, bones->m);
        }
        while (slot < indexCount && _matrixIndices->get(slot) == i) {
            *_matrixSlots->get(slot++) = mvm;
        }
    }
    int count = _blendRecords->_count;
    igMatrix44f *blends = lastPalette(traversal->_blendMatrixPaletteList);
    for (i = 0; i < count; i++) {
        igBlendListRecord *record = ((igBlendListRecord **)_blendRecords->_data)[i];
        igBlendMatrixPaletteAttr *palette = record->_attr;
        igBlendMatricesAttr *blend = (igBlendMatricesAttr *)nextPooled(traversal->_blendMatricesAttrPool, (void *)igBlendMatricesAttr::_instantiateFromPool);
        setBlendMatrixCount(blend, palette->_currentMatrixCount);
        unsigned int j;
        int *index = (int *)palette->_matrixIndices;
        igMatrix44f *out = (igMatrix44f *)blend->_matrixCache;
        for (j = 0; j < palette->_currentMatrixCount; j++) {
            igMatrix44f_Copy(out->m, blends[*index++].m);
            out++;
        }
        *(igAttr **)record->_fwdPtr = blend;
    }
    return 0;
}
}
}
