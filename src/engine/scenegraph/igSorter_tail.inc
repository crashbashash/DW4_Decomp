namespace Gap {
namespace Sg {

/* Writes a list of packages, in the order of its indices, to a display list with the redundant state left out: an
 * attribute goes out only when it differs from the last one written for its stack, and a stack the previous package set
 * and this one does not goes back to its default. A compound package stands for its members, taken one a pass while the
 * index stays on it. The geometry attributes follow the state. */
void igSorter::sequentialStateReduce(igRenderPackageList *plist, igIntList *plistIndices, igDisplayListAttr *result, igAttrStackManager *amgr) {
    int memberIndex = 0;
    const int packageCount = plist->getCount();
    igNonRefCountedAttrList *lastStateAttrs = 0;
    igAttrStack **stacks = amgr->getStacksArray();
    int inCompound = 0;
    for (int i = 0; i < packageCount; i++) {
        igRenderPackage *package = plist->get(plistIndices->get(i));
        igRenderPackageList *members = package->_theMass;
        const int memberCount = members->getCount();
        if (!inCompound && memberCount != 0) {
            memberIndex = 0;
            inCompound = 1;
        }
        if (inCompound) {
            package = members->get(memberIndex++);
            if (memberIndex >= memberCount) {
                inCompound = 0;
            } else {
                i--;
            }
        }
        igNonRefCountedAttrList *stateAttrs = (igNonRefCountedAttrList *)package->_cachedStateAttrs;
        if (stateAttrs != lastStateAttrs) {
            lastStateAttrs = stateAttrs;
            int attrCount = stateAttrs->getCount();
            int resultCount = result->getCount();
            const int previousCount = _prevList->getCount();
            result->setCount(resultCount + attrCount + previousCount);
            igAttr **resultData = (igAttr **)result->_contents->getArray();
            _curList->setCount(attrCount);
            /* matching construct: v.py — the handles set before the const attribute array give the two their spill slots */
            int *handles = (int *)_curList->getArray();
            igAttr *const *const attrs = stateAttrs->getArray();
            for (int j = 0; j < attrCount; j++) {
                igAttr *attr = attrs[j];
                int handle;
                if (Gap::Attrs::igLightStateAttr::getClassMeta() == attr->getMeta()) {
                    igLightStateAttr *lightState = (igLightStateAttr *)attr;
                    igLightAttr *light = lightState->getLight();
                    const int place = amgr->_lightAttrAddrs->sortedFind(light);
                    const int offset = amgr->_lightAttrStackAddrs->get(place);
                    handle = amgr->getAttrHandle(lightState, offset);
                } else {
                    handle = amgr->getAttrHandle(attr);
                }
                handles[j] = handle;
                igAttrStack *stack = stacks[handle];
                stack->_cachedRenderPackage = (int)package;
                if (attr != (igAttr *)stack->_lastIncrementalFlushedAttr) {
                    stack->_lastIncrementalFlushedAttr = (int)attr;
                    resultData[resultCount++] = attr;
                }
            }
            const int *previous = _prevList->getArray();
            for (int k = 0; k < previousCount; k++) {
                igAttrStack *stack = stacks[previous[k]];
                if ((igRenderPackage *)stack->_cachedRenderPackage != package) {
                    igAttr *defaultAttr = stack->_default;
                    if (defaultAttr != (igAttr *)stack->_lastIncrementalFlushedAttr) {
                        stack->_lastIncrementalFlushedAttr = (int)defaultAttr;
                        resultData[resultCount++] = defaultAttr;
                    }
                }
            }
            result->setCount(resultCount);
            igSmartPointer<igIntList> previousList(_prevList);
            _prevList = _curList;
            _curList = previousList;
            _curList->removeAll();
        }
        igNonRefCountedAttrList *geomAttrs = package->_geomAttrs;
        switch (geomAttrs->getCount()) {
        case 1:
            result->append(geomAttrs->get(0));
            break;
        case 2:
            result->append(geomAttrs->get(0));
            result->append(geomAttrs->get(1));
            break;
        default:
            result->append(geomAttrs->getArray(), geomAttrs->getCount());
            break;
        }
    }
}
}
}

/* The key the opaque packages are ordered by: the cached top texture-bind attribute of the package at `index`. */
static inline const unsigned int &packageSortKey(const int &index) {
    return *(const unsigned int *)&((Gap::Sg::igRenderPackageList *)DAT_005629f8[0])->get(index)->_sortingCache;
}

static inline const unsigned int &opaqueSortKey(Gap::Sg::igSorter *sorter, int position) {
    return packageSortKey(sorter->_opaquePackageIndices->get(position));
}

/* Median-of-three quicksort of the opaque package indices between two positions, the kit's igTDataList quicksort with
 * the packages' sort keys as the values. */
