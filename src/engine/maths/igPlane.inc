namespace Gap {
namespace Math {

void igPlane::userRegister()
{
    setIntersectionFunction(_Meta, igAABox::getClassTypeSafe(), igPlaneIntersectAABox);
    setIntersectionFunction(_Meta, _Meta, igPlaneIntersectPlane);
    setIntersectionFunction(_Meta, igSphere::getClassTypeSafe(), igPlaneIntersectSphere);
    setContainsFunction(_Meta, igAABox::getClassMeta(), igPlaneContainsAABox);
    setContainsFunction(_Meta, _Meta, igPlaneContainsPlane);
    setContainsFunction(_Meta, igSphere::getClassMeta(), igPlaneContainsSphere);
    setExtendByFunction(_Meta, _Meta, igPlaneExtendByAnyVolume);
    setExtendByFunction(_Meta, igAABox::getClassMeta(), igPlaneExtendByAABox);
    setExtendByFunction(_Meta, igSphere::getClassMeta(), igPlaneExtendBySphere);
    setRayIntersectionFunction(_Meta, igPlaneIntersectRay);
    setContainsRayFunction(_Meta, igPlaneContainsRay);
    setExtendByRayFunction(_Meta, igPlaneExtendByRay);
    setContainsVecFunction(_Meta, igPlaneContainsVec);
    setExtendByVecFunction(_Meta, igPlaneExtendByVec);
    setTransformFunction(_Meta, igPlaneTransform);
    setEmptyFunction(_Meta, igPlaneEmpty);
    setIsEmptyFunction(_Meta, igPlaneIsEmpty);
    setGetCenterFunction(_Meta, igPlaneGetCenter);
}

void igPlane::transform(const igMatrix44f &matrix)
{
    igVec3f point;

    point.scale(_offset, _norm);
    _norm.transformVector(_norm, matrix);
    point.transformPoint(point, matrix);
    _norm.normalize();
    _offset = _norm.dot(point);
    _octant = _norm.getOctant();
}

bool igPlane::igPlaneIntersectAABox(const igVolume *planeVol, const igVolume *aaBoxVol)
{
    const igPlane *plane = (const igPlane *)planeVol;
    const igAABox *box = (const igAABox *)aaBoxVol;

    if (box->isEmpty()) {
        return false;
    }
    igVec3f corner;
    box->getCorner(plane->getNegativeOctant(), corner);
    return igPlaneContainsVec(plane, corner) == IG_MATH_CONTAINMENT_RESULTS_ALL;
}

bool igPlane::igPlaneIntersectSphere(const igVolume *planeVol, const igVolume *sphereVol)
{
    const igPlane *plane = (const igPlane *)planeVol;
    const igSphere *sphere = (const igSphere *)sphereVol;
    if (sphere->isEmpty()) {
        return false;
    }
    return plane->_norm.dot(sphere->_center) - plane->_offset <= sphere->_radius;
}

bool igPlane::igPlaneIntersectPlane(const igVolume *planeVol1, const igVolume *planeVol2)
{
    const igPlane *plane = (const igPlane *)planeVol1;
    const igPlane *other = (const igPlane *)planeVol2;
    igVec3f sum;
    sum.add(plane->_norm, other->_norm);
    if (sum.length2() < IGMINVALUE) {
        return 0.0f <= plane->_offset + other->_offset;
    }
    return true;
}

bool igPlane::igPlaneIntersectRay(const igVolume *planeVol, const igRay *ray)
{
    const igPlane *plane = (const igPlane *)planeVol;
    float distance = plane->_norm.dot(ray->_pos) - plane->_offset;
    if (distance <= 0.0f) {
        return true;
    }
    return distance + ray->_len * plane->_norm.dot(ray->_dir) <= 0.0f;
}

IG_MATH_CONTAINMENT_RESULTS igPlane::igPlaneContainsPlane(const igVolume *planeVol1, const igVolume *planeVol2)
{
    const igPlane *plane = (const igPlane *)planeVol1;
    const igPlane *other = (const igPlane *)planeVol2;
    float dot = plane->_norm.dot(other->_norm);
    if (igAbsf(dot - 1.0f) < IGMINVALUE) {
        return other->_offset > plane->_offset ? IG_MATH_CONTAINMENT_RESULTS_ALL : IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    if (igAbsf(1.0f + dot) < IGMINVALUE) {
        igVec3f point;
        point.scale(other->_offset, other->_norm);
        return igPlaneContainsVec(plane, point) ? IG_MATH_CONTAINMENT_RESULTS_ALL : IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    return IG_MATH_CONTAINMENT_RESULTS_PARTIAL;
}

IG_MATH_CONTAINMENT_RESULTS igPlane::igPlaneContainsAABox(const igVolume *planeVol, const igVolume *aaBoxVol)
{
    const igPlane *plane = (const igPlane *)planeVol;
    const igAABox *box = (const igAABox *)aaBoxVol;
    if (box->isEmpty()) {
        return IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    switch (plane->_octant) {
    case IG_MATH_SPATIAL_REGION_XN_YN_ZN:
        if (igPlaneContainsVec(plane, box->_min)) {
            return IG_MATH_CONTAINMENT_RESULTS_ALL;
        }
        return igPlaneContainsVec(plane, box->_max) ? IG_MATH_CONTAINMENT_RESULTS_PARTIAL : IG_MATH_CONTAINMENT_RESULTS_NONE;
    case IG_MATH_SPATIAL_REGION_XN_YN_ZP: {
        igVec3f outer(box->_min[0], box->_min[1], box->_max[2]);
        if (igPlaneContainsVec(plane, outer)) {
            return IG_MATH_CONTAINMENT_RESULTS_ALL;
        }
        igVec3f inner(box->_max[0], box->_max[1], box->_min[2]);
        return igPlaneContainsVec(plane, inner) ? IG_MATH_CONTAINMENT_RESULTS_PARTIAL : IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    case IG_MATH_SPATIAL_REGION_XN_YP_ZN: {
        igVec3f outer(box->_min[0], box->_max[1], box->_min[2]);
        if (igPlaneContainsVec(plane, outer)) {
            return IG_MATH_CONTAINMENT_RESULTS_ALL;
        }
        igVec3f inner(box->_max[0], box->_min[1], box->_max[2]);
        return igPlaneContainsVec(plane, inner) ? IG_MATH_CONTAINMENT_RESULTS_PARTIAL : IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    case IG_MATH_SPATIAL_REGION_XN_YP_ZP: {
        igVec3f outer(box->_min[0], box->_max[1], box->_max[2]);
        if (igPlaneContainsVec(plane, outer)) {
            return IG_MATH_CONTAINMENT_RESULTS_ALL;
        }
        igVec3f inner(box->_max[0], box->_min[1], box->_min[2]);
        return igPlaneContainsVec(plane, inner) ? IG_MATH_CONTAINMENT_RESULTS_PARTIAL : IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    case IG_MATH_SPATIAL_REGION_XP_YN_ZN: {
        igVec3f outer(box->_max[0], box->_min[1], box->_min[2]);
        if (igPlaneContainsVec(plane, outer)) {
            return IG_MATH_CONTAINMENT_RESULTS_ALL;
        }
        igVec3f inner(box->_min[0], box->_max[1], box->_max[2]);
        return igPlaneContainsVec(plane, inner) ? IG_MATH_CONTAINMENT_RESULTS_PARTIAL : IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    case IG_MATH_SPATIAL_REGION_XP_YN_ZP: {
        igVec3f outer(box->_max[0], box->_min[1], box->_max[2]);
        if (igPlaneContainsVec(plane, outer)) {
            return IG_MATH_CONTAINMENT_RESULTS_ALL;
        }
        igVec3f inner(box->_min[0], box->_max[1], box->_min[2]);
        return igPlaneContainsVec(plane, inner) ? IG_MATH_CONTAINMENT_RESULTS_PARTIAL : IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    case IG_MATH_SPATIAL_REGION_XP_YP_ZN: {
        igVec3f outer(box->_max[0], box->_max[1], box->_min[2]);
        if (igPlaneContainsVec(plane, outer)) {
            return IG_MATH_CONTAINMENT_RESULTS_ALL;
        }
        igVec3f inner(box->_min[0], box->_min[1], box->_max[2]);
        return igPlaneContainsVec(plane, inner) ? IG_MATH_CONTAINMENT_RESULTS_PARTIAL : IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    case IG_MATH_SPATIAL_REGION_XP_YP_ZP:
        if (igPlaneContainsVec(plane, box->_max)) {
            return IG_MATH_CONTAINMENT_RESULTS_ALL;
        }
        return igPlaneContainsVec(plane, box->_min) ? IG_MATH_CONTAINMENT_RESULTS_PARTIAL : IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    return IG_MATH_CONTAINMENT_RESULTS_NONE;
}

IG_MATH_CONTAINMENT_RESULTS igPlane::igPlaneContainsSphere(const igVolume *planeVol, const igVolume *sphereVol)
{
    const igPlane *plane = (const igPlane *)planeVol;
    const igSphere *sphere = (const igSphere *)sphereVol;
    if (sphere->isEmpty()) {
        return IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    float distance = plane->_norm.dot(sphere->_center) - plane->_offset;
    if (distance <= -sphere->_radius) {
        return IG_MATH_CONTAINMENT_RESULTS_ALL;
    }
    return distance <= sphere->_radius ? IG_MATH_CONTAINMENT_RESULTS_PARTIAL : IG_MATH_CONTAINMENT_RESULTS_NONE;
}

IG_MATH_CONTAINMENT_RESULTS igPlane::igPlaneContainsRay(const igVolume *planeVol, const igRay *ray)
{
    const igPlane *plane = (const igPlane *)planeVol;
    igVec3f end;
    end.add(ray->_pos, ray->_dir);
    bool startInside = igPlaneContainsVec(plane, ray->_pos) == IG_MATH_CONTAINMENT_RESULTS_ALL;
    bool endInside = igPlaneContainsVec(plane, end) == IG_MATH_CONTAINMENT_RESULTS_ALL;
    if (startInside && endInside) {
        return IG_MATH_CONTAINMENT_RESULTS_ALL;
    }
    if (startInside || endInside) {
        return IG_MATH_CONTAINMENT_RESULTS_PARTIAL;
    }
    return IG_MATH_CONTAINMENT_RESULTS_NONE;
}

IG_MATH_CONTAINMENT_RESULTS igPlane::igPlaneContainsVec(const igVolume *planeVol, const igVec3f &point)
{
    const igPlane *plane = (const igPlane *)planeVol;
    return plane->_norm.dot(point) - plane->_offset <= 0.0f ? IG_MATH_CONTAINMENT_RESULTS_ALL
                                                            : IG_MATH_CONTAINMENT_RESULTS_NONE;
}

void igPlane::igPlaneExtendByVec(igVolume *planeVol, const igVec3f &point)
{
    igPlane *plane = (igPlane *)planeVol;
    float distance = point.dot(plane->_norm);
    if (plane->_offset < distance) {
        plane->_offset = distance;
    }
}

void igPlane::igPlaneExtendByAnyVolume(igVolume *planeVol, const igVolume *anything)
{
}

void igPlane::igPlaneExtendByAABox(igVolume *planeVol, const igVolume *aaBoxVol)
{
    const igAABox *box = (const igAABox *)aaBoxVol;
    igVec3f corners[8];

    if (!box->isEmpty()) {
        box->getCorners(corners);
        planeVol->extendBy(corners, 8);
    }
}

void igPlane::igPlaneExtendBySphere(igVolume *planeVol, const igVolume *sphereVol)
{
    const igPlane *plane = (const igPlane *)planeVol;
    const igSphere *sphere = (const igSphere *)sphereVol;
    if (!sphere->isEmpty()) {
        igVec3f point;
        point.addScaled(sphere->_center, sphere->_radius, plane->_norm);
        igPlaneExtendByVec(planeVol, point);
    }
}

void igPlane::igPlaneExtendByRay(igVolume *planeVol, const igRay *ray)
{
    igVec3f end;
    ray->getEndPoint(end);
    igPlaneExtendByVec(planeVol, ray->_pos);
    igPlaneExtendByVec(planeVol, end);
}

void igPlane::igPlaneTransform(igVolume *planeVol, const igMatrix44f &matrix)
{
    ((igPlane *)planeVol)->transform(matrix);
}

void igPlane::igPlaneEmpty(igVolume *planeVol)
{

}

bool igPlane::igPlaneIsEmpty(const igVolume *planeVol)
{
    return false;
}

/* A plane has no middle: its point nearest the origin is given. */
void igPlane::igPlaneGetCenter(const igVolume *planeVol, igVec3f &c)
{
    const igPlane *plane = (const igPlane *)planeVol;
    c.scale(plane->_offset, plane->_norm);
}
}
}
