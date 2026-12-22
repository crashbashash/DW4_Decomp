bool g_compileKeepBound = true;

namespace Gap {
namespace Sg {

igMetaObject *igCompiledGraph::_Meta;

/* Appends a display list's attributes to the graph's, nested display lists expanded in place. */
void igCompiledGraph::appendDisplayList(igDisplayListAttr *displayList)
{
    int i;
    int count = displayList->_contents->getCount();
    for (i = 0; i < count; i++) {
        igAttr *attr = displayList->_contents->get(i);
        if (attr->isOfType(igDisplayListAttr::getClassMeta())) {
            appendDisplayList((igDisplayListAttr *)attr);
        } else {
            _compiledList->append(attr);
        }
    }
}

/* Keeps the attributes equal to the traversal's defaults out of the graph, or, in the other modes, records their
 * places and puts copies there, one for all the attributes that are alike. */
void igCompiledGraph::shareDefaultAttrs(igCompileTraversal *traversal)
{
    igAttrList *defaults = traversal->_attrStack->_attrDefaults;
    int i;
    if (_priorStateUsage == kNotUsed) {
        i = 0;
        while (i < _compiledList->getCount()) {
            if (defaults->find(_compiledList->get(i), 0) != -1) {
                _compiledList->remove(i);
            } else {
                i++;
            }
        }
        return;
    }
    i = _compiledList->getCount();
    if (_priorStateUsage == kUsed) {
        while (i != 0) {
            i--;
            if (defaults->find(_compiledList->get(i), 0) == -1) {
                break;
            }
            _compiledList->removeLast();
        }
    }
    int count = _compiledList->getCount();
    for (i = 0; i < count; i++) {
        igAttr *attr = _compiledList->get(i);
        if (defaults->find(attr, 0) != -1) {
            _destRestoreAttrPtr->append((igAttr **)_compiledList->getArray() + i);
            int shared = _dupDefaultAttrs->getCount();
            bool unique = true;
            if (igLightStateAttr::getClassMeta() != attr->getMeta()) {
                for (int j = 0; j < shared; j++) {
                    igAttr *other = _dupDefaultAttrs->get(j);
                    if (other->isAlikeShallow(attr)) {
                        _compiledList->set(i, other);
                        _restoreAttrs->append(other);
                        unique = false;
                        break;
                    }
                }
            }
            if (unique) {
                igAttr *copy = (igAttr *)attr->createCopy(kShallowCopy);
                _compiledList->set(i, copy);
                _restoreAttrs->append(copy);
                _dupDefaultAttrs->append(copy);
                copy->release();
            }
        }
    }
}

/* Records every place in the graph's attribute list that holds one of the traversal's model-view matrices,
 * with the matrix's index. */
void igCompiledGraph::recordMatrixSlots(igCompileTraversal *traversal)
{
    int i;
    int slot;
    int matrixCount = traversal->_mvmList->getCount();
    for (i = 0; i < matrixCount; i++) {
        igModelViewMatrixAttr *matrix = traversal->_mvmList->get(i);
        slot = _compiledList->find(matrix);
        while (slot != -1) {
            _srcMvmAttrIdx->append(i);
            _destMvmAttrPtr->append((igAttr **)_compiledList->getArray() + slot);
            slot = _compiledList->find(matrix, slot + 1);
        }
    }
}

/* Gives every blend-matrix list a palette of its own, its matrices replaced by their indices in the
 * traversal's matrix-object list, records the palettes, and puts the graph's copy of the matrix-optimization
 * state in place of the traversal's. */
int igCompiledGraph::buildBlendPalettes(igCompileTraversal *traversal)
{
    int count = _compiledList->getCount();
    for (int i = 0; i < count; i++) {
        igAttr *attr = _compiledList->get(i);
        if (attr->isOfType(igVertexBlendMatrixListAttr::getClassMeta())) {
            igBlendListRecord *record = igBlendListRecord::_instantiateFromPool(traversal->getMemoryPool());
            _bRecList->append(record);
            record->release();
            igBlendMatrixPaletteAttr *palette = igBlendMatrixPaletteAttr::_instantiateFromPool(traversal->getMemoryPool());
            record->_attr = palette;
            palette->release();
            record->_fwdPtr = (igAttr *)(_compiledList->getArray() + i);
            _compiledList->set(i, palette);
            unsigned int matrixCount = ((igVertexBlendMatrixListAttr *)attr)->getMatrixCount();
            setMatrixCount(palette, matrixCount);
            for (int j = 0; j < (int)matrixCount; j++) {
                int index = traversal->_moList->find(((igVertexBlendMatrixListAttr *)attr)->getMatrixPointer(j));
                /* one the list does not hold counts as the first */
                if (index == -1) {
                    index = 0;
                }
                palette->_matrixIndices[(unsigned int)j] = index;
            }
        } else if (attr->isOfType(igBlendMatrixPaletteAttr::getClassMeta())) {
            /* a palette already: only its place is recorded */
            igBlendListRecord *record = igBlendListRecord::_instantiateFromPool(traversal->getMemoryPool());
            _bRecList->append(record);
            record->release();
            record->_attr = (igBlendMatrixPaletteAttr *)attr;
            record->_fwdPtr = (igAttr *)(_compiledList->getArray() + i);
            _compiledList->set(i, attr);
        } else if (igMatrixOptStateAttr::getClassMeta() == attr->getMeta()) {
            _compiledList->set(i, _matOptStateAttr);
        }
    }
    return 0;
}

/* Compiles the graph's children for the visual context; the result is kept in _lastCompileResult. */
int igCompiledGraph::compile(igVisualContext *vc)
{
    igDisplayListAttr *output;
    if (_compiledList->getCount() > 0) {
        reset();
    }
    igCompileTraversal *traversal = igCompileTraversal::_instantiateFromPool(vc->getMemoryPool());
    traversal->setVisualContext(vc);
    _matOptStateAttr = (igMatrixOptStateAttr *)traversal->_matrixOptimization->createCopy(kShallowCopy);
    _matOptStateAttr->release();
    igMatrix44f viewMatrix;
    viewMatrix.makeIdentity();
    igGroup *group = igGroup::_instantiateFromPool(traversal->getMemoryPool());
    int count = getChildCount();
    if (count == 0) {
        group->release();
        traversal->release();
        return _lastCompileResult = kNothingToCompile;
    }
    for (int i = 0; i < count; i++) {
        group->appendChild(getChild(i));
    }
    traversal->setViewMatrix(&viewMatrix);
    traversal->apply(group);
    output = traversal->getOutput();
    group->release();
    if (traversal->_containsShader) {
        traversal->release();
        return _lastCompileResult = kShaderEncountered;
    }
    appendDisplayList(output);
    if (_compiledList->getCount() == 0) {
        traversal->release();
        return _lastCompileResult = kNoOutputGenerated;
    }
    int i;
    int listCount = traversal->_mvmList->getCount();
    for (i = 0; i < listCount; i++) {
        _mvmList->append(traversal->_mvmList->get(i));
    }
    listCount = traversal->_xformInfoList->getCount();
    for (i = 0; i < listCount; i++) {
        _xformInfoList->append(traversal->_xformInfoList->get(i));
    }
    _moCount = traversal->_moList->getCount();
    if (g_compileKeepBound && traversal->_bound != 0 && _bound == 0) {
        igAABox *box = igAABox::_instantiateFromPool(traversal->getMemoryPool());
        box->_min = traversal->_bound->_min;
        box->_max = traversal->_bound->_max;
        _bound = box;
        box->release();
    }
    listCount = traversal->_environmentShader2List->getCount();
    for (i = 0; i < listCount; i++) {
        _environmentShader2List->append(traversal->_environmentShader2List->get(i));
    }
    shareDefaultAttrs(traversal);
    recordMatrixSlots(traversal);
    int status = _lastCompileResult = buildBlendPalettes(traversal);
    if (status != kNone) {
        reset();
        _lastCompileResult = status;
        traversal->release();
        return status;
    }
    traversal->release();
    return 0;
}

static inline void multiplyInto(igMatrix44f &product, const igMatrix44f &a, const igMatrix44f &b)
{
    float *out = product.mat[0];
    const float *left = a.mat[0];
    const float *right = b.mat[0];
    MultiplyMatrices(out, left, right);
}

static inline int hasFree(const igObjectPool *pool) {
    const int count = pool->_count;
    return pool->_freeIndex < count;
}

static inline igObject *nextPooled(igObjectPool *pool, void *create) {
    if (!hasFree(pool)) {
        pool->grow((igObject *(*)(igMemoryPool *))create);
    }
    int index = pool->_freeIndex;
    pool->_freeIndex = index + 1;
    return ((igObject **)pool->_data)[index];
}

/* matching construct: these stand for the engine's own inlines (getTop, getTopOrDefault, allocate, get, getMatrix), and
 * update() reads the lists' arrays without their getters: with those 121 of its 929 words use other registers. */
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

static inline igMatrix44f *matrixOf(const igMetaField *field, igMatrixObject *object) { return (igMatrix44f *)((char *)object + field->_offset); }

static inline void setBlendMatrixCount(igBlendMatricesAttr *attr, unsigned int count)
{
    if (attr->_matrixCacheCapacity < count) {
        if (attr->_matrixCache != 0) {
            attr->free(attr->_matrixCache);
        }
        attr->_matrixCache = (igMatrix44f *)attr->mallocAligned(count * sizeof(igMatrix44f), 16);
        attr->_matrixCacheCapacity = count;
    }
    attr->_currentMatrixCount = count;
}

/* Brings the graph up to date with the traversal: compiles it when it has not been, stores the current
 * attributes in the slots that share them, and gives the graph fresh model-view and blend matrices, from the bone
 * palette when one is pushed and from the graph's own transforms otherwise. Returns the graph's status, 0 when it
 * can be drawn compiled.
 * matching construct: the locals on top, in the order of their stack slots and registers. */
int igCompiledGraph::update(igCommonTraversal *traversal)
{
    int mvmCount;
    igCompiledTransform *info;
    igMatrix44f *base;
    igModelViewMatrixAttr *local;
    int i;
    int slot;

    if (getStatus() != kNone) {
        return _lastCompileResult;
    }
    if (!isCompiled()) {
        int status = compile(traversal->_vc);
        if (status != 0) {
            return status;
        }
    }
    base = &((igModelViewMatrixAttr *)topFor(traversal->_attrStack, igModelViewMatrixAttr::getClassMeta()))->_m;
    long long time = traversal->getTimeAsLong();
    _instMvmAttrPtr->_count = 0;
    /* the attributes that come from outside: what is on top of each one's stack goes into its slot */
    int slotCount = _destRestoreAttrPtr->getCount();
    for (i = 0; i < slotCount; i++) {
        igAttr *attr = _restoreAttrs->get(i);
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
        igAttr **slot = _destRestoreAttrPtr->get(i);
        *slot = currentOf(stack);
    }
    int shaderCount = _environmentShader2List->getCount();
    for (int i = 0; i < shaderCount; i++) {
        ((igEnvironmentMapShader2 **)_environmentShader2List->_data)[i]->update(traversal);
    }
    igMatrix44f *bones = traversal->getCurrentBoneMatrixPalette();
    int indexCount = _srcMvmAttrIdx->getCount();
    mvmCount = _mvmList->getCount();
    slot = 0;
    if (bones == 0) {
        /* No bone palette: the matrices come from the graph's transforms. The first is the traversal's own. */
        igNonRefCountedMatrixObjectList *objects = traversal->_matrixObjectList;
        objects->_count = 0;
        igMatrixObjectPool *objectPool = traversal->_matrixObjectPool;
        int objectCount = _moCount;
        for (i = 0; i < objectCount; i++) {
            objects->append((igMatrixObject *)nextPooled(objectPool, (void *)igMatrixObject::_instantiateFromPool));
        }
        igModelViewMatrixAttr *mvm = (igModelViewMatrixAttr *)nextPooled(traversal->_matrixPool, (void *)igModelViewMatrixAttr::_instantiateFromPool);
        _instMvmAttrPtr->append(mvm);
        mvm->_m = *base;
        while (slot < indexCount && _srcMvmAttrIdx->get(slot) == 0) {
            *_destMvmAttrPtr->get(slot++) = mvm;
        }
        /* Each other one is its source's matrix at this time, times its parent's, which stands before it in the list. A
         * joint also gives the matrix for the vertices bound to it: back from its rest position, then this one. */
        for (i = 1; i < mvmCount; i++) {
            local = ((igModelViewMatrixAttr **)_mvmList->_data)[i];
            info = ((igCompiledTransform **)_xformInfoList->_data)[i];
            igModelViewMatrixAttr *mvm = (igModelViewMatrixAttr *)nextPooled(traversal->_matrixPool, (void *)igModelViewMatrixAttr::_instantiateFromPool);
            _instMvmAttrPtr->append(mvm);
            igTransformSource *source = info->_source;
            if (source != 0) {
                source->getMatrix(local->_m, time);
            }
            if (info->_parentIdx >= 0) {
                multiplyInto(mvm->_m, local->_m, _instMvmAttrPtr->get(info->_parentIdx)->_m);
            } else {
                mvm->_m = local->_m;
            }
            while (slot < indexCount && _srcMvmAttrIdx->get(slot) == i) {
                *_destMvmAttrPtr->get(slot++) = mvm;
            }
            if (info->_invJoint != 0) {
                multiplyInto(*matrixOf(g_igMatrixObject_mMetaField, objects->get(info->_moIdx)), *info->_invJoint, mvm->_m);
            }
        }
        /* the joints' matrices, gathered for each palette of the vertex blending */
        int count = _bRecList->getCount();
        for (i = 0; i < count; i++) {
            igBlendListRecord *record = ((igBlendListRecord **)_bRecList->_data)[i];
            igBlendMatrixPaletteAttr *palette = record->_attr;
            igBlendMatricesAttr *blend = (igBlendMatricesAttr *)nextPooled(traversal->_blendMatricesAttrPool, (void *)igBlendMatricesAttr::_instantiateFromPool);
            setBlendMatrixCount(blend, palette->_currentMatrixCount);
            unsigned int j;
            int *index = palette->_matrixIndices;
            igMatrix44f *out = blend->_matrixCache;
            for (j = 0; j < palette->_currentMatrixCount; j++) {
                *out = *matrixOf(g_igMatrixObject_mMetaField, objects->get(*index++));
                out++;
            }
            *(igAttr **)record->_fwdPtr = blend;
        }
        return 0;
    }
    /* A bone palette: the matrices are its entries, all but the first relative to the first; the vertex blending
     * takes the traversal's own blend palette. */
    for (i = 0; i < mvmCount; i++) {
        info = ((igCompiledTransform **)_xformInfoList->_data)[i];
        igModelViewMatrixAttr *mvm = (igModelViewMatrixAttr *)nextPooled(traversal->_matrixPool, (void *)igModelViewMatrixAttr::_instantiateFromPool);
        _instMvmAttrPtr->append(mvm);
        if (info->_boneIndex <= 0) {
            mvm->_m = *bones;
        } else {
            mvm->_m.multiply(bones[info->_boneIndex], *bones);
        }
        while (slot < indexCount && _srcMvmAttrIdx->get(slot) == i) {
            *_destMvmAttrPtr->get(slot++) = mvm;
        }
    }
    int count = _bRecList->getCount();
    igMatrix44f *blends = traversal->getCurrentBlendMatrixPalette();
    for (i = 0; i < count; i++) {
        igBlendListRecord *record = ((igBlendListRecord **)_bRecList->_data)[i];
        igBlendMatrixPaletteAttr *palette = record->_attr;
        igBlendMatricesAttr *blend = (igBlendMatricesAttr *)nextPooled(traversal->_blendMatricesAttrPool, (void *)igBlendMatricesAttr::_instantiateFromPool);
        setBlendMatrixCount(blend, palette->_currentMatrixCount);
        unsigned int j;
        int *index = palette->_matrixIndices;
        igMatrix44f *out = blend->_matrixCache;
        for (j = 0; j < palette->_currentMatrixCount; j++) {
            *out = blends[*index++];
            out++;
        }
        *(igAttr **)record->_fwdPtr = blend;
    }
    return 0;
}
}
}