void igSorter_InternalQuickSortCompareCachedValue(Gap::Sg::igSorter *sorter, int left, int right) {
    for (;;) {
        int j = right;
        int i = left;
        int middle = (left + right) / 2;
        /* matching construct: variant sweep — the first test held as a bool; retail computes the value of this compare
         * only (sltu, xori) and branches directly on the others */
        bool inOrder = !(opaqueSortKey(sorter, left) > opaqueSortKey(sorter, middle));
        if (!inOrder) {
            sorter->_opaquePackageIndices->swap(left, middle);
        }
        if (opaqueSortKey(sorter, right) < opaqueSortKey(sorter, middle)) {
            sorter->_opaquePackageIndices->swap(right, middle);
        }
        if (opaqueSortKey(sorter, left) > opaqueSortKey(sorter, middle)) {
            sorter->_opaquePackageIndices->swap(left, middle);
        }

        unsigned int pivot = opaqueSortKey(sorter, middle);
        while (pivot < opaqueSortKey(sorter, --j)) {
        }
        while (pivot > opaqueSortKey(sorter, ++i)) {
        }
        while (i < j) {
            sorter->_opaquePackageIndices->swap(i, j);
            while (pivot < opaqueSortKey(sorter, --j)) {
            }
            while (pivot > opaqueSortKey(sorter, ++i)) {
            }
        }

        if (left < j - 1) {
            igSorter_InternalQuickSortCompareCachedValue(sorter, left, j);
        } else if (left == j - 1 && opaqueSortKey(sorter, j) < opaqueSortKey(sorter, left)) {
            sorter->_opaquePackageIndices->swap(left, j);
        }
        if (j < right - 2) {
            left = j + 1;
            continue;
        }
        if (j == right - 2 && opaqueSortKey(sorter, right) < opaqueSortKey(sorter, j + 1)) {
            sorter->_opaquePackageIndices->swap(j + 1, right);
        }
        return;
    }
}

/* Orders the opaque package indices by their packages' sort keys. */
void igSorter_QuickSortCompareCachedValue(igSorter *arg0) {
    Gap::Sg::igSorter *sorter = (Gap::Sg::igSorter *)arg0;
    int count = sorter->_opaquePackageIndices->getCount();
    if (count > 2) {
        igSorter_InternalQuickSortCompareCachedValue(sorter, 0, count - 1);
    } else if (count == 2) {
        if (opaqueSortKey(sorter, 1) < opaqueSortKey(sorter, 0)) {
            sorter->_opaquePackageIndices->swap(0, 1);
        }
    }
}

void igSorter_BubbleSortCompareCachedValue(SorterOpaqueView *o) {
    int c;
    unsigned int prev;
    int start;
    unsigned int key;
    int j;
    int i;
    int *p;
    int n;
    SorterIndexListView *l;
    n = o->_opaquePackageIndices->_count;
    start = 1;
    if (n < 2) { return; }
    while (start > 0) {
        j = start - 1;
        prev = ((SorterPackageListView *)DAT_005629f8[0])->_data[o->_opaquePackageIndices->_data[j]]->key;
        i = start;
        start = 0;
        for (; i < n; i++) {
            l = o->_opaquePackageIndices;
            p = &l->_data[i];
            key = ((SorterPackageListView *)DAT_005629f8[0])->_data[*p]->key;
            if (key < prev) {
                c = l->_count;
                if (c != 0 && i >= 0 && c > i) {
                    j = i - 1;
                    if (j >= 0 && c > j) {
                        const int *value = p;
                        int t = *value;
                        *p = p[-1];
                        p[-1] = t;
                    }
                }
                prev = key;
                if (start == 0) {
                    start = (i > 1) ? i - 1 : 1;
                }
            }
            prev = key;
        }
    }
}

