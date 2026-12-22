namespace Gap {
namespace Math {

void igSphere::userRegister()
{
    setIntersectionFunction(_Meta, igAABox::getClassTypeSafe(), igSphereIntersectAABox);
    setIntersectionFunction(_Meta, igPlane::getClassTypeSafe(), igSphereIntersectPlane);
    setIntersectionFunction(_Meta, _Meta, igSphereIntersectSphere);
    setContainsFunction(_Meta, igAABox::getClassMeta(), igSphereContainsAABox);
    setContainsFunction(_Meta, igPlane::getClassMeta(), igSphereContainsPlane);
    setContainsFunction(_Meta, _Meta, igSphereContainsSphere);
    setExtendByFunction(_Meta, igAABox::getClassMeta(), igSphereExtendByAABox);
    setExtendByFunction(_Meta, _Meta, igSphereExtendBySphere);
    setRayIntersectionFunction(_Meta, igSphereIntersectRay);
    setContainsRayFunction(_Meta, igSphereContainsRay);
    setExtendByRayFunction(_Meta, igSphereExtendByRay);
    setContainsVecFunction(_Meta, igSphereContainsVec);
    setExtendByVecFunction(_Meta, igSphereExtendByVec);
    setTransformFunction(_Meta, igSphereTransform);
    setEmptyFunction(_Meta, igSphereEmpty);
    setIsEmptyFunction(_Meta, igSphereIsEmpty);
    setGetCenterFunction(_Meta, igSphereGetCenter);
}

void igSphere::transform(const igMatrix44f &matrix)
{
    if (isEmpty()) {
        return;
    }
    igVec3f rowX(matrix.mat[0][0], matrix.mat[0][1], matrix.mat[0][2]);
    igVec3f rowY(matrix.mat[1][0], matrix.mat[1][1], matrix.mat[1][2]);
    igVec3f rowZ(matrix.mat[2][0], matrix.mat[2][1], matrix.mat[2][2]);
    float scaleX = rowX.length2();
    float scaleY = rowY.length2();
    float scaleZ = rowZ.length2();
    float maxScale;
    if (scaleX > scaleY && scaleX > scaleZ) {
        maxScale = scaleX;
    } else if (scaleY > scaleZ) {
        maxScale = scaleY;
    } else {
        maxScale = scaleZ;
    }
    _radius *= sqrtf(maxScale);
    _center.transformPoint(_center, matrix);
}

bool igSphere::igSphereIntersectAABox(const igVolume *sphereVol, const igVolume *aaBoxVol)
{
    const igSphere *sphere = (const igSphere *)sphereVol;
    const igAABox *box = (const igAABox *)aaBoxVol;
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
        } else if (!(c <= box->_max[i])) {
            float s = c - box->_max[i];
            dist += s * s;
        }
    }
    return dist <= sphere->_radius * sphere->_radius;
}

bool igSphere::igSphereIntersectPlane(const igVolume *sphereVol, const igVolume *planeVol)
{
    const igSphere *sphere = (const igSphere *)sphereVol;
    const igPlane *plane = (const igPlane *)planeVol;
    if (sphere->isEmpty()) {
        return false;
    }
    return 0.0f <= sphere->_radius + plane->_offset - sphere->_center.dot(plane->_norm);
}

bool igSphere::igSphereIntersectSphere(const igVolume *sphereVol1, const igVolume *sphereVol2)
{
    const igSphere *a = (const igSphere *)sphereVol1;
    const igSphere *b = (const igSphere *)sphereVol2;
    if (a->isEmpty() || b->isEmpty()) {
        return false;
    }
    float r = a->_radius + b->_radius;
    return a->_center.distance2(b->_center) <= r * r;
}

