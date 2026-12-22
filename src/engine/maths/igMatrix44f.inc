void registerMultiplyAlignedFunction(void)
{
}

void igMatrix44f_SetIdentity(float matrix[16]) {
    matrix[0] = 1.0f;
    matrix[1] = 0.0f;
    matrix[2] = 0.0f;
    matrix[3] = 0.0f;
    matrix[4] = 0.0f;
    matrix[5] = 1.0f;
    matrix[6] = 0.0f;
    matrix[7] = 0.0f;
    matrix[8] = 0.0f;
    matrix[9] = 0.0f;
    matrix[10] = 1.0f;
    matrix[11] = 0.0f;
    matrix[12] = 0.0f;
    matrix[13] = 0.0f;
    matrix[14] = 0.0f;
    matrix[15] = 1.0f;
}

void igMatrix44f_Transpose(float *a) {
    float m[16];
    m[0] = a[0];
    m[1] = a[4];
    m[2] = a[8];
    m[3] = a[12];
    m[4] = a[1];
    m[5] = a[5];
    m[6] = a[9];
    m[7] = a[13];
    m[8] = a[2];
    m[9] = a[6];
    m[10] = a[10];
    m[11] = a[14];
    m[12] = a[3];
    m[13] = a[7];
    m[14] = a[11];
    m[15] = a[15];
    igMatrix44f_Copy(a, m);
}

/* product = a * b, all three 16-byte aligned. */
void igMatrix44f_MultiplyAligned(float *product, const float *a, const float *b) {
    MultiplyAlignedMatrices(product, a, b);
}

/* product = a * b. */
void igMatrix44f_Multiply(float *product, const float *a, const float *b) {
    MultiplyMatrices(product, a, b);
}

/* matrix = a * matrix. */
void igMatrix44f_PreMultiply(float *matrix, const float *a) {
    if ((((unsigned int)a | (unsigned int)matrix) & 15) == 0) {
        MultiplyAlignedMatrices(matrix, a, matrix);
    } else {
        LoadMatrices(a, matrix);
        MultiplyLoadedMatrices(matrix);
    }
}

void igMatrix44f_Copy(float *destination, const float *source) {
    if ((((unsigned int)destination | (unsigned int)source) & 0xF) == 0) {
        asm {
            lq a2, 0(source)
            lq a3, 16(source)
            lq t0, 32(source)
            lq t1, 48(source)
            sq a2, 0(destination)
            sq a3, 16(destination)
            sq t0, 32(destination)
            sq t1, 48(destination)
        }
    } else {
        destination[0] = source[0];
        destination[1] = source[1];
        destination[2] = source[2];
        destination[3] = source[3];
        destination[4] = source[4];
        destination[5] = source[5];
        destination[6] = source[6];
        destination[7] = source[7];
        destination[8] = source[8];
        destination[9] = source[9];
        destination[10] = source[10];
        destination[11] = source[11];
        destination[12] = source[12];
        destination[13] = source[13];
        destination[14] = source[14];
        destination[15] = source[15];
    }
}

void igMatrix44f_FromTranslation(float *matrix, const igVec3f &translation) {
    matrix[0]=1.0f; matrix[1]=0; matrix[2]=0; matrix[3]=0;
    matrix[4]=0; matrix[5]=1.0f; matrix[6]=0; matrix[7]=0;
    matrix[8]=0; matrix[9]=0; matrix[10]=1.0f; matrix[11]=0;
    matrix[12]=translation[0]; matrix[13]=translation[1]; matrix[14]=translation[2]; matrix[15]=1.0f;
}

void igMatrix44f_SetTranslation(float *matrix, const float *vector) {
    matrix[12] = vector[0];
    matrix[13] = vector[1];
    matrix[14] = vector[2];
}

void igMatrix44f_GetTranslation(const float *matrix, float *vector) {
    vector[0] = matrix[12];
    vector[1] = matrix[13];
    vector[2] = matrix[14];
}