namespace Gap {
namespace Sg {

void igSorter::userConstruct(int flag) {
    if (flag == 0) {
        FUN_001db500((A_1db500 *)this);
        _depthWriteDisable->setState(false);
        _cullFaceFront->setMode(IG_GFX_CULL_FACE_MODE_FRONT);
        _cullFaceFront->setState(true);
        _cullFaceBack->setMode(IG_GFX_CULL_FACE_MODE_BACK);
        _cullFaceBack->setState(true);
        _emptyRenderPackage->_cachedStateAttrs = (int)_emptyRenderPackage->_stateAttrs.get();
        _emptyRenderPackageList->append(_emptyRenderPackage);
        _emptyRenderPackageIndices->setCount(1);
        _emptyRenderPackageIndices->set(0, DAT_0048dae8[0]);
    }
}

/* Closes the frame's sorting: each package list is sorted as the mode asks and reduced into its own display list, and
 * the frame's display list takes the opaque, transparent, last state, clear and first lists. Transparent geometry drawn
 * front and back is given twice, once with each face culled. */
igDisplayListAttr *igSorter::getOutput(igAttrStackManager *amgr) {
    if (_outputCreated) {
        return _dlist;
    }
    _outputCreated = true;
    igSorter_CloseDisplayList(this, (int)amgr);
    const int opaqueCount = _opaquePackages->getCount();
    if ((_mode & SORT_OPAQUE) != 0 || opaqueCount != 0) {
        bool sameCount = true;
        if (opaqueCount != _opaquePackageIndices->getCount()) {
            sameCount = false;
            _opaquePackageIndices->setCount(opaqueCount);
            for (int i = 0; i < opaqueCount; i++) {
                _opaquePackageIndices->set(i, i);
            }
        }
        DAT_005629f8[0] = _opaquePackages;
        if (_mode & SORT_OPAQUE_TEXTURE) {
            if (!sameCount) {
                igSorter_QuickSortCompareCachedValue((::igSorter *)this);
            } else {
                igSorter_BubbleSortCompareCachedValue((SorterOpaqueView *)this);
            }
        } else if (_mode & SORT_OPAQUE_DISTANCE_FTB) {
            qsort(_opaquePackageIndices->_data, _opaquePackageIndices->getCount(), sizeof(int), igSorter_ComparePackageDistance);
        } else if (_mode & SORT_OPAQUE_TEXTURE_DISTANCE_FTB) {
            qsort(_opaquePackageIndices->_data, _opaquePackageIndices->getCount(), sizeof(int), igSorter_ComparePackageTextureDistance);
        }
        sequentialStateReduce(_opaquePackages, _opaquePackageIndices, _opaqueAttrs, amgr);
        _dlist->append(_opaqueAttrs);
    }
    int count = _transpPackages->getCount();
    if ((_mode & (SORT_TRANSPARENT | SORT_TRANSPARENT_DISTANCE)) != 0 || count != 0) {
        _transpPackageIndices->setCount(count);
        for (int i = 0; i < count; i++) {
            _transpPackageIndices->set(i, i);
        }
        DAT_005629f8[0] = _transpPackages;
        if (_mode & SORT_TRANSPARENT_DISTANCE) {
            qsort(_transpPackageIndices->_data, _transpPackageIndices->getCount(), sizeof(int), igSorter_ComparePackageDistance);
        } else if (_mode & SORT_TRANSPARENT_TEXTURE) {
            qsort(_transpPackageIndices->_data, _transpPackageIndices->getCount(), sizeof(int), igSorter_ComparePackageTexture);
        }
        bool noDepthWrite = false;
        switch (_transparencyDrawMode) {
        case TRANSPARENCY_DRAW_DEFAULT:
            sequentialStateReduce(_transpPackages, _transpPackageIndices, _transpAttrs, amgr);
            break;
        case TRANSPARENCY_DRAW_NO_DEPTH_WRITE:
            _transpAttrs->append(_depthWriteDisable);
            sequentialStateReduce(_transpPackages, _transpPackageIndices, _transpAttrs, amgr);
            _transpAttrs->append(amgr->getDefaultAttr(Gap::Attrs::igDepthWriteStateAttr::getClassMeta()));
            break;
        case TRANSPARENCY_DRAW_SEPARATE_FRONT_AND_BACK_NO_DEPTH_WRITE:
            noDepthWrite = true;
            /* fall through */
        case TRANSPARENCY_DRAW_SEPARATE_FRONT_AND_BACK: {
            if (noDepthWrite) {
                _transpAttrs->append(_depthWriteDisable);
            }
            sequentialStateReduce(_transpPackages, _transpPackageIndices, _transpAttrs, amgr);
            if (noDepthWrite) {
                _transpAttrs->append(amgr->getDefaultAttr(Gap::Attrs::igDepthWriteStateAttr::getClassMeta()));
            }
            igMetaObject *cullFaceMeta = Gap::Attrs::igCullFaceAttr::getClassTypeSafe();
            igAttr *lastCullFace = 0;
            _tmpAttrs->removeAll();
            for (int i = 0; i < _transpAttrs->getCount(); i++) {
                igAttr *attr = _transpAttrs->get(i);
                if (attr->getMeta() == cullFaceMeta) {
                    lastCullFace = attr;
                    _tmpAttrs->append(attr);
                } else if (attr->isOfType(Gap::Attrs::igGeometrySetAttr::getClassTypeSafe()) || attr->isOfType(Gap::Attrs::igGeometryAttr::getClassTypeSafe())) {
                    _tmpAttrs->append(_cullFaceFront);
                    _tmpAttrs->append(attr);
                    _tmpAttrs->append(_cullFaceBack);
                    _tmpAttrs->append(attr);
                    if (lastCullFace != 0) {
                        _tmpAttrs->append(lastCullFace);
                    } else {
                        _tmpAttrs->append(amgr->getDefaultAttr(cullFaceMeta));
                    }
                } else {
                    _tmpAttrs->append(attr);
                }
            }
            _transpAttrs->setCount(_tmpAttrs->getCount());
            for (int i = 0; i < _tmpAttrs->getCount(); i++) {
                _transpAttrs->set(i, _tmpAttrs->get(i));
            }
            break;
        }
        }
        _dlist->append(_transpAttrs);
    }
    sequentialStateReduce(_emptyRenderPackageList, _emptyRenderPackageIndices, _lastEmptyRenderPackageAttrs, amgr);
    _dlist->append(_lastEmptyRenderPackageAttrs);
    _dlist->append(amgr->getDefaultAttr(Gap::Attrs::igClearAttr::getClassMeta()));
    const int firstCount = _firstPackages->getCount();
    _firstPackageIndices->setCount(firstCount);
    for (int i = 0; i < firstCount; i++) {
        _firstPackageIndices->set(i, i);
    }
    sequentialStateReduce(_firstPackages, _firstPackageIndices, _firstAttrs, amgr);
    sequentialStateReduce(_emptyRenderPackageList, _emptyRenderPackageIndices, _firstEmptyRenderPackageAttrs, amgr);
    _firstAttrs->append(_firstEmptyRenderPackageAttrs);
    return _dlist;
}
}
}

