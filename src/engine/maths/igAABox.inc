namespace Gap {
namespace Math {

igMetaObject *igAABox::_Meta;
igMetaField *igAABox::k_min;
igMetaField *igAABox::k_max;

igAABox *igAABox::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igAABox *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igAABox::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAABox::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAABox::retrieveVTablePointer()
{
    igAABox temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igAABox::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igAABox::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Math::igVolume::arkRegisterInternal,
        Gap::Math::igVolume::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igAABox",
        sizeof(igAABox),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        0
    );
}

void igAABox::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_min", "_max" };
    static igMetaField **enumStorage[] = { &k_min, &k_max };
    static int offsets[] = { 8, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(igVec3f(IGMAXFLOAT, IGMAXFLOAT, IGMAXFLOAT));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(igVec3f(-IGMAXFLOAT, -IGMAXFLOAT, -IGMAXFLOAT));
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

void igAABox::arkRegisterUser()
{
    userRegister();
}

void igAABox::userRegister()
{
    setIntersectionFunction(_Meta, _Meta, igAABoxIntersectAABox);
    setIntersectionFunction(_Meta, igPlane::getClassTypeSafe(), igAABoxIntersectPlane);
    setIntersectionFunction(_Meta, igSphere::getClassTypeSafe(), igAABoxIntersectSphere);
    setContainsFunction(_Meta, _Meta, igAABoxContainsAABox);
    setContainsFunction(_Meta, igPlane::getClassMeta(), igAABoxContainsPlane);
    setContainsFunction(_Meta, igSphere::getClassMeta(), igAABoxContainsSphere);
    setExtendByFunction(_Meta, _Meta, igAABoxExtendByAABox);
    setExtendByFunction(_Meta, igSphere::getClassMeta(), igAABoxExtendBySphere);
    setRayIntersectionFunction(_Meta, igAABoxIntersectRay);
    setContainsRayFunction(_Meta, igAABoxContainsRay);
    setExtendByRayFunction(_Meta, igAABoxExtendByRay);
    setContainsVecFunction(_Meta, igAABoxContainsVec);
    setExtendByVecFunction(_Meta, igAABoxExtendByVec);
    setTransformFunction(_Meta, igAABoxTransform);
    setEmptyFunction(_Meta, igAABoxEmpty);
    setIsEmptyFunction(_Meta, igAABoxIsEmpty);
    setGetCenterFunction(_Meta, igAABoxGetCenter);
}

/* The corners from the minimum to the maximum, z changing fastest. */
void igAABox::getCorners(igVec3f *corners) const
{
    corners[0].set(_min);
    corners[1].set(_min[0], _min[1], _max[2]);
    corners[2].set(_min[0], _max[1], _min[2]);
    corners[3].set(_min[0], _max[1], _max[2]);
    corners[4].set(_max[0], _min[1], _min[2]);
    corners[5].set(_max[0], _min[1], _max[2]);
    corners[6].set(_max[0], _max[1], _min[2]);
    corners[7].set(_max);
}

void igAABox::getCorner(IG_MATH_SPATIAL_REGION which, igVec3f &corner) const
{
    switch (which) {
    case IG_MATH_SPATIAL_REGION_XN_YN_ZN:
        corner.set(_min);
        break;
    case IG_MATH_SPATIAL_REGION_XN_YN_ZP:
        corner.set(_min[0], _min[1], _max[2]);
        break;
    case IG_MATH_SPATIAL_REGION_XN_YP_ZN:
        corner.set(_min[0], _max[1], _min[2]);
        break;
    case IG_MATH_SPATIAL_REGION_XN_YP_ZP:
        corner.set(_min[0], _max[1], _max[2]);
        break;
    case IG_MATH_SPATIAL_REGION_XP_YN_ZN:
        corner.set(_max[0], _min[1], _min[2]);
        break;
    case IG_MATH_SPATIAL_REGION_XP_YN_ZP:
        corner.set(_max[0], _min[1], _max[2]);
        break;
    case IG_MATH_SPATIAL_REGION_XP_YP_ZN:
        corner.set(_max[0], _max[1], _min[2]);
        break;
    case IG_MATH_SPATIAL_REGION_XP_YP_ZP:
        corner.set(_max);
        break;
    }
}

/* matching construct: hand enumeration — the operands by reference keep the box's minimum in registers across the stores */
static inline void setVector(igVec3f &vector, const float &x, const float &y, const float &z) {
    vector.set(x, y, z);
}

/* Replaces the box with the bounds of its eight corners carried through the matrix. */
void igAABox::transform(const igMatrix44f &matrix)
{
    igVec3f corner[8];
    igVec3f x, y, z;
    int i;
    const float *elements = matrix.m;
    if (!(_min[0] <= _max.vec[0])) {
        return;
    }
    float ex = _max.vec[0] - _min[0];
    float ey = _max[1] - _min.vec[1];
    float ez = _max[2] - _min.vec[2];
    x.set(ex, ex, ex);
    y.set(ey, ey, ey);
    z.set(ez, ez, ez);
    x[0] *= elements[0];
    x[1] *= elements[1];
    x[2] *= elements[2];
    y[0] *= elements[4];
    y[1] *= elements[5];
    y[2] *= elements[6];
    z[0] *= elements[8];
    z[1] *= elements[9];
    z[2] *= elements[10];
    setVector(corner[0], _min[0], _min[1], _min[2]);
    Vec3f_TransformProjective(corner[0].vec, corner[0].vec, elements);
    corner[1].add(corner[0], z);
    corner[2].add(corner[0], y);
    corner[3].add(corner[0], x);
    corner[4].add(corner[2], z);
    corner[5].add(corner[3], y);
    corner[6].add(corner[3], z);
    corner[7].add(corner[5], z);
    _min[0] = _min[1] = _min[2] = IGMAXFLOAT;
    _max.vec[0] = _max.vec[1] = _max.vec[2] = -IGMAXFLOAT;
    for (i = 0; i < 8; i++) {
        _min.makeMin(corner[i]);
        _max.makeMax(corner[i]);
    }
}

bool igAABox::igAABoxIntersectSphere(const igVolume *aaBoxVol, const igVolume *sphereVol)
{
    const igAABox *box = (const igAABox *)aaBoxVol;
    const igSphere *sphere = (const igSphere *)sphereVol;
    float dist;
    int i;
    if (box->isEmpty() || sphere->isEmpty()) {
        return false;
    }
    dist = 0.0f;
    for (i = 0; i < 3; i++) {
        float lo = box->_min[i];
        float c = sphere->_center[i];
        if (c < lo) {
            float s = c - lo;
            dist += s * s;
        } else if (box->_max[i] < c) {
            float s = c - box->_max[i];
            dist += s * s;
        }
    }
    return dist <= sphere->_radius * sphere->_radius;
}

bool igAABox::igAABoxIntersectAABox(const igVolume *aaBoxVol1, const igVolume *aaBoxVol2)
{
    const igAABox *box = (const igAABox *)aaBoxVol1;
    const igAABox *other = (const igAABox *)aaBoxVol2;

    return other->_min[0] <= box->_max[0] && box->_min[0] <= other->_max[0] && other->_min[1] <= box->_max[1] &&
           box->_min[1] <= other->_max[1] && other->_min[2] <= box->_max[2] && box->_min[2] <= other->_max[2];
}

bool igAABox::igAABoxIntersectPlane(const igVolume *aaBoxVol, const igVolume *planeVol)
{
    const igAABox *box = (const igAABox *)aaBoxVol;
    const igPlane *plane = (const igPlane *)planeVol;
    igVec3f corner;

    if (box->isEmpty()) {
        return false;
    }
    box->getCorner(plane->getNegativeOctant(), corner);
    return igPlane::igPlaneContainsVec(plane, corner) == IG_MATH_CONTAINMENT_RESULTS_ALL;
}

bool igAABox::igAABoxIntersectRay(const igVolume *aaBoxVol, const igRay *ray)
{
    const igAABox *box = (const igAABox *)aaBoxVol;
    float tNear, tFar;
    int i;
    if (igAABoxContainsVec(box, ray->_pos) == IG_MATH_CONTAINMENT_RESULTS_ALL) {
        return true;
    }
    tNear = -IGMAXFLOAT;
    tFar = IGMAXFLOAT;
    for (i = 0; i < 3; i++) {
        if (igAbsf(ray->_dir[i]) < IGMINVALUE) {
            if (box->_max[i] < ray->_pos[i] || ray->_pos[i] < box->_min[i]) {
                return false;
            }
        } else {
            float t0 = (box->_min[i] - ray->_pos[i]) / ray->_dir[i];
            float t1 = (box->_max[i] - ray->_pos[i]) / ray->_dir[i];
            if (!(t0 <= t1)) {
                float swap = t0;
                t0 = t1;
                t1 = swap;
            }
            if (!(t0 <= tNear)) {
                tNear = t0;
            }
            if (t1 < tFar) {
                tFar = t1;
            }
            if (!(tNear <= tFar) || tFar < 0.0f) {
                return false;
            }
        }
    }
    float dist = igAbsf(tNear);
    return dist <= ray->_len;
}

IG_MATH_CONTAINMENT_RESULTS igAABox::igAABoxContainsPlane(const igVolume *aaBoxVol, const igVolume *planeVol)
{
    const igAABox *box = (const igAABox *)aaBoxVol;
    if (box->isEmpty()) {
        return IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    return igPlane::igPlaneIntersectAABox(planeVol, box) != false ? IG_MATH_CONTAINMENT_RESULTS_PARTIAL
                                                                 : IG_MATH_CONTAINMENT_RESULTS_NONE;
}

IG_MATH_CONTAINMENT_RESULTS igAABox::igAABoxContainsAABox(const igVolume *aaBoxVol1, const igVolume *aaBoxVol2)
{
    const igAABox *box = (const igAABox *)aaBoxVol1;
    const igAABox *other = (const igAABox *)aaBoxVol2;
    if (box->isEmpty() || other->isEmpty()) {
        return IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    if (box->intersect(other)) {
        if (box->_min[0] <= other->_min[0] && box->_max[0] >= other->_max[0] && box->_min[1] <= other->_min[1] &&
            box->_max[1] >= other->_max[1] && box->_min[2] <= other->_min[2] && box->_max[2] >= other->_max[2]) {
            return IG_MATH_CONTAINMENT_RESULTS_ALL;
        }
        return IG_MATH_CONTAINMENT_RESULTS_PARTIAL;
    }
    return IG_MATH_CONTAINMENT_RESULTS_NONE;
}

IG_MATH_CONTAINMENT_RESULTS igAABox::igAABoxContainsSphere(const igVolume *aaBoxVol, const igVolume *sphereVol)
{
    const igAABox *box = (const igAABox *)aaBoxVol;
    const igSphere *sphere = (const igSphere *)sphereVol;
    if (!igAABoxIntersectSphere(aaBoxVol, sphereVol)) {
        return IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    igVec3f toMin, toMax;
    toMin.subtract(sphere->_center, box->_min);
    toMax.subtract(sphere->_center, box->_max);
    float radiusSq = sphere->_radius * sphere->_radius;
    toMin.multiply(toMin);
    toMax.multiply(toMax);
    if (!(radiusSq <= toMin[0] && radiusSq <= toMin[1] && radiusSq <= toMin[2] && radiusSq <= toMax[0] &&
        radiusSq <= toMax[1] && radiusSq <= toMax[2])) {
        return IG_MATH_CONTAINMENT_RESULTS_PARTIAL;
    }
    return IG_MATH_CONTAINMENT_RESULTS_ALL;
}

IG_MATH_CONTAINMENT_RESULTS igAABox::igAABoxContainsRay(const igVolume *aaBoxVol, const igRay *ray)
{
    const igAABox *box = (const igAABox *)aaBoxVol;
    if (box->isEmpty()) {
        return IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    bool startInside = igAABoxContainsVec(box, ray->_pos) != IG_MATH_CONTAINMENT_RESULTS_NONE;
    igVec3f end;
    ray->getEndPoint(end);
    bool endInside = igAABoxContainsVec(box, end) != IG_MATH_CONTAINMENT_RESULTS_NONE;
    if (startInside && endInside) {
        return IG_MATH_CONTAINMENT_RESULTS_ALL;
    }
    if (startInside || endInside || igAABoxIntersectRay(box, ray)) {
        return IG_MATH_CONTAINMENT_RESULTS_PARTIAL;
    }
    return IG_MATH_CONTAINMENT_RESULTS_NONE;
}

IG_MATH_CONTAINMENT_RESULTS igAABox::igAABoxContainsVec(const igVolume *aaBoxVol, const igVec3f &point)
{
    const igAABox *box = (const igAABox *)aaBoxVol;
    if (box->_min[0] <= point[0] && point[0] <= box->_max[0] && box->_min[1] <= point[1] && point[1] <= box->_max[1] &&
        box->_min[2] <= point[2] && point[2] <= box->_max[2]) {
        return IG_MATH_CONTAINMENT_RESULTS_ALL;
    }
    return IG_MATH_CONTAINMENT_RESULTS_NONE;
}

void igAABox::igAABoxExtendByRay(igVolume *aaBoxVol, const igRay *ray)
{
    igAABox *box = (igAABox *)aaBoxVol;
    igVec3f end;
    igAABoxExtendByVec(box, ray->_pos);
    ray->getEndPoint(end);
    igAABoxExtendByVec(box, end);
}

void igAABox::igAABoxExtendByAABox(igVolume *aaBoxVol1, const igVolume *aaBoxVol2)
{
    igAABox *box = (igAABox *)aaBoxVol1;
    const igAABox *other = (const igAABox *)aaBoxVol2;
    box->_min.makeMin(other->_min);
    box->_max.makeMax(other->_max);
}

void igAABox::igAABoxExtendBySphere(igVolume *aaBoxVol, const igVolume *sphereVol)
{
    igAABox *box = (igAABox *)aaBoxVol;
    const igSphere *sphere = (const igSphere *)sphereVol;
    float radius = sphere->_radius;
    if (radius < 0.0f) {
        return;
    }
    igVec3f extent(radius, radius, radius);
    igVec3f low;
    low.subtract(sphere->_center, extent);
    igVec3f high;
    high.add(sphere->_center, extent);
    box->_min.makeMin(low);
    box->_max.makeMax(high);
}

void igAABox::igAABoxExtendByVec(igVolume *aaBoxVol, const igVec3f &point)
{
    igAABox *box = (igAABox *)aaBoxVol;
    box->_min.makeMin(point);
    box->_max.makeMax(point);
}

void igAABox::igAABoxTransform(igVolume *aaBoxVol, const igMatrix44f &matrix)
{
    ((igAABox *)aaBoxVol)->transform(matrix);
}

void igAABox::igAABoxEmpty(igVolume *aaBoxVol)
{
    ((igAABox *)aaBoxVol)->empty();
}

bool igAABox::igAABoxIsEmpty(const igVolume *aaBoxVol)
{
    return ((const igAABox *)aaBoxVol)->isEmpty();
}

void igAABox::igAABoxGetCenter(const igVolume *aaBoxVol, igVec3f &center)
{
    ((const igAABox *)aaBoxVol)->getCenter(center);
}
}
}