bool igSphere::igSphereIntersectRay(const igVolume *sphereVol, const igRay *ray)
{
    const igSphere *sphere = (const igSphere *)sphereVol;
    if (sphere->isEmpty()) {
        return false;
    }
    float radiusSq = sphere->_radius * sphere->_radius;
    igVec3f toCenter;
    toCenter.subtract(sphere->_center, ray->_pos);
    float along = toCenter.dot(ray->_dir);
    float discriminant = radiusSq + along * along - toCenter[0] * toCenter[0] - toCenter[1] * toCenter[1] -
                         toCenter[2] * toCenter[2];
    if (discriminant < 0.0f) {
        return false;
    }
    float t, root;
    root = sqrtf(discriminant);
    t = along - root;
    if (0.0f <= t && t <= ray->_len) {
        return true;
    }
    t = along + root;
    if (0.0f <= t && t <= ray->_len) {
        return true;
    }
    return false;
}

IG_MATH_CONTAINMENT_RESULTS igSphere::igSphereContainsPlane(const igVolume *sphereVol, const igVolume *planeVol)
{
    const igSphere *sphere = (const igSphere *)sphereVol;
    if (sphere->isEmpty()) {
        return IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    return planeVol->intersect(sphereVol) ? IG_MATH_CONTAINMENT_RESULTS_PARTIAL : IG_MATH_CONTAINMENT_RESULTS_NONE;
}

IG_MATH_CONTAINMENT_RESULTS igSphere::igSphereContainsAABox(const igVolume *sphereVol, const igVolume *aaBoxVol)
{
    const igSphere *sphere = (const igSphere *)sphereVol;
    const igAABox *box = (const igAABox *)aaBoxVol;
    if (sphere->isEmpty()) {
        return IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    float radiusSq = sphere->_radius * sphere->_radius;
    igVec3f toMin;
    igVec3f toMax;
    toMin.subtract(sphere->_center, box->_min);
    toMax.subtract(sphere->_center, box->_max);
    toMin.multiply(toMin);
    toMax.multiply(toMax);
    igVec3f farthest(toMin);
    farthest.makeMax(toMax);
    if (farthest[0] + farthest[1] + farthest[2] <= radiusSq) {
        return IG_MATH_CONTAINMENT_RESULTS_ALL;
    }
    toMin.makeMin(toMax);
    if (radiusSq < toMin[0] + toMin[1] + toMin[2]) {
        return IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    return IG_MATH_CONTAINMENT_RESULTS_PARTIAL;
}

IG_MATH_CONTAINMENT_RESULTS igSphere::igSphereContainsSphere(const igVolume *sphereVol1, const igVolume *sphereVol2)
{
    const igSphere *a = (const igSphere *)sphereVol1;
    const igSphere *b = (const igSphere *)sphereVol2;
    if (a->isEmpty()) {
        return IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    float distSq = a->_center.distance2(b->_center);
    if (b->_radius <= a->_radius && distSq <= (a->_radius - b->_radius) * (a->_radius - b->_radius)) {
        return IG_MATH_CONTAINMENT_RESULTS_ALL;
    }
    if (distSq <= (a->_radius + b->_radius) * (a->_radius + b->_radius)) {
        return IG_MATH_CONTAINMENT_RESULTS_PARTIAL;
    }
    return IG_MATH_CONTAINMENT_RESULTS_NONE;
}

IG_MATH_CONTAINMENT_RESULTS igSphere::igSphereContainsRay(const igVolume *sphereVol, const igRay *ray)
{
    const igSphere *sphere = (const igSphere *)sphereVol;
    if (sphere->isEmpty()) {
        return IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    bool startInside = sphere->contains(ray->_pos) != IG_MATH_CONTAINMENT_RESULTS_NONE;
    igVec3f end;
    ray->getEndPoint(end);
    bool endInside = sphere->contains(end) != IG_MATH_CONTAINMENT_RESULTS_NONE;
    if (startInside && endInside) {
        return IG_MATH_CONTAINMENT_RESULTS_ALL;
    }
    if (startInside || endInside || sphere->intersect(ray)) {
        return IG_MATH_CONTAINMENT_RESULTS_PARTIAL;
    }
    return IG_MATH_CONTAINMENT_RESULTS_NONE;
}

IG_MATH_CONTAINMENT_RESULTS igSphere::igSphereContainsVec(const igVolume *sphereVol, const igVec3f &point)
{
    const igSphere *sphere = (const igSphere *)sphereVol;
    if (sphere->isEmpty()) {
        return IG_MATH_CONTAINMENT_RESULTS_NONE;
    }
    if (sphere->_center.distance2(point) <= sphere->_radius * sphere->_radius) {
        return IG_MATH_CONTAINMENT_RESULTS_ALL;
    }
    return IG_MATH_CONTAINMENT_RESULTS_NONE;
}

void igSphere::igSphereExtendByAABox(igVolume *sphereVol, const igVolume *aaBoxVol)
{
    igSphere *sphere = (igSphere *)sphereVol;
    const igAABox *box = (const igAABox *)aaBoxVol;
    igVec3f corners[8];
    if (box->isEmpty()) {
        return;
    }
    if (sphere->isEmpty()) {
        box->getCenter(sphere->_center);
        sphere->_radius = sphere->_center.distance(box->_max);
    } else {
        box->getCorners(corners);
        sphere->extendBy(corners, 8);
    }
}

void igSphere::igSphereExtendBySphere(igVolume *sphereVol1, const igVolume *sphereVol2)
{
    igSphere *sphere = (igSphere *)sphereVol1;
    const igSphere *other = (const igSphere *)sphereVol2;
    float otherRadius;
    float distSq, dist, radiusDiff;
    if (other->isEmpty()) {
        return;
    }
    if (sphere->isEmpty()) {
        sphere->_center = other->_center;
        sphere->_radius = other->_radius;
        return;
    }
    otherRadius = other->_radius;
    igVec3f diff;
    diff.subtract(sphere->_center, other->_center);
    distSq = diff.length2();
    if (distSq <= IGMINVALUE) {
        sphere->_radius = sphere->_radius > otherRadius ? sphere->_radius : otherRadius;
        return;
    }
    radiusDiff = sphere->_radius - otherRadius;
    if (distSq < radiusDiff * radiusDiff) {
        if (otherRadius > sphere->_radius) {
            sphere->_center = other->_center;
            sphere->_radius = other->_radius;
        }
        return;
    }
    dist = sqrtf(distSq);
    diff.scale(1.0f / dist);
    igVec3f nearPoint;
    nearPoint.addScaled(sphere->_center, sphere->_radius, diff);
    igVec3f farPoint;
    farPoint.addScaled(other->_center, -otherRadius, diff);
    sphere->_center.combine(0.5f, nearPoint, 0.5f, farPoint);
    sphere->_radius = 0.5f * (dist + sphere->_radius + other->_radius);
}

void igSphere::igSphereExtendByRay(igVolume *sphereVol, const igRay *ray)
{
    igSphere *sphere = (igSphere *)sphereVol;
    igVec3f end;
    sphere->extendBy(ray->_pos);
    ray->getEndPoint(end);
    sphere->extendBy(end);
}

void igSphere::igSphereExtendByVec(igVolume *sphereVol, const igVec3f &point)
{
    igSphere *sphere = (igSphere *)sphereVol;
    if (sphere->isEmpty()) {
        sphere->_center = point;
        sphere->_radius = 0.0f;
        return;
    }
    float distSq = sphere->_center.distance2(point);
    if (distSq <= sphere->_radius * sphere->_radius) {
        return;
    }
    float dist = sqrtf(distSq);
    igVec3f dir;
    dir.subtract(sphere->_center, point);
    dir.scale(sphere->_radius / dist);
    igVec3f nearPoint;
    nearPoint.add(sphere->_center, dir);
    sphere->_center.combine(0.5f, nearPoint, 0.5f, point);
    sphere->_radius = 0.5f * (dist + sphere->_radius);
}

void igSphere::igSphereTransform(igVolume *sphereVol, const igMatrix44f &matrix)
{
    ((igSphere *)sphereVol)->transform(matrix);
}

void igSphere::igSphereEmpty(igVolume *sphereVol)
{
    ((igSphere *)sphereVol)->_radius = -1.0f;
}

bool igSphere::igSphereIsEmpty(const igVolume *sphereVol)
{
    return ((const igSphere *)sphereVol)->isEmpty();
}

void igSphere::igSphereGetCenter(const igVolume *sphereVol, igVec3f &c)
{
    c = ((const igSphere *)sphereVol)->_center;
}
}
}