void igMatrix44f_TranslateLocal(float *m, const igVec3f &v) {
    m[12] += m[0] * v[0] + m[4] * v[1] + m[8] * v[2];
    m[13] += m[1] * v[0] + m[5] * v[1] + m[9] * v[2];
    m[14] += m[2] * v[0] + m[6] * v[1] + m[10] * v[2];
    m[15] += m[3] * v[0] + m[7] * v[1] + m[11] * v[2];
}

void igMatrix44f_TranslateWorld(float *m, const igVec3f &v) {
    m[0] += m[3] * v[0];
    m[1] += m[3] * v[1];
    m[2] += m[3] * v[2];
    m[4] += m[7] * v[0];
    m[5] += m[7] * v[1];
    m[6] += m[7] * v[2];
    m[8] += m[11] * v[0];
    m[9] += m[11] * v[1];
    m[10] += m[11] * v[2];
    m[12] += m[15] * v[0];
    m[13] += m[15] * v[1];
    m[14] += m[15] * v[2];
}

void igMatrix44f_MakeScale(float *matrix, const float *scale) {
    igMatrix44f_SetIdentity(matrix);
    matrix[0] = scale[0];
    matrix[5] = scale[1];
    matrix[10] = scale[2];
}

void igMatrix44f_PreScale(float *matrix, const float *scale) {
    matrix[0] *= scale[0];
    matrix[1] *= scale[0];
    matrix[2] *= scale[0];
    matrix[3] *= scale[0];
    matrix[4] *= scale[1];
    matrix[5] *= scale[1];
    matrix[6] *= scale[1];
    matrix[7] *= scale[1];
    matrix[8] *= scale[2];
    matrix[9] *= scale[2];
    matrix[10] *= scale[2];
    matrix[11] *= scale[2];
}

void igMatrix44f_PostScale(float *m, const igVec3f &v) {
    m[0] *= v[0];
    m[1] *= v[1];
    m[2] *= v[2];
    m[4] *= v[0];
    m[5] *= v[1];
    m[6] *= v[2];
    m[8] *= v[0];
    m[9] *= v[1];
    m[10] *= v[2];
    m[12] *= v[0];
    m[13] *= v[1];
    m[14] *= v[2];
}

/* The last row and column of a matrix without translation or projection. */
static inline void setLastRowAndColumn(float *matrix) {
    matrix[12] = g_vec4WAxis[0];
    matrix[13] = g_vec4WAxis[1];
    matrix[14] = g_vec4WAxis[2];
    matrix[15] = g_vec4WAxis[3];
    matrix[3] = g_vec3Zero[0];
    matrix[7] = g_vec3Zero[1];
    matrix[11] = g_vec3Zero[2];
}

void igMatrix44f_MakeAxisAngleRotation(float *matrix, const float *axis, float radians) {
    igMatrix44f_SetAxisAngleRotation(matrix, axis, radians);
    setLastRowAndColumn(matrix);
}

void igMatrix44f_MakeEulerRotation(float *matrix, float x, float y, float z) {
    igMatrix44f_SetEulerRotation(matrix, x, y, z);
    setLastRowAndColumn(matrix);
}

void igMatrix44f_SetAxisAngleRotation(float *matrix, const float *axis, float radians) {
    if (igAbsf(radians) < IGMINVALUE) {
        matrix[0] = matrix[5] = matrix[10] = 1.0f;
        matrix[1] = matrix[2] = matrix[4] = matrix[6] = matrix[8] = matrix[9] = 0.0f;
        return;
    }
    float sine, cosine, rest, sineX, sineY, sineZ, restX, restY, restZ, xy, yz, zx;
    sine = sinf(radians);
    cosine = cosf(radians);
    sineX = sine * axis[0];
    sineY = sine * axis[1];
    sineZ = sine * axis[2];
    rest = 1.0f - cosine;
    restX = rest * axis[0];
    matrix[0] = cosine + restX * axis[0];
    xy = restX * axis[1];
    matrix[1] = xy + sineZ;
    matrix[2] = restX * axis[2] - sineY;
    restY = rest * axis[1];
    matrix[4] = restY * axis[0] - sineZ;
    matrix[5] = cosine + restY * axis[1];
    yz = restY * axis[2];
    matrix[6] = yz + sineX;
    restZ = rest * axis[2];
    zx = restZ * axis[0];
    matrix[8] = zx + sineY;
    matrix[9] = restZ * axis[1] - sineX;
    matrix[10] = cosine + restZ * axis[2];
}