void FUN_001db500(A_1db500 *arg0) {
    int temp_s0;
    int temp_s0_2;
    int temp_s2_2;
    int temp_s3;
    L_1db500 *temp_s1;
    L_1db500 *temp_s2;

    temp_s0 = arg0->f36;
    temp_s2 = arg0->f8->f12;
    temp_s3 = temp_s2->count;
    if (temp_s3 < temp_s2->cap) {
        temp_s2->count = count_of_1db500(temp_s2) + 1;
    } else {
        ((Gap::Core::igDataList *)temp_s2)->resizeAndSetCount(temp_s3 + 1, 4);
    }
    temp_s2->data[temp_s3] = temp_s0;
    temp_s0_2 = arg0->f40;
    temp_s1 = arg0->f8->f12;
    temp_s2_2 = temp_s1->count;
    if (temp_s2_2 < temp_s1->cap) {
        temp_s1->count = count_of_1db500(temp_s1) + 1;
    } else {
        ((Gap::Core::igDataList *)temp_s1)->resizeAndSetCount(temp_s2_2 + 1, 4);
    }
    temp_s1->data[temp_s2_2] = temp_s0_2;
}

namespace Gap {
namespace Sg {

void igSorter::reset() {
    int i;
    if (_isCompoundPackageOpen) {
        _isCompoundPackageOpen = false;
    }
    _outputCreated = false;
    _firstPackages->_count = 0;
    _transpPackages->_count = 0;
    _opaquePackages->_count = 0;
    for (i = 0; i < _renderPackagePool->_count; i++) {
        ((igRenderPackage *)_renderPackagePool->get(i))->_theMass->setCount(0);
    }
    _renderPackagePool->_freeIndex = 0;
    _firstAttrs->reset();
    _transpAttrs->reset();
    _opaqueAttrs->reset();
    _lastEmptyRenderPackageAttrs->reset();
    _firstEmptyRenderPackageAttrs->reset();
    _lightAttrs->reset();
    _dlist->reset();
    FUN_001db500((A_1db500 *)this);
    _curList->_count = 0;
    _prevList->_count = 0;
    _cachedPackage = 0;
}
}
}

extern "C" void FUN_00190200(void *bound, float *center);
extern "C" void igSorter_FillRenderPackage(igRenderPackage *package, igGeometry *geometry, igAttrStackManager *manager);
typedef igTDataList<igAttr *> AttrPointerList;
static inline igAttrStack *attrStackOf(igAttrStackManager *manager, igMetaObject *meta) {
    return ((igAttrStack **)((igAttrStackList *)manager->_attrStacks)->_data)[((int *)manager->_attrStackIndexTable)[meta->_id]];
}

static inline igAttr *currentAttr(igAttrStack *stack) {
    if (stack->_cachedOverride >= 0) return ((igAttr **)stack->_data)[stack->_cachedOverride];
    if (stack->_count != 0) return ((igAttr **)stack->_data)[(unsigned int)(stack->_count - 1)];
    return (igAttr *)stack->_default;
}

static inline igAttr *lastAttr(igAttrStack *stack) {
    int count = stack->_count;
    if (count == 0) return 0;
    return ((igAttr **)stack->_data)[(unsigned int)(count - 1)];
}

static inline igRenderPackage *nextPackage(igRenderPackagePool *pool) {
    int index;
    if (pool->_freeIndex >= pool->_count) {
        igObjectPool_Grow((igObjectPool *)pool, (igObject *(*)(int))&Gap::Sg::igRenderPackage::_instantiateFromPool);
    }
    index = pool->_freeIndex;
    pool->_freeIndex = index + 1;
    return ((igRenderPackage **)pool->_data)[index];
}

