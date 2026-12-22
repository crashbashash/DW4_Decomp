#ifndef DW4_IGVEC3F_H
#define DW4_IGVEC3F_H

#include <math.h>
#include "dw4/maths/igMath.h"

/* Alchemy's three-float vector, also used as an RGB colour: an array of three floats with inline
 * accessors (Alchemy 5.0 kit, igMath/igVec3f.h). Returning one by value runs its copy constructor. */
class igVec3f {
public:
    float vec[3];

    /* The factor is taken by reference: a literal factor is read from its own .data constant. */
    igVec3f operator*(const float &t) const { return igVec3f(vec[0] * t, vec[1] * t, vec[2] * t); }
    igVec3f operator+(const igVec3f &vector) const {
        return igVec3f(vec[0] + vector.vec[0], vec[1] + vector.vec[1], vec[2] + vector.vec[2]);
    }
    igVec3f operator-(const igVec3f &vector) const {
        return igVec3f(vec[0] - vector.vec[0], vec[1] - vector.vec[1], vec[2] - vector.vec[2]);
    }
    igVec3f operator-() const { return igVec3f(-vec[0], -vec[1], -vec[2]); }
    igVec3f &operator+=(const igVec3f &vector) {
        vec[0] += vector.vec[0];
        vec[1] += vector.vec[1];
        vec[2] += vector.vec[2];
        return *this;
    }
    igVec3f &operator-=(const igVec3f &vector) {
        vec[0] -= vector.vec[0];
        vec[1] -= vector.vec[1];
        vec[2] -= vector.vec[2];
        return *this;
    }
    igVec3f &operator*=(const float &t) {
        vec[0] *= t;
        vec[1] *= t;
        vec[2] *= t;
        return *this;
    }
    igVec3f &operator=(const igVec3f &vector) {
        vec[0] = vector.vec[0];
        vec[1] = vector.vec[1];
        vec[2] = vector.vec[2];
        return *this;
    }
    bool operator==(const igVec3f &vector) const {
        return (vec[0] == vector.vec[0]) && (vec[1] == vector.vec[1]) && (vec[2] == vector.vec[2]);
    }
    bool operator!=(const igVec3f &vector) const {
        return (vec[0] != vector.vec[0]) || (vec[1] != vector.vec[1]) || (vec[2] != vector.vec[2]);
    }
    float &operator[](int idx) { return vec[idx]; }
    float operator[](int idx) const { return vec[idx]; }

    igVec3f() {}
    igVec3f(const igVec3f &vector) { set(vector); }
    igVec3f(float x, float y, float z) { set(x, y, z); }