void igMatrix44f_SetEulerRotation(float *m, float x, float y, float z) {
    float sinX;
    float sinXsinY;
    float sinY;
    float sinZ;
    float cosX;
    float cosZ;
    float cosXsinZ;
    float cosXcosZ;
    float cosY;
    sinX = 0.0f;
    if (x != 0.0f) {
        sinX = sinf(x);
        cosX = cosf(x);
    } else {
        cosX = 1.0f;
    }
    sinY = 0.0f;
    if (y != 0.0f) {
        sinY = sinf(y);
        cosY = cosf(y);
        sinXsinY = sinX * sinY;
    } else {
        cosY = 1.0f;
        sinXsinY = sinY;
    }
    sinZ = 0.0f;
    if (z != 0.0f) {
        sinZ = sinf(z);
        cosZ = cosf(z);
        cosXsinZ = cosX * sinZ;
    } else {
        cosZ = 1.0f;
        cosXsinZ = sinZ;
    }
    m[0] = cosY * cosZ;
    m[1] = cosY * sinZ;
    m[2] = -sinY;
    m[4] = sinXsinY * cosZ - cosXsinZ;
    m[5] = sinXsinY * sinZ + cosX * cosZ;
    m[6] = sinX * cosY;
    cosXcosZ = cosX * cosZ;
    m[8] = cosXcosZ * sinY + sinX * sinZ;
    m[9] = cosXsinZ * sinY - sinX * cosZ;
    m[10] = cosX * cosY;
}

/* Recovers the Euler angles of the matrix's rotation: the rows are scaled by 1/w, Gram-Schmidt
 * orthonormalised, and flipped when the basis is left-handed (igMatrix44f::getEulerAngles). The
 * pitch is the arcsine of the clamped third element; gimbal lock (cos pitch == 0) takes the roll
 * from the second row and leaves the yaw at zero. */
void igMatrix44f_GetEulerAngles(const float *m, float *x, float *y, float *z) {
    igVec3f cross;
    igVec3f r0;
    igVec3f r1;
    igVec3f r2;
    float s;
    float f;
    r0.set(&m[0]);
    r1.set(&m[4]);
    r2.set(&m[8]);
    if (m[15] != 1.0f) {
        s = 1.0f / m[15];
        r0.scale(s);
        r1.scale(s);
        r2.scale(s);
    }
    r0.normalize();
    r1.addScaled(-r0.dot(r1), r0);
    r1.normalize();
    r2.addScaled(-r0.dot(r2), r0);
    r2.addScaled(-r1.dot(r2), r1);
    r2.normalize();
    cross.cross(r1, r2);
    if (r0.dot(cross) < 0.0f) {
        r0.negate();
        r1.negate();
        r2.negate();
    }
    *y = igAsinf(-r0[2]);
    if (cosf(*y) != 0.0f) {
        *x = atan2f(r1[2], r2[2]);
        *z = atan2f(r0[1], r0[0]);
    } else {
        *x = atan2f(r1[0], r1[1]);
        *z = 0.0f;
    }
}

void igMatrix44f_PreRotateAxisAngle(float *matrix, const float *axis, float angle) {
    float rotation[16];

    igMatrix44f_MakeAxisAngleRotation(rotation, axis, angle);
    igMatrix44f_PreMultiply(matrix, rotation);
}

void igMatrix44f_PostRotateAxisAngle(float *matrix, const float *axis, float angle) {
    float rotation[16];
    igMatrix44f_MakeAxisAngleRotation(rotation, axis, angle);
    igMatrix44f_Multiply(matrix, matrix, rotation);
}

