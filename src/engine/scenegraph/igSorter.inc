/* The qsort comparisons of the package indices: farthest first, by sorting key (the texture bind), and by sorting key
 * with the nearest first within one key. */
int igSorter_ComparePackageDistance(const void *a, const void *b) {
    float diff = g_sortedPackages->get(*(const int *)b)->_distance - g_sortedPackages->get(*(const int *)a)->_distance;
    if (diff > 0.0f) { return 1; }
    return -1;
}

int igSorter_ComparePackageTexture(const void *a, const void *b) {
    Gap::Sg::igRenderPackage *const *packages = g_sortedPackages->getArray();
    return (packages[*(const int *)a]->_sortingCache - packages[*(const int *)b]->_sortingCache) / 12;
}

int igSorter_ComparePackageTextureDistance(const void *a, const void *b) {
    int y = *(const int *)b;
    int x = *(const int *)a;
    Gap::Sg::igRenderPackage *const *packages = g_sortedPackages->getArray();
    int n = (packages[y]->_sortingCache - packages[x]->_sortingCache) / 12;
    float diff;
    if (n == 0) { return n; }
    diff = packages[x]->_distance - packages[y]->_distance;
    return (diff > 0.0f) ? 1 : -1;
}

namespace Gap {
namespace Sg {

/* Writes one attribute out by adding the empty geometry with it. */
void igSorter::flushAttr(igAttr *attribute, igAttrStackManager *asmgr)
{
    _emptyGeometry->_attributes->append(attribute);
    addGeometry(_emptyGeometry, asmgr);
    _emptyGeometry->_attributes->removeAll();
}

void igSorter::closeDisplayList(igAttrStackManager *amgr)
{
    amgr->flushUpdateAttrsNoReset(_dlist->_contents);
}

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
        igNonRefCountedAttrList *stateAttrs = package->_cachedStateAttrs;
        if (stateAttrs != lastStateAttrs) {
            lastStateAttrs = stateAttrs;
            int attrCount = stateAttrs->getCount();
            int resultCount = result->getCount();
            const int previousCount = _prevList->getCount();
            result->setCount(resultCount + attrCount + previousCount);
            igAttr **resultData = (igAttr **)result->_contents->getArray();
            _curList->setCount(attrCount);
            /* matching construct: the attribute array is const itself; as a plain pointer, in either order, it swaps spill
             * slots with the handles */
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
                stack->_cachedRenderPackage = package;
                if (attr != stack->_lastIncrementalFlushedAttr) {
                    stack->_lastIncrementalFlushedAttr = attr;
                    resultData[resultCount++] = attr;
                }
            }
            const int *previous = _prevList->getArray();
            for (int k = 0; k < previousCount; k++) {
                igAttrStack *stack = stacks[previous[k]];
                if (stack->_cachedRenderPackage != package) {
                    igAttr *defaultAttr = stack->_default;
                    if (defaultAttr != stack->_lastIncrementalFlushedAttr) {
                        stack->_lastIncrementalFlushedAttr = defaultAttr;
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
    return *(const unsigned int *)&g_sortedPackages->get(index)->_sortingCache;
}

static inline const unsigned int &opaqueSortKey(Gap::Sg::igSorter *sorter, int position) {
    return packageSortKey(sorter->_opaquePackageIndices->get(position));
}

namespace Gap {
namespace Sg {

/* Median-of-three quicksort of the opaque package indices between two positions, the kit's igTDataList quicksort with
 * the packages' sort keys as the values. */
void igSorter::internalQuickSortCompareCachedValue(int left, int right)
{
    for (;;) {
        int j = right;
        int i = left;
        int middle = (left + right) / 2;
        /* matching construct: the first test held as a bool; retail computes the value of this compare only (sltu, xori) and
         * branches directly on the others. The kit's igTDataList quicksort, with this test as the other two, is 4 bytes
         * longer */
        bool inOrder = !(opaqueSortKey(this, left) > opaqueSortKey(this, middle));
        if (!inOrder) {
            _opaquePackageIndices->swap(left, middle);
        }
        if (opaqueSortKey(this, right) < opaqueSortKey(this, middle)) {
            _opaquePackageIndices->swap(right, middle);
        }
        if (opaqueSortKey(this, left) > opaqueSortKey(this, middle)) {
            _opaquePackageIndices->swap(left, middle);
        }

        unsigned int pivot = opaqueSortKey(this, middle);
        while (pivot < opaqueSortKey(this, --j)) {
        }
        while (pivot > opaqueSortKey(this, ++i)) {
        }
        while (i < j) {
            _opaquePackageIndices->swap(i, j);
            while (pivot < opaqueSortKey(this, --j)) {
            }
            while (pivot > opaqueSortKey(this, ++i)) {
            }
        }

        if (left < j - 1) {
            internalQuickSortCompareCachedValue(left, j);
        } else if (left == j - 1 && opaqueSortKey(this, j) < opaqueSortKey(this, left)) {
            _opaquePackageIndices->swap(left, j);
        }
        if (j < right - 2) {
            left = j + 1;
            continue;
        }
        if (j == right - 2 && opaqueSortKey(this, right) < opaqueSortKey(this, j + 1)) {
            _opaquePackageIndices->swap(j + 1, right);
        }
        return;
    }
}

/* Orders the opaque package indices by their packages' sort keys. */
void igSorter::quickSortCompareCachedValue()
{
    const int count = _opaquePackageIndices->getCount();
    if (count > 2) {
        internalQuickSortCompareCachedValue(0, count - 1);
    } else if (count == 2) {
        if (opaqueSortKey(this, 1) < opaqueSortKey(this, 0)) {
            _opaquePackageIndices->swap(0, 1);
        }
    }
}

/* The same order for indices that are nearly in it, as the last frame's are. */
void igSorter::bubbleSortCompareCachedValue()
{
    int start;
    int i;
    int count;
    count = _opaquePackageIndices->getCount();
    start = 1;
    if (count < 2) {
        return;
    }
    while (start > 0) {
        unsigned int previous = opaqueSortKey(this, start - 1);
        i = start;
        start = 0;
        for (; i < count; i++) {
            igIntList *indices = _opaquePackageIndices;
            int *slot = &indices->get(i);
            const unsigned int key = packageSortKey(*slot);
            if (key < previous) {
                const int size = indices->_count;
                if (size != 0 && i >= 0 && size > i) {
                    const int other = i - 1;
                    if (other >= 0 && size > other) {
                        const int index = *slot;
                        slot[0] = slot[-1];
                        slot[-1] = index;
                    }
                }
                previous = key;
                if (start == 0) {
                    start = (i > 1) ? i - 1 : 1;
                }
            }
            previous = key;
        }
    }
}

void igSorter::userConstruct(int flag) {
    if (flag == 0) {
        initDisplayList();
        _depthWriteDisable->setState(false);
        _cullFaceFront->setMode(IG_GFX_CULL_FACE_MODE_FRONT);
        _cullFaceFront->setState(true);
        _cullFaceBack->setMode(IG_GFX_CULL_FACE_MODE_BACK);
        _cullFaceBack->setState(true);
        _emptyRenderPackage->_cachedStateAttrs = _emptyRenderPackage->_stateAttrs;
        _emptyRenderPackageList->append(_emptyRenderPackage);
        _emptyRenderPackageIndices->setCount(1);
        _emptyRenderPackageIndices->set(0, 0);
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
    closeDisplayList(amgr);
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
        g_sortedPackages = _opaquePackages;
        if (_mode & SORT_OPAQUE_TEXTURE) {
            if (!sameCount) {
                quickSortCompareCachedValue();
            } else {
                bubbleSortCompareCachedValue();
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
        g_sortedPackages = _transpPackages;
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

/* The lights come first in the display list, then the first packages. */
void igSorter::initDisplayList()
{
    _dlist->append(_lightAttrs);
    _dlist->append(_firstAttrs);
}

void igSorter::reset() {
    if (_isCompoundPackageOpen) {
        _isCompoundPackageOpen = false;
    }
    _outputCreated = false;
    _firstPackages->removeAll();
    _transpPackages->removeAll();
    _opaquePackages->removeAll();
    for (int i = 0; i < _renderPackagePool->_count; i++) {
        ((igRenderPackage *)_renderPackagePool->get(i))->_theMass->setCount(0);
    }
    _renderPackagePool->reset();
    _firstAttrs->reset();
    _transpAttrs->reset();
    _opaqueAttrs->reset();
    _lastEmptyRenderPackageAttrs->reset();
    _firstEmptyRenderPackageAttrs->reset();
    _lightAttrs->reset();
    _dlist->reset();
    initDisplayList();
    _curList->removeAll();
    _prevList->removeAll();
    _cachedPackage = 0;
}

/* The stack of an attribute class; its override or top attribute, else its default; its top attribute, else none. */
static inline igAttrStack *attrStackOf(igAttrStackManager *manager, igMetaObject *meta) {
    return ((igAttrStack **)manager->_attrStacks->_data)[manager->_attrStackIndexTable[meta->_id]];
}

static inline igAttr *currentAttr(igAttrStack *stack) {
    if (stack->_cachedOverride >= 0) return ((igAttr **)stack->_data)[stack->_cachedOverride];
    if (stack->_count != 0) return ((igAttr **)stack->_data)[(unsigned int)(stack->_count - 1)];
    return stack->_default;
}

static inline igAttr *lastAttr(igAttrStack *stack) {
    int count = stack->_count;
    if (count == 0) return 0;
    return ((igAttr **)stack->_data)[(unsigned int)(count - 1)];
}

/* Sorts a geometry into the render packages: straight into the display list when nothing needs sorting, else into
 * the cached package or a new one, with its view distance when packages are sorted by depth.
 * A geometry drawn through a render list appends its set attribute (which takes the geometry's attribute list on first
 * use), any other its attributes. */
void igSorter::addGeometry(igGeometry *geom, igAttrStackManager *amgr) {
    if (geom == 0) {
        closeDisplayList(amgr);
        return;
    }
    if (amgr == 0) {
        return;
    }
    bool transparent = false;
    if (_mode & (SORT_TRANSPARENT | SORT_TRANSPARENT_DISTANCE | SORT_TRANSPARENT_TEXTURE)) {
        static igMetaObject *blendMeta = Gap::Attrs::igBlendStateAttr::getClassTypeSafe();
        if (((igBlendStateAttr *)currentAttr(attrStackOf(amgr, blendMeta)))->_enabled == 1) {
            transparent = true;
        }
    }
    if (_forceNoSeparate) {
        transparent = true;
    }
    if (!(_mode & (PACKAGE_OPAQUE | SORT_OPAQUE)) && !_isCompoundPackageOpen && !transparent) {
        amgr->flushUpdateAttrsNoReset(_dlist->_contents);
        igNonRefCountedAttrList *list = _dlist->_contents;
        if (geom->_flags & (igNode::USE_RENDER_LIST | igNode::USE_RENDER_LIST_DELETE_ORIGINAL)) {
            igGeometrySetAttr *geoSet = geometrySetOf(geom);
            if (geoSet->_geometryAttrList == 0) {
                geoSet->_geometryAttrList = (igGeometryAttrList *)geom->getAttrs();
            }
            list->append(geoSet);
        } else {
            igAttrList *const attributes = geom->getAttrs();
            switch (attributes->getCount()) {
            case 1:
                list->append(attributes->get(0));
                break;
            case 2:
                list->append(attributes->get(0));
                list->append(attributes->get(1));
                break;
            default:
                list->append(attributes->getCount(), attributes->getArray());
                break;
            }
        }
        return;
    }
    bool sortByDistance = (_mode & (SORT_OPAQUE_DISTANCE_FTB | SORT_OPAQUE_TEXTURE_DISTANCE_FTB)) > 0 || ((_mode & SORT_TRANSPARENT_DISTANCE) > 0 && transparent);
    igRenderPackage *package = 0;
    if (!amgr->_stackChanged && _cachedPackage != 0) {
        igRenderPackage *cached = _cachedPackage;
        if (!sortByDistance) {
            igNonRefCountedAttrList *list = cached->_geomAttrs;
            if (geom->_flags & (igNode::USE_RENDER_LIST | igNode::USE_RENDER_LIST_DELETE_ORIGINAL)) {
                igGeometrySetAttr *geoSet = geometrySetOf(geom);
                if (geoSet->_geometryAttrList == 0) {
                    geoSet->_geometryAttrList = (igGeometryAttrList *)geom->getAttrs();
                }
                list->append(geoSet);
            } else {
                igAttrList *const attributes = geom->getAttrs();
                switch (attributes->getCount()) {
                case 1:
                    list->append(attributes->get(0));
                    break;
                case 2:
                    list->append(attributes->get(0));
                    list->append(attributes->get(1));
                    break;
                default:
                    list->append(attributes->getCount(), attributes->getArray());
                    break;
                }
            }
            return;
        }
        package = allocateRenderPackage();
        package->_geomAttrs->removeAll();
        igNonRefCountedAttrList *list = package->_geomAttrs;
        if (geom->_flags & (igNode::USE_RENDER_LIST | igNode::USE_RENDER_LIST_DELETE_ORIGINAL)) {
            igGeometrySetAttr *geoSet = geometrySetOf(geom);
            if (geoSet->_geometryAttrList == 0) {
                geoSet->_geometryAttrList = (igGeometryAttrList *)geom->getAttrs();
            }
            list->append(geoSet);
        } else {
            igAttrList *const attributes = geom->getAttrs();
            switch (attributes->getCount()) {
            case 1:
                list->append(attributes->get(0));
                break;
            case 2:
                list->append(attributes->get(0));
                list->append(attributes->get(1));
                break;
            default:
                list->append(attributes->getCount(), attributes->getArray());
                break;
            }
        }
        package->_cachedStateAttrs = _cachedPackage->_cachedStateAttrs;
        package->_sortingCache = _cachedPackage->_sortingCache;
    }
    if (package == 0) {
        package = allocateRenderPackage();
        package->build(geom, amgr);
    }
    _cachedPackage = package;
    if (sortByDistance) {
        igVolume *bound = geom->_bound;
        igVec3f center;
        igVec3f view;
        static igMetaObject *modelViewMeta = Gap::Attrs::igModelViewMatrixAttr::getClassTypeSafe();
        igModelViewMatrixAttr *modelView = (igModelViewMatrixAttr *)lastAttr(attrStackOf(amgr, modelViewMeta));
        if (bound != 0) {
            bound->getCenter(*(igVec3f *)center.vec);
        } else {
            center = g_vec3Zero;
        }
        if (modelView != 0) {
            view.transformPoint(center, modelView->_m);
        } else {
            view = center;
        }
        if (_useZSort) {
            package->_distance = view[2] * view[2];
        } else {
            package->_distance = view.length2();
        }
    }
    if (_isCompoundPackageOpen) {
        _compoundPackage->_theMass->append(package);
    } else if (transparent) {
        _transpPackages->append(package);
    } else {
        _opaquePackages->append(package);
    }
}

/* Fills a fresh render package for a geometry: the current texture bind as its sorting key, the current state
 * attributes, then the geometry's attributes. */
void igRenderPackage::build(igGeometry *geom, igAttrStackManager *amgr) {
    static igMetaObject *textureBindMeta = Gap::Attrs::igTextureBindAttr::getClassTypeSafe();
    _sortingCache = (int)lastAttr(attrStackOf(amgr, textureBindMeta));
    igAttrStackManager_FlushAttrs((::igAttrStackManager *)amgr, (::igNonRefCountedAttrList *)_stateAttrs.get());
    _geomAttrs->removeAll();
    igNonRefCountedAttrList *list = _geomAttrs;
    if (geom->_flags & (igNode::USE_RENDER_LIST | igNode::USE_RENDER_LIST_DELETE_ORIGINAL)) {
        igGeometrySetAttr *geoSet = geometrySetOf(geom);
        if (geoSet->_geometryAttrList == 0) {
            geoSet->_geometryAttrList = (igGeometryAttrList *)geom->getAttrs();
        }
        list->append(geoSet);
    } else {
        igAttrList *const attributes = geom->getAttrs();
        switch (attributes->getCount()) {
        case 1:
            list->append(attributes->get(0));
            break;
        case 2:
            list->append(attributes->get(0));
            list->append(attributes->get(1));
            break;
        default:
            list->append(attributes->getCount(), attributes->getArray());
            break;
        }
    }
}

/* Adds the lights of a light set to the display list's light attributes, after the matrix they stand in. */
void igSorter::addLightSet(igLightSet *lightSet, igAttrStackManager *amgr)
{
    igModelViewMatrixAttr *mvm = (igModelViewMatrixAttr *)amgr->getTop(igModelViewMatrixAttr::getClassMeta());
    _lightAttrs->append(mvm);
    _lightAttrs->append((igAttr *const *)lightSet->_lights->getArray(), lightSet->_lights->getCount());
}

/* Opens a render package that keeps the geometries added until its end in their order; a nested one joins it. */
void igSorter::beginCompoundRenderPackage(bool isTransparent, bool isFirst)
{
    _compoundPackageNestCount++;
    if (!_isCompoundPackageOpen) {
        _isCompoundPackageOpen = true;
        _isCompoundPackageTransparent = isTransparent;
        _isCompoundPackageFirst = isFirst;
        _compoundPackage = allocateRenderPackage();
        _compoundPackage->_theMass->setCount(0);
    }
}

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
}
}