    void set(const igVec3f &vector) {
        vec[0] = vector.vec[0];
        vec[1] = vector.vec[1];
        vec[2] = vector.vec[2];
    }
    void set(float x, float y, float z) {
        vec[0] = x;
        vec[1] = y;
        vec[2] = z;
    }
    void set(const float *vector) {
        vec[0] = vector[0];
        vec[1] = vector[1];
        vec[2] = vector[2];
    }
    void add(const igVec3f &vector) {
        vec[0] += vector.vec[0];
        vec[1] += vector.vec[1];
        vec[2] += vector.vec[2];
    }
    void subtract(const igVec3f &vector1, const igVec3f &vector2) {
        vec[0] = vector1.vec[0] - vector2.vec[0];
        vec[1] = vector1.vec[1] - vector2.vec[1];
        vec[2] = vector1.vec[2] - vector2.vec[2];
    }
    void subtract(const igVec3f &vector) {
        vec[0] -= vector.vec[0];
        vec[1] -= vector.vec[1];
        vec[2] -= vector.vec[2];
    }
    void negate() {
        vec[0] = -vec[0];
        vec[1] = -vec[1];
        vec[2] = -vec[2];
    }
    /* Component-wise product in place. */
    void multiply(const igVec3f &vector) {
        vec[0] *= vector.vec[0];
        vec[1] *= vector.vec[1];
        vec[2] *= vector.vec[2];
    }
    float dot(const igVec3f &vector) const {
        return vec[0] * vector.vec[0] + vec[1] * vector.vec[1] + vec[2] * vector.vec[2];
    }
    void scale(const float scalar) {
        vec[0] *= scalar;
        vec[1] *= scalar;
        vec[2] *= scalar;
    }
    void scale(const float scalar, const igVec3f &vector) {
        vec[0] = scalar * vector.vec[0];
        vec[1] = scalar * vector.vec[1];
        vec[2] = scalar * vector.vec[2];
    }
    void addScaled(const igVec3f &vector1, float scalar, const igVec3f &vector2) {
        vec[0] = vector1.vec[0] + scalar * vector2.vec[0];
        vec[1] = vector1.vec[1] + scalar * vector2.vec[1];
        vec[2] = vector1.vec[2] + scalar * vector2.vec[2];
    }
    void addScaled(const float scalar, const igVec3f &vector) {
        vec[0] += scalar * vector.vec[0];
        vec[1] += scalar * vector.vec[1];
        vec[2] += scalar * vector.vec[2];
    }
    void combine(float scalar1, const igVec3f &vector1, float scalar2, const igVec3f &vector2) {
        vec[0] = scalar1 * vector1.vec[0] + scalar2 * vector2.vec[0];
        vec[1] = scalar1 * vector1.vec[1] + scalar2 * vector2.vec[1];
        vec[2] = scalar1 * vector1.vec[2] + scalar2 * vector2.vec[2];
    }
    void add(const igVec3f &vector1, const igVec3f &vector2) {
        vec[0] = vector1.vec[0] + vector2.vec[0];
        vec[1] = vector1.vec[1] + vector2.vec[1];
        vec[2] = vector1.vec[2] + vector2.vec[2];
    }
    void makeMin(const igVec3f &vector) {
        if (vec[0] > vector.vec[0]) vec[0] = vector.vec[0];
        if (vec[1] > vector.vec[1]) vec[1] = vector.vec[1];
        if (vec[2] > vector.vec[2]) vec[2] = vector.vec[2];
    }
    void makeMax(const igVec3f &vector) {
        if (vec[0] < vector.vec[0]) vec[0] = vector.vec[0];
        if (vec[1] < vector.vec[1]) vec[1] = vector.vec[1];
        if (vec[2] < vector.vec[2]) vec[2] = vector.vec[2];
    }
    float length2() const { return vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2]; }
    float distance2(const igVec3f &vector) const {
        return (vec[0] - vector.vec[0]) * (vec[0] - vector.vec[0]) +
               (vec[1] - vector.vec[1]) * (vec[1] - vector.vec[1]) +
               (vec[2] - vector.vec[2]) * (vec[2] - vector.vec[2]);
    }
    float length() const { return sqrtf(length2()); }
    float distance(const igVec3f &vector) const { return sqrtf(distance2(vector)); }
    float normalize() {
        const float t = length();
        scale(1.0f / t);
        return t;
    }
    /* The cross product of two vectors, or of this one with another. */
    void cross(const igVec3f &vector1, const igVec3f &vector2);
    void cross(const igVec3f &vector);
    /* `vector` through the matrix's upper 3x3. */
    void transformVector(const igVec3f &vector, const igMatrix44f &matrix);
    /* `point` through the whole matrix, divided by the resulting w. */
    void transformPoint(const igVec3f &point, const igMatrix44f &matrix);
    /* The point at `ratio` on the cubic Bezier curve from p1 to p4 with the control points p2 and p3. */
    void bezierInterpolate(float ratio, const igVec3f &p1, const igVec3f &p2, const igVec3f &p3, const igVec3f &p4);
    void lerp(const float scalar, const igVec3f &vector1, const igVec3f &vector2);
    IG_MATH_SPATIAL_REGION getOctant() const;
};

extern "C" {
/* Parses three floats from `text`, by `format` when given; nonzero on success. */
bool igConvertString_Vec3f(const char *text, float *vector, const char *format);
/* igVec3f's transformVector and transformPoint by their symbols, for the code whose vectors are still float arrays. */
void igVec3f_TransformVector(float *out, const float *v, const float *matrix);
void igVec3f_TransformPoint(float *out, const float *v, const float *matrix);
}

#endif
