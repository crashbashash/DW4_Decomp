#ifndef DW4_IGMATRIX44F_H
#define DW4_IGMATRIX44F_H

#include "dw4/maths/igVec4f.h"

class igQuaternionf;
class igResult;

extern "C" {
void igMatrix44f_SetIdentity(float *matrix);
void igMatrix44f_FromRows(float *matrix, const igVec4f *row0, const igVec4f *row1, const igVec4f *row2,
                  const igVec4f *row3);
/* The matrices are 16 floats, row-major, translation in elements 12-14. */
void igMatrix44f_GetTranslation(const float *matrix, float *vector);
/* Sets elements 12-14 to `vector`, leaving the rest. */
void igMatrix44f_SetTranslation(float *matrix, const float *vector);
/* The identity with `translation` in elements 12-14. */
void igMatrix44f_FromTranslation(float *matrix, const igVec3f &translation);
void igMatrix44f_MakeEulerRotation(float *matrix, float x, float y, float z);
void igMatrix44f_SetEulerRotation(float *m, float x, float y, float z);
/* Reads the matrix's rotation back as Euler angles, one per output. */
void igMatrix44f_GetEulerAngles(const float *matrix, float *x, float *y, float *z);
void igMatrix44f_SetQuaternion(float *m, const igQuaternionf &quaternion);
void igMatrix44f_MakePerspective(float *matrix, float fovX, float fovY, float aspect, float zNear, float zFar);
void igMatrix44f_MakeLookAt(float *matrix, const float *eye, const float *center, const float *up);
void igMatrix44f_Copy(float *destination, const float *source);
void igMatrix44f_Multiply(float *product, const float *a, const float *b);
/* The same product for three matrices known to be 16-byte aligned. */
void igMatrix44f_MultiplyAligned(float *product, const float *a, const float *b);
void igMatrix44f_PreMultiply(float *matrix, const float *a);
void igMatrix44f_PreRotateAxisAngle(float *matrix, const float *axis, float angle);
/* Rotates the matrix by `angle` radians about `axis` after its own transform. */
void igMatrix44f_PostRotateAxisAngle(float *matrix, const float *axis, float angle);
/* Moves the translation by `translation` expressed in the matrix's own axes. */
void igMatrix44f_TranslateLocal(float *matrix, const igVec3f &translation);
/* Moves the matrix by `translation` in the space it maps into, scaled by each row's w. */
void igMatrix44f_TranslateWorld(float *matrix, const igVec3f &translation);
float igMatrix44f_Determinant(const float *matrix);
/* Fails when the matrix is singular. */
igResult igMatrix44f_Invert(float *inverse, const float *matrix);
/* The inverse of a rotation-and-translation matrix: the transposed rotation and the translation
 * taken back through it. */
igResult igMatrix44f_InvertOrthonormal(float *inverse, const float *matrix);
/* Rotates count packed three-float vectors by the matrix's upper 3x3. */
void igMatrix44f_TransformVectors(const float *matrix, const float *vectors, float *results, unsigned int count);
/* Transforms count packed three-float points by the matrix and divides by w. */
void igMatrix44f_TransformPoints(const float *matrix, const float *points, float *results, unsigned int count);
/* The rotation matrix of a quaternion of any length. */
void igMatrix44f_MakeQuaternion(float *matrix, const igQuaternionf &quaternion);
/* The rotation by `radians` about the unit vector `axis`. */
void igMatrix44f_MakeAxisAngleRotation(float *matrix, const float *axis, float radians);
/* The orthographic projection of the box with the given faces. */
void igMatrix44f_MakeOrthographic(float *matrix, float left, float right, float bottom, float top, float zNear, float zFar);
/* The faces of a frustum projection's near plane and its depths. */
void igMatrix44f_GetFrustumParameters(const float *matrix, float *left, float *right, float *bottom, float *top, float *zNear, float *zFar);
/* Transposes the matrix in place. */
void igMatrix44f_Transpose(float *matrix);
/* The identity with `scale` on the diagonal. */
void igMatrix44f_MakeScale(float *matrix, const float *scale);
/* Scales the first three rows by the three components of `scale`. */
void igMatrix44f_PreScale(float *matrix, const float *scale);
/* Scales the first three columns by the three components of `scale`. */
void igMatrix44f_PostScale(float *matrix, const igVec3f &scale);
/* The frustum projection with the given left, right, bottom, top, near and far planes. */
void igMatrix44f_MakeFrustum(float *matrix, float left, float right, float bottom, float top, float nearPlane, float farPlane);
}

/* Alchemy's 4x4 float matrix. Its constructors are the library's out-of-line identity and
 * four-row setters. */
struct igMatrix44f {
    float m[16];

    igMatrix44f() { igMatrix44f_SetIdentity(m); }
    igMatrix44f(const igVec4f &row0, const igVec4f &row1, const igVec4f &row2, const igVec4f &row3) {
        igMatrix44f_FromRows(m, &row0, &row1, &row2, &row3);
    }
    igMatrix44f(const igMatrix44f &other) { igMatrix44f_Copy(m, other.m); }
    igMatrix44f &operator=(const igMatrix44f &other) {
        igMatrix44f_Copy(m, other.m);
        return *this;
    }
};

#endif