/* Sorts a geometry into the render packages: straight into the display list when nothing needs sorting, else into
 * the cached package or a new one, with its view distance when packages are sorted by depth.
 * A geometry flagged 0xC appends its set attribute (which takes the geometry's attribute list on first use), any
 * other its attributes: one or two singly, more through append4.
 * matching construct: saved-register colours of the appends (simplify order follows the allocator ids, K = 25).
 * Each append is the kit's igTDataList<T>::append(const T &) written out. In the three
 * geometry appends `attributes`, `firstCount` (the count of the first of the two-attribute appends, the one count
 * that is live beside `attributes`) and `retained` are declared ahead of `list`, which is declared at its
 * assignment: their ids fall below the list's, they are pushed before it and it before the appended values, so
 * the values colour s0, the list s1 and the counts s2 as in retail. With the list declared first, one count
 * variable for all four appends, or the list as an inline's parameter, the list is pushed last and takes s0. */
void FUN_001db720(igSorter *sorter, igGeometry *geometry, igAttrStackManager *manager) {
    bool transparent;
    bool sortByDistance;
    igRenderPackage *package;
    if (geometry == 0) {
        igSorter_CloseDisplayList(sorter, (int)manager);
        return;
    }
    if (manager == 0) {
        return;
    }
    transparent = false;
    if (sorter->_mode & 0xD) {
        static igMetaObject *blendMeta = Gap::Attrs::igBlendStateAttr::getClassTypeSafe();
        if (((igBlendStateAttr *)currentAttr(attrStackOf(manager, blendMeta)))->_enabled == 1) {
            transparent = true;
        }
    }
    if (sorter->_forceNoSeparate) {
        transparent = true;
    }
    if (!(sorter->_mode & 0x72) && !sorter->_isCompoundPackageOpen && !transparent) {
        AttrPointerList *attributes;
        int firstCount;
        igObject *retained;
        ((Gap::Sg::igAttrStackManager *)manager)->flushUpdateAttrsNoReset((Gap::Attrs::igNonRefCountedAttrList *)((igDisplayListAttr *)sorter->_dlist)->_contents);
        AttrPointerList *list = (AttrPointerList *)((igDisplayListAttr *)sorter->_dlist)->_contents;
        if (geometry->_flags & 0xC) {
            igGeometrySetAttr *set = *(igGeometrySetAttr **)((char *)geometry + ((igMetaField *)DAT_00562768[0])->_offset);
            if (set->_geometryAttrList == 0) {
                retained = (igObject *)geometry->_attributes;
                if (retained != 0) {
                    retained->_refCount = retained->_refCount + 1;
                }
                igObject::release((igObject *)set->_geometryAttrList);
                set->_geometryAttrList = (int)retained;
            }
            {
                int count;
                igAttr *item = (igAttr *)set;
                count = list->getCount();
                if (count < list->_capacity) {
                    list->_count++;
                } else {
                    ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, sizeof(igAttr *));
                }
                list->_data[count] = item;
            }
        } else {
            attributes = (AttrPointerList *)geometry->_attributes;
            switch (attributes->_count) {
            case 1:
                {
                    int count;
                    igAttr *item = attributes->_data[0];
                    count = list->getCount();
                    if (count < list->_capacity) {
                        list->_count++;
                    } else {
                        ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, sizeof(igAttr *));
                    }
                    list->_data[count] = item;
                }
                break;
            case 2:
                {
                    igAttr *item = attributes->_data[0];
                    firstCount = list->getCount();
                    if (firstCount < list->_capacity) {
                        list->_count++;
                    } else {
                        ((Gap::Core::igDataList *)list)->resizeAndSetCount(firstCount + 1, sizeof(igAttr *));
                    }
                    list->_data[firstCount] = item;
                }
                {
                    int count;
                    igAttr *item = attributes->_data[1];
                    count = list->getCount();
                    if (count < list->_capacity) {
                        list->_count++;
                    } else {
                        ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, sizeof(igAttr *));
                    }
                    list->_data[count] = item;
                }
                break;
            default:
                List_AppendWords((igDataList *)list, attributes->_count, (const int *)attributes->_data);
                break;
            }
        }
        return;
    }
    sortByDistance = (sorter->_mode & 0x50) > 0 || ((sorter->_mode & 4) > 0 && transparent);
    package = 0;
    if (!manager->_stackChanged && sorter->_cachedPackage != 0) {
        igRenderPackage *cached = (igRenderPackage *)sorter->_cachedPackage;
        if (!sortByDistance) {
            AttrPointerList *attributes;
            int firstCount;
            igObject *retained;
            AttrPointerList *list = (AttrPointerList *)cached->_geomAttrs;
            if (geometry->_flags & 0xC) {
                igGeometrySetAttr *set = *(igGeometrySetAttr **)((char *)geometry + ((igMetaField *)DAT_00562768[0])->_offset);
                if (set->_geometryAttrList == 0) {
                    retained = (igObject *)geometry->_attributes;
                    if (retained != 0) {
                        retained->_refCount = retained->_refCount + 1;
                    }
                    igObject::release((igObject *)set->_geometryAttrList);
                    set->_geometryAttrList = (int)retained;
                }
                {
                    int count;
                    igAttr *item = (igAttr *)set;
                    count = list->getCount();
                    if (count < list->_capacity) {
                        list->_count++;
                    } else {
                        ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, sizeof(igAttr *));
                    }
                    list->_data[count] = item;
                }
            } else {
                attributes = (AttrPointerList *)geometry->_attributes;
                switch (attributes->_count) {
                case 1:
                    {
                        int count;
                        igAttr *item = attributes->_data[0];
                        count = list->getCount();
                        if (count < list->_capacity) {
                            list->_count++;
                        } else {
                            ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, sizeof(igAttr *));
                        }
                        list->_data[count] = item;
                    }
                    break;
                case 2:
                    {
                        igAttr *item = attributes->_data[0];
                        firstCount = list->getCount();
                        if (firstCount < list->_capacity) {
                            list->_count++;
                        } else {
                            ((Gap::Core::igDataList *)list)->resizeAndSetCount(firstCount + 1, sizeof(igAttr *));
                        }
                        list->_data[firstCount] = item;
                    }
                    {
                        int count;
                        igAttr *item = attributes->_data[1];
                        count = list->getCount();
                        if (count < list->_capacity) {
                            list->_count++;
                        } else {
                            ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, sizeof(igAttr *));
                        }
                        list->_data[count] = item;
                    }
                    break;
                default:
                    List_AppendWords((igDataList *)list, attributes->_count, (const int *)attributes->_data);
                    break;
                }
            }
            return;
        }
        package = nextPackage((igRenderPackagePool *)sorter->_renderPackagePool);
        package->_cachedStateAttrs = package->_stateAttrs;
        ((AttrPointerList *)package->_geomAttrs)->_count = 0;
        AttrPointerList *attributes;
        int firstCount;
        igObject *retained;
        AttrPointerList *list = (AttrPointerList *)package->_geomAttrs;
        if (geometry->_flags & 0xC) {
            igGeometrySetAttr *set = *(igGeometrySetAttr **)((char *)geometry + ((igMetaField *)DAT_00562768[0])->_offset);
            if (set->_geometryAttrList == 0) {
                retained = (igObject *)geometry->_attributes;
                if (retained != 0) {
                    retained->_refCount = retained->_refCount + 1;
                }
                igObject::release((igObject *)set->_geometryAttrList);
                set->_geometryAttrList = (int)retained;
            }
            {
                int count;
                igAttr *item = (igAttr *)set;
                count = list->getCount();
                if (count < list->_capacity) {
                    list->_count++;
                } else {
                    ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, sizeof(igAttr *));
                }
                list->_data[count] = item;
            }
        } else {
            attributes = (AttrPointerList *)geometry->_attributes;
            switch (attributes->_count) {
            case 1:
                {
                    int count;
                    igAttr *item = attributes->_data[0];
                    count = list->getCount();
                    if (count < list->_capacity) {
                        list->_count++;
                    } else {
                        ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, sizeof(igAttr *));
                    }
                    list->_data[count] = item;
                }
                break;
            case 2:
                {
                    igAttr *item = attributes->_data[0];
                    firstCount = list->getCount();
                    if (firstCount < list->_capacity) {
                        list->_count++;
                    } else {
                        ((Gap::Core::igDataList *)list)->resizeAndSetCount(firstCount + 1, sizeof(igAttr *));
                    }
                    list->_data[firstCount] = item;
                }
                {
                    int count;
                    igAttr *item = attributes->_data[1];
                    count = list->getCount();
                    if (count < list->_capacity) {
                        list->_count++;
                    } else {
                        ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, sizeof(igAttr *));
                    }
                    list->_data[count] = item;
                }
                break;
            default:
                List_AppendWords((igDataList *)list, attributes->_count, (const int *)attributes->_data);
                break;
            }
        }
        package->_cachedStateAttrs = ((igRenderPackage *)sorter->_cachedPackage)->_cachedStateAttrs;
        package->_sortingCache = ((igRenderPackage *)sorter->_cachedPackage)->_sortingCache;
    }
    if (package == 0) {
        package = nextPackage((igRenderPackagePool *)sorter->_renderPackagePool);
        package->_cachedStateAttrs = package->_stateAttrs;
        igSorter_FillRenderPackage(package, geometry, manager);
    }
    sorter->_cachedPackage = (int)package;
    if (sortByDistance) {
        void *bound = (void *)geometry->_bound;
        igModelViewMatrixAttr *modelView;
        igVec3f center;
        igVec3f view;
        static igMetaObject *modelViewMeta = Gap::Attrs::igModelViewMatrixAttr::getClassTypeSafe();
        modelView = (igModelViewMatrixAttr *)lastAttr(attrStackOf(manager, modelViewMeta));
        if (bound != 0) {
            FUN_00190200(bound, center.vec);
        } else {
            center = g_vec3Zero;
        }
        if (modelView != 0) {
            Vec3f_TransformProjective(view.vec, center.vec, modelView->_m);
        } else {
            view = center;
        }
        if (sorter->_useZSort) {
            package->_distance = view[2] * view[2];
        } else {
            package->_distance = view.length2();
        }
    }
    if (sorter->_isCompoundPackageOpen) {
        int count;
        RenderPackagePointerList *packages = (RenderPackagePointerList *)((igRenderPackage *)sorter->_compoundPackage)->_theMass;
        igRenderPackage *item = package;
        count = packages->getCount();
        if (count < packages->_capacity) {
            packages->_count++;
        } else {
            ((Gap::Core::igDataList *)packages)->resizeAndSetCount(count + 1, sizeof(igRenderPackage *));
        }
        packages->_data[count] = item;
    } else if (transparent) {
        int count;
        RenderPackagePointerList *packages = (RenderPackagePointerList *)sorter->_transpPackages;
        igRenderPackage *item = package;
        count = packages->getCount();
        if (count < packages->_capacity) {
            packages->_count++;
        } else {
            ((Gap::Core::igDataList *)packages)->resizeAndSetCount(count + 1, sizeof(igRenderPackage *));
        }
        packages->_data[count] = item;
    } else {
        int count;
        RenderPackagePointerList *packages = (RenderPackagePointerList *)sorter->_opaquePackages;
        igRenderPackage *item = package;
        count = packages->getCount();
        if (count < packages->_capacity) {
            packages->_count++;
        } else {
            ((Gap::Core::igDataList *)packages)->resizeAndSetCount(count + 1, sizeof(igRenderPackage *));
        }
        packages->_data[count] = item;
    }
}