void igMatrix44f_MakeQuaternion(float *matrix, const igQuaternionf &quaternion) {
    igMatrix44f_SetQuaternion(matrix, quaternion);
    setLastRowAndColumn(matrix);
}

void igMatrix44f_SetQuaternion(float *m, const igQuaternionf &quaternion) {
    float x = quaternion[0], y = quaternion[1], z = quaternion[2], w = quaternion[3];
    float n = 1.0f / sqrtf(z * z + (x * x + y * y) + w * w);
    y = y * n;
    z = z * n;
    w = w * n;
    x = x * n;
    m[0] = 1.0f - 2.0f * (y * y + z * z);
    m[1] = 2.0f * (x * y - z * w);
    m[2] = 2.0f * (z * x + y * w);
    m[4] = 2.0f * (x * y + z * w);
    m[5] = 1.0f - 2.0f * (z * z + x * x);
    m[6] = 2.0f * (y * z - x * w);
    m[8] = 2.0f * (z * x - y * w);
    m[9] = 2.0f * (y * z + x * w);
    m[10] = 1.0f - 2.0f * (y * y + x * x);
}

void igMatrix44f_MakeOrthographic(float *matrix, float left, float right, float bottom, float top, float zNear, float zFar) {
    float inverseWidth = 1.0f / (right - left);
    matrix[0] = 2.0f * inverseWidth;
    matrix[4] = 0.0f;
    matrix[8] = 0.0f;
    matrix[12] = inverseWidth * -(right + left);
    float inverseHeight = 1.0f / (top - bottom);
    matrix[1] = 0.0f;
    matrix[5] = 2.0f * inverseHeight;
    matrix[9] = 0.0f;
    matrix[13] = inverseHeight * -(top + bottom);
    float inverseDepth = 1.0f / (zFar - zNear);
    matrix[2] = 0.0f;
    matrix[6] = 0.0f;
    matrix[10] = -2.0f * inverseDepth;
    matrix[14] = inverseDepth * -(zFar + zNear);
    matrix[3] = 0.0f;
    matrix[7] = 0.0f;
    matrix[11] = 0.0f;
    matrix[15] = 1.0f;
}

void igMatrix44f_MakeFrustum(float *matrix, float left, float right, float bottom, float top, float zNear, float zFar) {
    float inverseWidth = 1.0f / (right - left);
    float twiceNear = 2.0f * zNear;
    matrix[0] = twiceNear * inverseWidth;
    matrix[4] = 0.0f;
    matrix[8] = inverseWidth * (right + left);
    matrix[12] = 0.0f;
    float inverseHeight = 1.0f / (top - bottom);
    matrix[1] = 0.0f;
    matrix[5] = twiceNear * inverseHeight;
    matrix[9] = inverseHeight * (top + bottom);
    matrix[13] = 0.0f;
    float inverseDepth = 1.0f / (zFar - zNear);
    matrix[2] = 0.0f;
    matrix[6] = 0.0f;
    matrix[10] = inverseDepth * -(zFar + zNear);
    matrix[14] = inverseDepth * (-2.0f * zFar * zNear);
    matrix[3] = 0.0f;
    matrix[7] = 0.0f;
    matrix[11] = -1.0f;
    matrix[15] = 0.0f;
}

void igMatrix44f_MakePerspective(float *matrix, float fovX, float fovY, float aspect, float zNear, float zFar) {
    if (fovX < 0.0f) {
        fovX = 2.0f * atanf(aspect * (zNear * tanf(0.5f * fovY)) / zNear);
    } else {
        fovY = 2.0f * atanf(zNear * tanf(0.5f * fovX) / aspect / zNear);
    }
    float left = zNear * -tanf(0.5f * fovX);
    float bottom = zNear * -tanf(0.5f * fovY);
    igMatrix44f_MakeFrustum(matrix, left, -left, bottom, -bottom, zNear, zFar);
}

