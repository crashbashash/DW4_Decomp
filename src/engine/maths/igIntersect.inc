/* Why a ray misses a triangle: it meets a side that does not count or runs along it, it ends before or starts behind it, or
 * it passes beside it. The callers only ask for a negative number. */
#define MISS_SIDE -2.0f
#define MISS_LENGTH -3.0f
#define MISS_TRIANGLE -4.0f

static inline bool nearlyZero(float value) { return value >= -IGMINVALUE && value <= IGMINVALUE; }

namespace Gap {
namespace Math {

float igIntersect::intersectRay(const igRay *ray, const igVec3f &v0, const igVec3f &v1, const igVec3f &v2, igVec3f &pt,
                                igVec3f &norm, unsigned int sides)
{
    igVec3f edge1, edge2;
    edge1.subtract(v1, v0);
    edge2.subtract(v2, v0);
    norm.cross(edge1, edge2);
    norm.normalize();
    float denominator = norm.dot(ray->_dir);
    if (sides != igRay::BOTH_SIDES) {
        if ((igIsPositivef(denominator) && sides == igRay::FRONT_SIDE) ||
            (igIsNegativef(denominator) && sides == igRay::BACK_SIDE) ||
            nearlyZero(denominator) || denominator != denominator) {
            return MISS_SIDE;
        }
    }
    /* where the ray meets the triangle's plane */
    float distance = -norm.dot(ray->_pos - v0) / denominator;
    if (igIsNegativef(distance) || distance > ray->_len) {
        return MISS_LENGTH;
    }
    float step = distance * ray->_dir[0];
    pt[0] = ray->_pos.vec[0] + step;
    step = distance * ray->_dir[1];
    pt[1] = ray->_pos.vec[1] + step;
    step = distance * ray->_dir[2];
    pt[2] = ray->_pos.vec[2] + step;
    /* That point is in the triangle when it is on the same side of all three edges. */
    igVec3f to0, to1, to2;
    to0.subtract(v0, pt);
    to1.subtract(v1, pt);
    to2.subtract(v2, pt);
    igVec3f cross01, cross12, cross20;
    cross01.cross(to0, to1);
    cross12.cross(to1, to2);
    cross20.cross(to2, to0);
    float side01 = cross01.dot(norm);
    float side12 = cross12.dot(norm);
    float side20 = cross20.dot(norm);
    if ((igIsNegativef(side01) & igIsNegativef(side12) & igIsNegativef(side20)) ||
        (igIsPositivef(side01) & igIsPositivef(side12) & igIsPositivef(side20))) {
        return distance;
    }
    return MISS_TRIANGLE;
}
}
}