/* Fills a fresh render package for {geometry}: the current texture bind as its sorting key, the current state
 * attributes, then the geometry's attributes, written as FUN_001db720 writes them for a reused package (the same
 * appends, with `attributes`, `firstCount` and `retained` declared ahead of `list`). */
void igSorter_FillRenderPackage(igRenderPackage *package, igGeometry *geometry, igAttrStackManager *manager) {
    static igMetaObject *textureBindMeta = Gap::Attrs::igTextureBindAttr::getClassTypeSafe();
    package->_sortingCache = (int)lastAttr(attrStackOf(manager, textureBindMeta));
    FUN_001b0450(manager, (igNonRefCountedAttrList *)package->_stateAttrs);
    ((AttrPointerList *)package->_geomAttrs)->_count = 0;
    AttrPointerList *attributes;
    int firstCount;
    igObject *retained;
    AttrPointerList *list = (AttrPointerList *)package->_geomAttrs;
    if (geometry->_flags & 0xC) {
        igGeometrySetAttr *set = *(igGeometrySetAttr **)((char *)geometry + ((igMetaField *)DAT_00562768[0])->_offset);
        if (set->_geometryAttrList == 0) {
            retained = (igObject *)geometry->_attributes;
            if (retained != 0) {
                retained->_refCount = retained->_refCount + 1;
            }
            igObject::release((igObject *)set->_geometryAttrList);
            set->_geometryAttrList = (int)retained;
        }
        {
            int count;
            igAttr *item = (igAttr *)set;
            count = list->getCount();
            if (count < list->_capacity) {
                list->_count++;
            } else {
                ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, sizeof(igAttr *));
            }
            list->_data[count] = item;
        }
    } else {
        attributes = (AttrPointerList *)geometry->_attributes;
        switch (attributes->_count) {
        case 1:
            {
                int count;
                igAttr *item = attributes->_data[0];
                count = list->getCount();
                if (count < list->_capacity) {
                    list->_count++;
                } else {
                    ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, sizeof(igAttr *));
                }
                list->_data[count] = item;
            }
            break;
        case 2:
            {
                igAttr *item = attributes->_data[0];
                firstCount = list->getCount();
                if (firstCount < list->_capacity) {
                    list->_count++;
                } else {
                    ((Gap::Core::igDataList *)list)->resizeAndSetCount(firstCount + 1, sizeof(igAttr *));
                }
                list->_data[firstCount] = item;
            }
            {
                int count;
                igAttr *item = attributes->_data[1];
                count = list->getCount();
                if (count < list->_capacity) {
                    list->_count++;
                } else {
                    ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, sizeof(igAttr *));
                }
                list->_data[count] = item;
            }
            break;
        default:
            List_AppendWords((igDataList *)list, attributes->_count, (const int *)attributes->_data);
            break;
        }
    }
}