/* Scales the axis to unit length (igVec3f::normalize) unless it is shorter than the smallest normal float. */
static inline void normalizeAxis(igVec3f &axis) {
    float lengthSquared = axis.length2();
    float length;
    if (1.17549435e-38f < lengthSquared) {
        length = sqrtf(lengthSquared);
        axis.scale(1.0f / length);
    }
}

/* The view matrix looking from `eye` at `point`: the rows of the rotation are the camera's x, y and
 * z axes (z points from the point back to the eye), and the last row holds the eye rotated by them
 * (igMatrix44f::makeLookAt). An axis shorter than the smallest normal float is left as it is. */
void igMatrix44f_MakeLookAt(float *m, const float *eye, const float *point, const float *up) {
    igVec3f z;
    igVec3f upAxis;
    igVec3f x;
    igVec3f y;
    const igVec3f &e = *(const igVec3f *)eye;
    z.subtract(e, *(const igVec3f *)point);
    normalizeAxis(z);
    upAxis.set(up);
    normalizeAxis(upAxis);
    x.cross(upAxis, z);
    normalizeAxis(x);
    y.cross(z, x);
    m[0] = x[0];
    m[1] = y[0];
    m[2] = z[0];
    m[3] = 0.0f;
    m[4] = x[1];
    m[5] = y[1];
    m[6] = z[1];
    m[7] = 0.0f;
    m[8] = x[2];
    m[9] = y[2];
    m[10] = z[2];
    m[11] = 0.0f;
    m[12] = -(m[0] * e[0] + m[4] * e[1] + m[8] * e[2]);
    m[13] = -(m[1] * e[0] + m[5] * e[1] + m[9] * e[2]);
    m[14] = -(m[2] * e[0] + m[6] * e[1] + m[10] * e[2]);
    m[15] = 1.0f - (m[3] * e[0] + m[7] * e[1] + m[11] * e[2]);
}

igResult igMatrix44f_InvertOrthonormal(float *o, const float *m) {
    o[0] = m[0]; o[1] = m[4]; o[2] = m[8];
    o[4] = m[1]; o[5] = m[5]; o[6] = m[9];
    o[8] = m[2]; o[9] = m[6]; o[10] = m[10];
    o[11] = 0; o[7] = 0; o[3] = 0;
    o[15] = 1.0f;
    o[12] = -(m[12] * o[0] + m[13] * o[4] + m[14] * o[8]);
    o[13] = -(m[12] * o[1] + m[13] * o[5] + m[14] * o[9]);
    o[14] = -(m[12] * o[2] + m[13] * o[6] + m[14] * o[10]);
    return g_resultSuccess;
}

igResult igMatrix44f_Invert(float *inverse, const float *matrix) {
    float adjugate[4][4];
    igMatrix44f_Adjugate(inverse, matrix, adjugate[0]);
    float determinant = igMatrix44f_Determinant(matrix);
    if (igAbsf(determinant) < 1.17549435e-38f) {
        return g_resultFailure;
    }
    float inverseDeterminant = 1.0f / determinant;
    for (int row = 0; row < 4; row++) {
        for (int column = 0; column < 4; column++) {
            ((float (*)[4])inverse)[row][column] = inverseDeterminant * adjugate[row][column];
        }
    }
    return g_resultSuccess;
}

