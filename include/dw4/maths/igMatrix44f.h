#ifndef DW4_IGMATRIX44F_H
#define DW4_IGMATRIX44F_H

#include "dw4/maths/igVec4f.h"

class igQuaternionf;
class igResult;

/* The functions by their symbols, for the code whose matrices are still sixteen floats (row-major, the translation in
 * elements 12-14). */
extern "C" {
void igMatrix44f_MakeIdentity(float *matrix);
void igMatrix44f_GetTranslation(const float *matrix, float *vector);
void igMatrix44f_SetTranslation(float *matrix, const float *vector);
void igMatrix44f_CopyMatrix(float *destination, const float *source);
void igMatrix44f_Multiply(float *product, const float *a, const float *b);
void igMatrix44f_PreMultiply(float *matrix, const float *a);
igResult igMatrix44f_Invert(float *inverse, const float *matrix);
}

/* Alchemy's 4x4 float matrix. */
struct igMatrix44f {
    float m[16];

    igMatrix44f() { makeIdentity(); }
    /* The matrix as it lies in memory: the parameter only chooses this constructor. */
    igMatrix44f(int unused) {}
    igMatrix44f(const igVec4f &row1, const igVec4f &row2, const igVec4f &row3, const igVec4f &row4) {
        set(row1, row2, row3, row4);
    }
    igMatrix44f(const igMatrix44f &other) { copyMatrix(m, other.m); }
    igMatrix44f &operator=(const igMatrix44f &other) {
        copyMatrix(m, other.m);
        return *this;
    }
    void set(const igVec4f &row1, const igVec4f &row2, const igVec4f &row3, const igVec4f &row4);
    /* The identity with `translation` in its last row. */
    void makeTranslation(const igVec3f &translation);
    /* Moves the translation by `vector` in the matrix's own axes. */
    void preTranslation(const igVec3f &vector);
    /* Moves the matrix by `vector` in the space it maps into, scaled by each row's w. */
    void postTranslation(const igVec3f &vector);
    /* The identity with `scale` on the diagonal. */
    void makeScale(const igVec3f &scale);
    /* Scales the first three rows by the three components of `scale`. */
    void preScale(const igVec3f &scale);
    /* Scales the first three columns by the three components of `scale`. */
    void postScale(const igVec3f &scale);
    /* The rotations by `radians` about the unit vector `axis`. */
    void makeRotationRadians(const float radians, const igVec3f &axis);
    /* The rotation about x, then y, then z. */
    void makeRotationRadians(const float radiansX, const float radiansY, const float radiansZ);
    /* The same rotations, leaving the fourth row and column. */
    void setRotationRadians(const float radians, const igVec3f &axis);
    void setRotationRadians(const float radiansX, const float radiansY, const float radiansZ);
    /* The rotation's angles about x, y and z. */
    void getRotationRadians(float &radiansX, float &radiansY, float &radiansZ) const;
    /* Rotates before the matrix, or after it. */
    void preRotationRadians(const float radians, const igVec3f &axis);
    void postRotationRadians(const float radians, const igVec3f &axis);
    void postRotation(const float degrees, const igVec3f &axis) { postRotationRadians(igDegreesToRadiansf(degrees),
                      axis); }
    /* The rotation matrix of a quaternion of any length. */
    void makeQuaternion(const igQuaternionf &quaternion);
    /* The same rotation, leaving the fourth row and column. */
    void setQuaternion(const igQuaternionf &quaternion);
    /* The orthographic projection of the box with the given faces. */
    void makeOrthographicProjection(const float left, const float right, const float bottom, const float top,
                                    const float zNear, const float zFar);
    /* The perspective projection whose near plane has the given sides. */
    void makePerspectiveProjection(const float left, const float right, const float bottom, const float top,
                                   const float zNear, const float zFar);
    /* The perspective projection of a field of view; the horizontal one is worked out when it is negative, else the
     * vertical one. */
    void makePerspectiveProjectionRadians(float hfovRad, float vfovRad, const float aspect, const float zNear,
                                          const float zFar);
    /* The sides of a perspective projection's near plane and its depths. */
    void getFrustumParameters(float &frustumLeft, float &frustumRight, float &frustumBottom, float &frustumTop,
                              float &frustumNear, float &frustumFar);
    /* The view from `eye` to `point`. */
    void makeLookAt(const igVec3f &eye, const igVec3f &point, const igVec3f &up);
    /* The inverse of a rotation-and-translation matrix: the transposed rotation and the translation
     * taken back through it. */
    igResult invertOrthonormal(const igMatrix44f &matrix);
    static float determinant(const igMatrix44f &matrix);
    /* Rotates vectors by the matrix's upper 3x3. */
    void transformVectors(igVec3f *vectorsIn, igVec3f *vectorsOut, unsigned int count) const;
    /* Transforms points by the matrix and divides by w. */
    void transformPoints(igVec3f *pointsIn, igVec3f *pointsOut, unsigned int count) const;
    /* Writes the adjugate (the transposed cofactors) of `in` to `out`. */
    void adjoint(const igMatrix44f &in, igMatrix44f &out);
    void makeIdentity();
    /* Transposes the matrix in place. */
    void transpose();
    /* Fails when the matrix is singular. */
    igResult invert(const igMatrix44f &matrix);
    /* The last row, but for its w. */
    void setTranslation(const igVec3f &translation);
    void getTranslation(igVec3f &translation) const;
    /* matrix1 * matrix2; either may be this matrix. */
    void multiply(const igMatrix44f &matrix1, const igMatrix44f &matrix2);
    /* `matrix` * this matrix. */
    void multiply(const igMatrix44f &matrix);
    /* The product of three matrices known to be 16-byte aligned. */
    void multiplyAlignedPs2(const igMatrix44f &matrix1, const igMatrix44f &matrix2);
private:
    static void copyMatrix(float *destination, const float *source);
};

#endif
