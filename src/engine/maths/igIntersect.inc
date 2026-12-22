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
            return -2.0f;
        }
    }
    float distance = -norm.dot(ray->_pos - v0) / denominator;
    if (igIsNegativef(distance) || distance > ray->_len) {
        return -3.0f;
    }
    float step = distance * ray->_dir[0];
    pt[0] = ray->_pos.vec[0] + step;
    step = distance * ray->_dir[1];
    pt[1] = ray->_pos.vec[1] + step;
    step = distance * ray->_dir[2];
    pt[2] = ray->_pos.vec[2] + step;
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
    return -4.0f;
}
}
}