/* The adjugate (transposed cofactor matrix) of m; `self` is not read. */
void igMatrix44f_Adjugate(float *self, const float *m, float *adjugate) {
    float m00, m10, m20, m30;
    float m01, m11, m21, m31;
    float m02, m12, m22, m32;
    float m03, m13, m23, m33;

    m00 = m[0];
    m01 = m[1];
    m02 = m[2];
    m03 = m[3];
    m10 = m[4];
    m11 = m[5];
    m12 = m[6];
    m13 = m[7];
    m20 = m[8];
    m21 = m[9];
    m22 = m[10];
    m23 = m[11];
    m30 = m[12];
    m31 = m[13];
    m32 = m[14];
    m33 = m[15];
    adjugate[0] = m11 * (m22 * m33 - m32 * m23) - m12 * (m21 * m33 - m31 * m23) + m13 * (m21 * m32 - m31 * m22);
    adjugate[4] = -(m10 * (m22 * m33 - m32 * m23) - m12 * (m20 * m33 - m30 * m23) + m13 * (m20 * m32 - m30 * m22));
    adjugate[8] = m10 * (m21 * m33 - m31 * m23) - m11 * (m20 * m33 - m30 * m23) + m13 * (m20 * m31 - m30 * m21);
    adjugate[12] = -(m10 * (m21 * m32 - m31 * m22) - m11 * (m20 * m32 - m30 * m22) + m12 * (m20 * m31 - m30 * m21));
    adjugate[1] = -(m01 * (m22 * m33 - m32 * m23) - m02 * (m21 * m33 - m31 * m23) + m03 * (m21 * m32 - m31 * m22));
    adjugate[5] = m00 * (m22 * m33 - m32 * m23) - m02 * (m20 * m33 - m30 * m23) + m03 * (m20 * m32 - m30 * m22);
    adjugate[9] = -(m00 * (m21 * m33 - m31 * m23) - m01 * (m20 * m33 - m30 * m23) + m03 * (m20 * m31 - m30 * m21));
    adjugate[13] = m00 * (m21 * m32 - m31 * m22) - m01 * (m20 * m32 - m30 * m22) + m02 * (m20 * m31 - m30 * m21);
    adjugate[2] = m01 * (m12 * m33 - m32 * m13) - m02 * (m11 * m33 - m31 * m13) + m03 * (m11 * m32 - m31 * m12);
    adjugate[6] = -(m00 * (m12 * m33 - m32 * m13) - m02 * (m10 * m33 - m30 * m13) + m03 * (m10 * m32 - m30 * m12));
    adjugate[10] = m00 * (m11 * m33 - m31 * m13) - m01 * (m10 * m33 - m30 * m13) + m03 * (m10 * m31 - m30 * m11);
    adjugate[14] = -(m00 * (m11 * m32 - m31 * m12) - m01 * (m10 * m32 - m30 * m12) + m02 * (m10 * m31 - m30 * m11));
    adjugate[3] = -(m01 * (m12 * m23 - m22 * m13) - m02 * (m11 * m23 - m21 * m13) + m03 * (m11 * m22 - m21 * m12));
    adjugate[7] = m00 * (m12 * m23 - m22 * m13) - m02 * (m10 * m23 - m20 * m13) + m03 * (m10 * m22 - m20 * m12);
    adjugate[11] = -(m00 * (m11 * m23 - m21 * m13) - m01 * (m10 * m23 - m20 * m13) + m03 * (m10 * m21 - m20 * m11));
    adjugate[15] = m00 * (m11 * m22 - m21 * m12) - m01 * (m10 * m22 - m20 * m12) + m02 * (m10 * m21 - m20 * m11);
}

float igMatrix44f_Determinant(const float *m) {
    float m10, m20, m30, m11, m21, m31, m12, m22,
        m32, m13, m23, m33, m00, m01, m02, m03;
    m00 = m[0];
    m01 = m[1];
    m02 = m[2];
    m03 = m[3];
    m10 = m[4];
    m11 = m[5];
    m12 = m[6];
    m13 = m[7];
    m20 = m[8];
    m21 = m[9];
    m22 = m[10];
    m23 = m[11];
    m30 = m[12];
    m31 = m[13];
    m32 = m[14];
    m33 = m[15];
    return m00 * (m11 * (m22 * m33 - m32 * m23) - m12 * (m21 * m33 - m31 * m23) + m13 * (m21 * m32 - m31 * m22)) -
           m01 * (m10 * (m22 * m33 - m32 * m23) - m12 * (m20 * m33 - m30 * m23) + m13 * (m20 * m32 - m30 * m22)) +
           m02 * (m10 * (m21 * m33 - m31 * m23) - m11 * (m20 * m33 - m30 * m23) + m13 * (m20 * m31 - m30 * m21)) -
           m03 * (m10 * (m21 * m32 - m31 * m22) - m11 * (m20 * m32 - m30 * m22) + m12 * (m20 * m31 - m30 * m21));
}