void FUN_001dc400(igSorter *arg0, igGroup *arg1, igAttrStackManager *arg2) {
    igAttrStack *e;
    int v;
    int n;
    struct L_1dc400 *l;
    e = ((igAttrStack **)((igAttrStackList *)arg2->_attrStacks)->_data)[((int *)arg2->_attrStackIndexTable)[Gap::Attrs::igModelViewMatrixAttr::getClassMeta()->_id]];
    if (e->_count == 0) {
        v = 0;
    } else {
        v = *(int *)((char *)e->_data + (e->_count - 1) * 4);
    }
    l = ((struct LA_1dc400 *)arg0->_lightAttrs)->l;
    n = l->cnt;
    if (n < l->cap) {
        l->cnt = cnt_of(l) + 1;
    } else {
        ((Gap::Core::igDataList *)l)->resizeAndSetCount(n + 1, 4);
    }
    l->data[n] = v;
    List_AppendWords((igDataList *)(((struct LA_1dc400 *)arg0->_lightAttrs)->l), ((igNodeList *)arg1->_childList)->_count, (const int *)(((igNodeList *)arg1->_childList)->_data));
}

void FUN_001dc500(A_1dc500 *arg0, unsigned char arg1, int arg2) {
    int temp_a0;
    L_1dc500 *temp_s0;
    X_1dc500 *temp_s0_2;
    X_1dc500 *t;
    L2 *temp_a0_3;

    arg0->f120 = arg0->f120 + 1;
    if (arg0->f112 == 0) {
        arg0->f112 = 1;
        arg0->f113 = arg1;
        arg0->f114 = arg2;
        temp_s0 = arg0->f16;
        if (temp_s0->f20 >= temp_s0->f8) {
            igObjectPool_Grow((igObjectPool *)temp_s0, (igObject *(*)(int))&Gap::Sg::igRenderPackage::_instantiateFromPool);
        }
        temp_a0 = temp_s0->f20;
        temp_s0->f20 = temp_a0 + 1;
        temp_s0_2 = temp_s0->f16[temp_a0];
        temp_s0_2->f12 = temp_s0_2->f8;
        if (temp_s0_2 != 0) {
            temp_s0_2->f4 = temp_s0_2->f4 + 1;
        }
        t = arg0->f116;
        if (t != 0) {
            t->f4 = t->f4 - 1;
            if (((unsigned long long) ((long long) t->f4 << 0x29) >> 0x29) == 0) {
                igObject_Destroy((igObject *)t);
            }
        }
        arg0->f116 = temp_s0_2;
        temp_a0_3 = arg0->f116->f28;
        if (0 <= temp_a0_3->f12) {
            temp_a0_3->f8 = 0;
            return;
        }
        ((Gap::Core::igDataList *)temp_a0_3)->resizeAndSetCount(0, 4);
    }
}

