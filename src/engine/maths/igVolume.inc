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
        igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _extendByRayFunctions = igExtendByRayFunctionList::_instantiateFromPool(
        igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _containsRayFunctions = igContainsRayFunctionList::_instantiateFromPool(
        igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _extendByVecFunctions = igExtendByVecFunctionList::_instantiateFromPool(
        igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _containsVecFunctions = igContainsVecFunctionList::_instantiateFromPool(
        igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _emptyFunctions = igEmptyFunctionList::_instantiateFromPool(
        igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _isEmptyFunctions = igIsEmptyFunctionList::_instantiateFromPool(
        igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _transformFunctions = igTransformFunctionList::_instantiateFromPool(
        igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _getCenterFunctions = igGetCenterFunctionList::_instantiateFromPool(
        igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _intersectionFunctions = igIntersectionFunctionList::_instantiateFromPool(
        igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _extendByFunctions = igExtendByFunctionList::_instantiateFromPool(
        igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _containsFunctions = igContainsFunctionList::_instantiateFromPool(
        igGetMemoryPool(kIGMemoryPoolHandleSystem));
}

void igVolume::registerClass(igMetaObject *meta)
{
    igMetaObject *root = _Meta;
    if (meta->isOfType(root) == 0) {
        return;
    }
    if (root == meta) {
        return;
    }
    unsigned int classCount = root->getChildCount();
    unsigned int index = _emptyFunctions->getCount();
    if (index >= classCount) {
        return;
    }
    root->getChild(index)->_id = index;
    _rayIntersectionFunctions->setCount(classCount);
    _rayIntersectionFunctions->set(index, igVolumeIntersectRay);
    _extendByRayFunctions->setCount(classCount);
    _extendByRayFunctions->set(index, igVolumeExtendByRay);
    _containsRayFunctions->setCount(classCount);
    _containsRayFunctions->set(index, igVolumeContainsRay);
    _extendByVecFunctions->setCount(classCount);
    _extendByVecFunctions->set(index, igVolumeExtendByVec);
    _containsVecFunctions->setCount(classCount);
    _containsVecFunctions->set(index, igVolumeContainsVec);
    _transformFunctions->setCount(classCount);
    _transformFunctions->set(index, igVolumeTransform);
    _emptyFunctions->setCount(classCount);
    _emptyFunctions->set(index, igVolumeEmpty);
    _isEmptyFunctions->setCount(classCount);
    _isEmptyFunctions->set(index, igVolumeIsEmpty);
    _getCenterFunctions->setCount(classCount);
    _getCenterFunctions->set(index, igVolumeGetCenter);
    classCount = classCount * classCount;
    index = index * index;
    _intersectionFunctions->setCount(classCount);
    unsigned int j;
    for (j = index; j < classCount; j++) {
        _intersectionFunctions->set(j, igVolumeIntersectVolume);
    }
    _extendByFunctions->setCount(classCount);
    for (j = index; j < classCount; j++) {
        _extendByFunctions->set(j, igVolumeExtendByVolume);
    }
    _containsFunctions->setCount(classCount);
    for (j = index; j < classCount; j++) {
        _containsFunctions->set(j, igVolumeContainsVolume);
    }
}

/* What registerClass puts into a new class's places in the tables, until the class sets its own functions: a volume that is
 * empty, holds and meets nothing, and that nothing changes. igAABox, igSphere and igPlane each replace all of the ones that take
 * a single volume. */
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

igSmartPointer<igVolumeList> igVolume::getRegisteredVolumesCopy(igMemoryPool *pool)
{
    igMetaObject *meta = _Meta;
    unsigned int count = meta->getChildCount();
    igSmartPointer<igVolumeList> list = igVolumeList::_instantiateRefFromPool(pool);
    list->setCount(count);
    for (unsigned int i = 0; i < count; i++) {
        igSmartPointer<igVolume> element = meta->getChild(i)->createInstanceRef(pool);
        list->set(i, element);
    }
    return list;
}

/* A pair of classes' place in the tables of functions on two volumes: the pairs with a new class follow those of the
 * classes before it, so a class added later moves none. */
static inline int pairIndex(igMetaObject *meta1, igMetaObject *meta2)
{
    unsigned int id = meta1->_id;
    unsigned int otherId = meta2->_id;
    return id < otherId ? otherId * (otherId + 2) - id : otherId + id * id;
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
