namespace Gap {
namespace Math {

igIntersectionFunctionList *igVolume::_intersectionFunctions;
igExtendByFunctionList *igVolume::_extendByFunctions;
igContainsFunctionList *igVolume::_containsFunctions;
igRayIntersectionFunctionList *igVolume::_rayIntersectionFunctions;
igExtendByRayFunctionList *igVolume::_extendByRayFunctions;
igContainsRayFunctionList *igVolume::_containsRayFunctions;
igExtendByVecFunctionList *igVolume::_extendByVecFunctions;
igContainsVecFunctionList *igVolume::_containsVecFunctions;
igTransformFunctionList *igVolume::_transformFunctions;
igEmptyFunctionList *igVolume::_emptyFunctions;
igIsEmptyFunctionList *igVolume::_isEmptyFunctions;
igGetCenterFunctionList *igVolume::_getCenterFunctions;

void igVolume::userRegister()
{
    _rayIntersectionFunctions = igRayIntersectionFunctionList::_instantiateFromPool(
        Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    _extendByRayFunctions = igExtendByRayFunctionList::_instantiateFromPool(
        Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    _containsRayFunctions = igContainsRayFunctionList::_instantiateFromPool(
        Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    _extendByVecFunctions = igExtendByVecFunctionList::_instantiateFromPool(
        Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    _containsVecFunctions = igContainsVecFunctionList::_instantiateFromPool(
        Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    _emptyFunctions = igEmptyFunctionList::_instantiateFromPool(
        Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    _isEmptyFunctions = igIsEmptyFunctionList::_instantiateFromPool(
        Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    _transformFunctions = igTransformFunctionList::_instantiateFromPool(
        Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    _getCenterFunctions = igGetCenterFunctionList::_instantiateFromPool(
        Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    _intersectionFunctions = igIntersectionFunctionList::_instantiateFromPool(
        Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    _extendByFunctions = igExtendByFunctionList::_instantiateFromPool(
        Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    _containsFunctions = igContainsFunctionList::_instantiateFromPool(
        Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
}

void igVolume::registerClass(igMetaObject *meta)
{
    igMetaObject *root = _Meta;
    if (igMetaObject_IsOfType(meta, root) == 0) {
        return;
    }
    if (root == meta) {
        return;
    }
    unsigned int n = igMetaObject_GetChildCount(root);
    unsigned int j;
    unsigned int i = _emptyFunctions->getCount();
    if (i >= n) {
        return;
    }
    ((igMetaObject *)igMetaObject_GetChildAt(root, i))->_id = i;
    _rayIntersectionFunctions->setCount(n);
    _rayIntersectionFunctions->set(i, igVolumeIntersectRay);
    _extendByRayFunctions->setCount(n);
    _extendByRayFunctions->set(i, igVolumeExtendByRay);
    _containsRayFunctions->setCount(n);
    _containsRayFunctions->set(i, igVolumeContainsRay);
    _extendByVecFunctions->setCount(n);
    _extendByVecFunctions->set(i, igVolumeExtendByVec);
    _containsVecFunctions->setCount(n);
    _containsVecFunctions->set(i, igVolumeContainsVec);
    _transformFunctions->setCount(n);
    _transformFunctions->set(i, igVolumeTransform);
    _emptyFunctions->setCount(n);
    _emptyFunctions->set(i, igVolumeEmpty);
    _isEmptyFunctions->setCount(n);
    _isEmptyFunctions->set(i, igVolumeIsEmpty);
    _getCenterFunctions->setCount(n);
    _getCenterFunctions->set(i, igVolumeGetCenter);
    n = n * n;
    i = i * i;
    _intersectionFunctions->setCount(n);
    for (j = i; j < n; j++) {
        _intersectionFunctions->set(j, igVolumeIntersectVolume);
    }
    _extendByFunctions->setCount(n);
    for (j = i; j < n; j++) {
        _extendByFunctions->set(j, igVolumeExtendByVolume);
    }
    _containsFunctions->setCount(n);
    for (j = i; j < n; j++) {
        _containsFunctions->set(j, igVolumeContainsVolume);
    }
}

IG_MATH_CONTAINMENT_RESULTS igVolume::igVolumeContainsVolume(const igVolume *v1, const igVolume *v2)
{
    return IG_MATH_CONTAINMENT_RESULTS_NONE;
}

void igVolume::igVolumeExtendByVolume(igVolume *v1, const igVolume *v2)
{
}

bool igVolume::igVolumeIntersectVolume(const igVolume *v1, const igVolume *v2)
{
    return false;
}

void igVolume::igVolumeGetCenter(const igVolume *v, igVec3f &c)
{
}

bool igVolume::igVolumeIsEmpty(const igVolume *v)
{
    return true;
}

void igVolume::igVolumeEmpty(igVolume *v)
{
}

void igVolume::igVolumeTransform(igVolume *v, const igMatrix44f &matrix)
{
}

IG_MATH_CONTAINMENT_RESULTS igVolume::igVolumeContainsVec(const igVolume *v, const igVec3f &p)
{
    return IG_MATH_CONTAINMENT_RESULTS_NONE;
}

void igVolume::igVolumeExtendByVec(igVolume *v, const igVec3f &point)
{
}

IG_MATH_CONTAINMENT_RESULTS igVolume::igVolumeContainsRay(const igVolume *v, const igRay *r)
{
    return IG_MATH_CONTAINMENT_RESULTS_NONE;
}

void igVolume::igVolumeExtendByRay(igVolume *v, const igRay *ray)
{
}

bool igVolume::igVolumeIntersectRay(const igVolume *v, const igRay *ray)
{
    return false;
}

void igVolume::userUnregister()
{
    igObject::release(_intersectionFunctions);
    igObject::release(_extendByFunctions);
    igObject::release(_containsFunctions);
    igObject::release(_rayIntersectionFunctions);
    igObject::release(_extendByRayFunctions);
    igObject::release(_containsRayFunctions);
    igObject::release(_extendByVecFunctions);
    igObject::release(_containsVecFunctions);
    igObject::release(_transformFunctions);
    igObject::release(_emptyFunctions);
    igObject::release(_isEmptyFunctions);
    igObject::release(_getCenterFunctions);
}

igSmartPointer<igVolumeList> igVolume::getRegisteredVolumesCopy(igMemoryPoolView *pool)
{
    igMetaObject *meta = _Meta;
    unsigned int count = igMetaObject_GetChildCount(meta);
    igSmartPointer<igVolumeList> list(igVolumeList::_instantiateFromPool(pool));
    list->setCount(count);
    for (unsigned int i = 0; i < count; i++) {
        igSmartPointer<igVolume> element((igVolume *)igMetaObject_CreateInstanceRef(
            (igMetaObject *)igMetaObject_GetChildAt(meta, i), pool).get(), kRetainReference);
        list->set(i, element);
    }
    return list;
}

/* A pair of classes' place in the tables of functions on two volumes: the pairs with a new class follow those of the
 * classes before it, so a class added later moves none. */
static inline int pairIndex(igMetaObject *meta1, igMetaObject *meta2)
{
    unsigned int a = meta1->_id;
    unsigned int b = meta2->_id;
    return a < b ? b * (b + 2) - a : b + a * a;
}

igIntersectionFunction *igVolume::getIntersectionFunction(igMetaObject *meta1, igMetaObject *meta2)
{
    return _intersectionFunctions->get(pairIndex(meta1, meta2));
}

igExtendByFunction *igVolume::getExtendByFunction(igMetaObject *meta1, igMetaObject *meta2)
{
    return _extendByFunctions->get(pairIndex(meta1, meta2));
}

igRayIntersectionFunction *igVolume::getRayIntersectionFunction(igMetaObject *meta)
{
    return _rayIntersectionFunctions->get(meta->_id);
}

igContainsVecFunction *igVolume::getContainsVecFunction(igMetaObject *meta)
{
    return _containsVecFunctions->get(meta->_id);
}

igExtendByVecFunction *igVolume::getExtendByVecFunction(igMetaObject *meta)
{
    return _extendByVecFunctions->get(meta->_id);
}

igTransformFunction *igVolume::getTransformFunction(igMetaObject *meta)
{
    return _transformFunctions->get(meta->_id);
}

igGetCenterFunction *igVolume::getGetCenterFunction(igMetaObject *meta)
{
    return _getCenterFunctions->get(meta->_id);
}

void igVolume::setIntersectionFunction(igMetaObject *meta1, igMetaObject *meta2, igIntersectionFunction *func)
{
    _intersectionFunctions->set(pairIndex(meta1, meta2), func);
}

void igVolume::setExtendByFunction(igMetaObject *meta1, igMetaObject *meta2, igExtendByFunction *func)
{
    _extendByFunctions->set(pairIndex(meta1, meta2), func);
}

void igVolume::setContainsFunction(igMetaObject *meta1, igMetaObject *meta2, igContainsFunction *func)
{
    _containsFunctions->set(pairIndex(meta1, meta2), func);
}

void igVolume::setRayIntersectionFunction(igMetaObject *meta, igRayIntersectionFunction *func)
{
    _rayIntersectionFunctions->set(meta->_id, func);
}

void igVolume::setExtendByRayFunction(igMetaObject *meta, igExtendByRayFunction *func)
{
    _extendByRayFunctions->set(meta->_id, func);
}

void igVolume::setContainsRayFunction(igMetaObject *meta, igContainsRayFunction *func)
{
    _containsRayFunctions->set(meta->_id, func);
}

void igVolume::setExtendByVecFunction(igMetaObject *meta, igExtendByVecFunction *func)
{
    _extendByVecFunctions->set(meta->_id, func);
}

void igVolume::setContainsVecFunction(igMetaObject *meta, igContainsVecFunction *func)
{
    _containsVecFunctions->set(meta->_id, func);
}

void igVolume::setTransformFunction(igMetaObject *meta, igTransformFunction *func)
{
    _transformFunctions->set(meta->_id, func);
}

void igVolume::setEmptyFunction(igMetaObject *meta, igEmptyFunction *func)
{
    _emptyFunctions->set(meta->_id, func);
}

void igVolume::setIsEmptyFunction(igMetaObject *meta, igIsEmptyFunction *func)
{
    _isEmptyFunctions->set(meta->_id, func);
}

void igVolume::setGetCenterFunction(igMetaObject *meta, igGetCenterFunction *func)
{
    _getCenterFunctions->set(meta->_id, func);
}

IG_MATH_CONTAINMENT_RESULTS igVolume::contains(const igVec3f &point) const
{
    return getContainsVecFunction(getMeta())(this, point);
}

bool igVolume::intersect(const igVolume *volume) const
{
    return getIntersectionFunction(getMeta(), volume->getMeta())(this, volume);
}

bool igVolume::intersect(const igRay *ray) const
{
    return getRayIntersectionFunction(getMeta())(this, ray);
}

void igVolume::extendBy(const igVolume *volume)
{
    getExtendByFunction(getMeta(), volume->getMeta())(this, volume);
}

void igVolume::extendBy(const igVec3f &pt)
{
    getExtendByVecFunction(getMeta())(this, pt);
}

void igVolume::extendBy(const igVec3f *points, int num)
{
    igExtendByVecFunction *func = getExtendByVecFunction(getMeta());
    for (int i = 0; i < num; i++) {
        func(this, points[i]);
    }
}

void igVolume::transform(const igMatrix44f &matrix)
{
    getTransformFunction(getMeta())(this, matrix);
}

void igVolume::getCenter(igVec3f &center) const
{
    getGetCenterFunction(getMeta())(this, center);
}
}
}