/* Loads a matrix with no alignment requirement into $vf1-$vf4. */
static inline void LoadVectorTransform(const float *matrix) {
    if (((unsigned int)matrix & 15) == 0) {
        asm volatile {
            lqc2 vf1, 0(matrix)
            lqc2 vf2, 16(matrix)
            lqc2 vf3, 32(matrix)
            lqc2 vf4, 48(matrix)
        }
    } else {
        asm volatile {
            mtsab matrix, 0
            lq a2, 0(matrix)
            lq a3, 16(matrix)
            qfsrv a2, a3, a2
            qmtc2 a2, vf1
            lq a2, 32(matrix)
            qfsrv a3, a2, a3
            qmtc2 a3, vf2
            lq a3, 48(matrix)
            qfsrv a2, a3, a2
            qmtc2 a2, vf3
            lq a2, 64(matrix)
            qfsrv a3, a2, a3
            qmtc2 a3, vf4
        }
    }
}

/* Rotates count packed three-float vectors by the matrix's upper 3x3. */
void igMatrix44f_TransformVectors(const float *matrix, const float *vectors, float *results, unsigned int count) {
    LoadVectorTransform(matrix);
    for (unsigned int i = 0; i < count; i++) {
        const float *vector = vectors + i * 3;
        float *result = results + i * 3;
        asm volatile {
            mtsab vector, 0
            lq a2, 0(vector)
            lq a3, 16(vector)
            qfsrv a2, a3, a2
            qmtc2 a2, vf17
            vmulax.xyzw ACC, vf1, vf17x
            vmadday.xyzw ACC, vf2, vf17y
            vmaddz.xyzw vf9, vf3, vf17z
            qmfc2 a2, vf9
            sw a2, 0(result)
            prot3w a2, a2
            sw a2, 4(result)
            prot3w a2, a2
            sw a2, 8(result)
        }
    }
}

/* Transforms count packed three-float points by the matrix and divides by w. */
void igMatrix44f_TransformPoints(const float *matrix, const float *points, float *results, unsigned int count) {
    LoadVectorTransform(matrix);
    for (unsigned int i = 0; i < count; i++) {
        const float *point = points + i * 3;
        float *result = results + i * 3;
        asm volatile {
            mtsab point, 0
            lq a2, 0(point)
            lq a3, 16(point)
            qfsrv a2, a3, a2
            qmtc2 a2, vf17
            vmulax.xyzw ACC, vf1, vf17x
            vmadday.xyzw ACC, vf2, vf17y
            vmaddaz.xyzw ACC, vf3, vf17z
            vmaddw.xyzw vf9, vf4, vf0w
            vdiv Q, vf0w, vf9w
            vwaitq
            vmulq.xyz vf9, vf9, Q
            qmfc2 a2, vf9
            sw a2, 0(result)
            prot3w a2, a2
            sw a2, 4(result)
            prot3w a2, a2
            sw a2, 8(result)
        }
    }
}

void igMatrix44f_GetFrustumParameters(const float *matrix, float *left, float *right, float *bottom, float *top, float *zNear, float *zFar) {
    float halfDepth = matrix[14] / 2.0f;
    float sum = 1.0f + matrix[10];
    float difference = 1.0f - matrix[10];
    if (difference == 0.0f || sum == 0.0f || matrix[0] == 0.0f) {
        return;
    }
    *zNear = -halfDepth * (1.0f + sum / difference);
    *zFar = halfDepth * (1.0f + difference / sum);
    float halfWidth = *zNear / matrix[0];
    *left = -(halfWidth * (1.0f - matrix[8]));
    *right = 2.0f * halfWidth + *left;
    *bottom = -(halfWidth * (1.0f - matrix[9]));
    *top = 2.0f * halfWidth + *bottom;
}