namespace Gap {
namespace Sg {

/* Closes the open compound render package once its nesting count falls to zero. The package takes the sorting key and
 * distance of its first member, drops its geometry and state attributes, and joins the transparent, first or opaque
 * package list. */
void igSorter::endCompoundRenderPackage() {
    if (_compoundPackageNestCount != 0) {
        if (--_compoundPackageNestCount <= 0) {
            _isCompoundPackageOpen = false;
            igRenderPackage *package = _compoundPackage;
            if (package->_theMass->getCount() != 0) {
                igRenderPackage *first = package->_theMass->get(0);
                package->_geomAttrs->setCount(0);
                _compoundPackage->_stateAttrs->setCount(0);
                _compoundPackage->_sortingCache = first->_sortingCache;
                _compoundPackage->_distance = first->_distance;
                if (_isCompoundPackageTransparent) {
                    _transpPackages->append(_compoundPackage);
                } else if (_isCompoundPackageFirst) {
                    _firstPackages->append(_compoundPackage);
                } else {
                    _opaquePackages->append(_compoundPackage);
                }
                _compoundPackage.clear();
            }
        }
    }
}

void igSwitch::activateChild(unsigned int index)
{
    _childMask->setBit(index);
}

void igSwitch::activateAllChildren()
{
    _childMask->setAll();
}

void igSwitch::deactivateChild(unsigned int index)
{
    _childMask->clearBit(index);
}

void igSwitch::deactivateAllChildren()
{
    _childMask->clearAll();
}

int igSwitch::appendChild(igNode *child)
{
    int index = igGroup::appendChild(child);
    _childMask->setBitCount(getChildCount());
    return index;
}
}
}

