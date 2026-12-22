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

void igMatrix44f::makeTranslation(const igVec3f &translation) {
    m[0]=1.0f; m[1]=0; m[2]=0; m[3]=0;
    m[4]=0; m[5]=1.0f; m[6]=0; m[7]=0;
    m[8]=0; m[9]=0; m[10]=1.0f; m[11]=0;
    m[12]=translation[0]; m[13]=translation[1]; m[14]=translation[2]; m[15]=1.0f;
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

void igMatrix44f::preTranslation(const igVec3f &vector) {
    m[12] += m[0] * vector[0] + m[4] * vector[1] + m[8] * vector[2];
    m[13] += m[1] * vector[0] + m[5] * vector[1] + m[9] * vector[2];
    m[14] += m[2] * vector[0] + m[6] * vector[1] + m[10] * vector[2];
    m[15] += m[3] * vector[0] + m[7] * vector[1] + m[11] * vector[2];
}

void igMatrix44f::postTranslation(const igVec3f &vector) {
    m[0] += m[3] * vector[0];
    m[1] += m[3] * vector[1];
    m[2] += m[3] * vector[2];
    m[4] += m[7] * vector[0];
    m[5] += m[7] * vector[1];
    m[6] += m[7] * vector[2];
    m[8] += m[11] * vector[0];
    m[9] += m[11] * vector[1];
    m[10] += m[11] * vector[2];
    m[12] += m[15] * vector[0];
    m[13] += m[15] * vector[1];
    m[14] += m[15] * vector[2];
}

void igMatrix44f::makeScale(const igVec3f &scale) {
    igMatrix44f_SetIdentity(m);
    m[0] = scale[0];
    m[5] = scale[1];
    m[10] = scale[2];
}

void igMatrix44f::preScale(const igVec3f &scale) {
    m[0] *= scale[0];
    m[1] *= scale[0];
    m[2] *= scale[0];
    m[3] *= scale[0];
    m[4] *= scale[1];
    m[5] *= scale[1];
    m[6] *= scale[1];
    m[7] *= scale[1];
    m[8] *= scale[2];
    m[9] *= scale[2];
    m[10] *= scale[2];
    m[11] *= scale[2];
}

void igMatrix44f::postScale(const igVec3f &scale) {
    m[0] *= scale[0];
    m[1] *= scale[1];
    m[2] *= scale[2];
    m[4] *= scale[0];
    m[5] *= scale[1];
    m[6] *= scale[2];
    m[8] *= scale[0];
    m[9] *= scale[1];
    m[10] *= scale[2];
    m[12] *= scale[0];
    m[13] *= scale[1];
    m[14] *= scale[2];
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

void igMatrix44f::makeRotationRadians(const float radians, const igVec3f &axis) {
    setRotationRadians(radians, axis);
    setLastRowAndColumn(m);
}

void igMatrix44f::makeRotationRadians(const float radiansX, const float radiansY, const float radiansZ) {
    setRotationRadians(radiansX, radiansY, radiansZ);
    setLastRowAndColumn(m);
}

void igMatrix44f::setRotationRadians(const float radians, const igVec3f &axis) {
    if (igAbsf(radians) < IGMINVALUE) {
        m[0] = m[5] = m[10] = 1.0f;
        m[1] = m[2] = m[4] = m[6] = m[8] = m[9] = 0.0f;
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
    m[0] = cosine + restX * axis[0];
    xy = restX * axis[1];
    m[1] = xy + sineZ;
    m[2] = restX * axis[2] - sineY;
    restY = rest * axis[1];
    m[4] = restY * axis[0] - sineZ;
    m[5] = cosine + restY * axis[1];
    yz = restY * axis[2];
    m[6] = yz + sineX;
    restZ = rest * axis[2];
    zx = restZ * axis[0];
    m[8] = zx + sineY;
    m[9] = restZ * axis[1] - sineX;
    m[10] = cosine + restZ * axis[2];
}

void igMatrix44f::setRotationRadians(const float radiansX, const float radiansY, const float radiansZ) {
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
    if (radiansX != 0.0f) {
        sinX = sinf(radiansX);
        cosX = cosf(radiansX);
    } else {
        cosX = 1.0f;
    }
    sinY = 0.0f;
    if (radiansY != 0.0f) {
        sinY = sinf(radiansY);
        cosY = cosf(radiansY);
        sinXsinY = sinX * sinY;
    } else {
        cosY = 1.0f;
        sinXsinY = sinY;
    }
    sinZ = 0.0f;
    if (radiansZ != 0.0f) {
        sinZ = sinf(radiansZ);
        cosZ = cosf(radiansZ);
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
void igMatrix44f::getRotationRadians(float &radiansX, float &radiansY, float &radiansZ) const {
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
    radiansY = igAsinf(-r0[2]);
    if (cosf(radiansY) != 0.0f) {
        radiansX = atan2f(r1[2], r2[2]);
        radiansZ = atan2f(r0[1], r0[0]);
    } else {
        radiansX = atan2f(r1[0], r1[1]);
        radiansZ = 0.0f;
    }
}

void igMatrix44f::preRotationRadians(const float radians, const igVec3f &axis) {
    igMatrix44f rotation(0);
    rotation.makeRotationRadians(radians, axis);
    igMatrix44f_PreMultiply(m, rotation.m);
}

void igMatrix44f::postRotationRadians(const float radians, const igVec3f &axis) {
    igMatrix44f rotation(0);
    rotation.makeRotationRadians(radians, axis);
    igMatrix44f_Multiply(m, m, rotation.m);
}

void igMatrix44f::makeQuaternion(const igQuaternionf &quaternion) {
    setQuaternion(quaternion);
    setLastRowAndColumn(m);
}

void igMatrix44f::setQuaternion(const igQuaternionf &quaternion) {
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

void igMatrix44f::makeOrthographicProjection(const float left, const float right, const float bottom, const float top,
                                             const float zNear, const float zFar) {
    float inverseWidth = 1.0f / (right - left);
    m[0] = 2.0f * inverseWidth;
    m[4] = 0.0f;
    m[8] = 0.0f;
    m[12] = inverseWidth * -(right + left);
    float inverseHeight = 1.0f / (top - bottom);
    m[1] = 0.0f;
    m[5] = 2.0f * inverseHeight;
    m[9] = 0.0f;
    m[13] = inverseHeight * -(top + bottom);
    float inverseDepth = 1.0f / (zFar - zNear);
    m[2] = 0.0f;
    m[6] = 0.0f;
    m[10] = -2.0f * inverseDepth;
    m[14] = inverseDepth * -(zFar + zNear);
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[15] = 1.0f;
}

void igMatrix44f::makePerspectiveProjection(const float left, const float right, const float bottom, const float top,
                                            const float zNear, const float zFar) {
    float inverseWidth = 1.0f / (right - left);
    float twiceNear = 2.0f * zNear;
    m[0] = twiceNear * inverseWidth;
    m[4] = 0.0f;
    m[8] = inverseWidth * (right + left);
    m[12] = 0.0f;
    float inverseHeight = 1.0f / (top - bottom);
    m[1] = 0.0f;
    m[5] = twiceNear * inverseHeight;
    m[9] = inverseHeight * (top + bottom);
    m[13] = 0.0f;
    float inverseDepth = 1.0f / (zFar - zNear);
    m[2] = 0.0f;
    m[6] = 0.0f;
    m[10] = inverseDepth * -(zFar + zNear);
    m[14] = inverseDepth * (-2.0f * zFar * zNear);
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = -1.0f;
    m[15] = 0.0f;
}

void igMatrix44f::makePerspectiveProjectionRadians(float hfovRad, float vfovRad, const float aspect, const float zNear,
                                                   const float zFar) {
    if (hfovRad < 0.0f) {
        hfovRad = 2.0f * atanf(aspect * (zNear * tanf(0.5f * vfovRad)) / zNear);
    } else {
        vfovRad = 2.0f * atanf(zNear * tanf(0.5f * hfovRad) / aspect / zNear);
    }
    float left = zNear * -tanf(0.5f * hfovRad);
    float bottom = zNear * -tanf(0.5f * vfovRad);
    makePerspectiveProjection(left, -left, bottom, -bottom, zNear, zFar);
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
void igMatrix44f::makeLookAt(const igVec3f &eye, const igVec3f &point, const igVec3f &up) {
    igVec3f z;
    igVec3f upAxis;
    igVec3f x;
    igVec3f y;
    z.subtract(eye, point);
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
    m[12] = -(m[0] * eye[0] + m[4] * eye[1] + m[8] * eye[2]);
    m[13] = -(m[1] * eye[0] + m[5] * eye[1] + m[9] * eye[2]);
    m[14] = -(m[2] * eye[0] + m[6] * eye[1] + m[10] * eye[2]);
    m[15] = 1.0f - (m[3] * eye[0] + m[7] * eye[1] + m[11] * eye[2]);
}

igResult igMatrix44f::invertOrthonormal(const igMatrix44f &matrix) {
    m[0] = matrix.m[0]; m[1] = matrix.m[4]; m[2] = matrix.m[8];
    m[4] = matrix.m[1]; m[5] = matrix.m[5]; m[6] = matrix.m[9];
    m[8] = matrix.m[2]; m[9] = matrix.m[6]; m[10] = matrix.m[10];
    m[11] = 0; m[7] = 0; m[3] = 0;
    m[15] = 1.0f;
    m[12] = -(matrix.m[12] * m[0] + matrix.m[13] * m[4] + matrix.m[14] * m[8]);
    m[13] = -(matrix.m[12] * m[1] + matrix.m[13] * m[5] + matrix.m[14] * m[9]);
    m[14] = -(matrix.m[12] * m[2] + matrix.m[13] * m[6] + matrix.m[14] * m[10]);
    return g_resultSuccess;
}

igResult igMatrix44f_Invert(float *inverse, const float *matrix) {
    float adjugate[4][4];
    ((igMatrix44f *)inverse)->adjoint(*(const igMatrix44f *)matrix, *(igMatrix44f *)adjugate);
    float determinant = igMatrix44f::determinant(*(const igMatrix44f *)matrix);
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

void igMatrix44f::adjoint(const igMatrix44f &in, igMatrix44f &out) {
    float m00, m10, m20, m30;
    float m01, m11, m21, m31;
    float m02, m12, m22, m32;
    float m03, m13, m23, m33;

    m00 = in.m[0];
    m01 = in.m[1];
    m02 = in.m[2];
    m03 = in.m[3];
    m10 = in.m[4];
    m11 = in.m[5];
    m12 = in.m[6];
    m13 = in.m[7];
    m20 = in.m[8];
    m21 = in.m[9];
    m22 = in.m[10];
    m23 = in.m[11];
    m30 = in.m[12];
    m31 = in.m[13];
    m32 = in.m[14];
    m33 = in.m[15];
    out.m[0] = m11 * (m22 * m33 - m32 * m23) - m12 * (m21 * m33 - m31 * m23) + m13 * (m21 * m32 - m31 * m22);
    out.m[4] = -(m10 * (m22 * m33 - m32 * m23) - m12 * (m20 * m33 - m30 * m23) + m13 * (m20 * m32 - m30 * m22));
    out.m[8] = m10 * (m21 * m33 - m31 * m23) - m11 * (m20 * m33 - m30 * m23) + m13 * (m20 * m31 - m30 * m21);
    out.m[12] = -(m10 * (m21 * m32 - m31 * m22) - m11 * (m20 * m32 - m30 * m22) + m12 * (m20 * m31 - m30 * m21));
    out.m[1] = -(m01 * (m22 * m33 - m32 * m23) - m02 * (m21 * m33 - m31 * m23) + m03 * (m21 * m32 - m31 * m22));
    out.m[5] = m00 * (m22 * m33 - m32 * m23) - m02 * (m20 * m33 - m30 * m23) + m03 * (m20 * m32 - m30 * m22);
    out.m[9] = -(m00 * (m21 * m33 - m31 * m23) - m01 * (m20 * m33 - m30 * m23) + m03 * (m20 * m31 - m30 * m21));
    out.m[13] = m00 * (m21 * m32 - m31 * m22) - m01 * (m20 * m32 - m30 * m22) + m02 * (m20 * m31 - m30 * m21);
    out.m[2] = m01 * (m12 * m33 - m32 * m13) - m02 * (m11 * m33 - m31 * m13) + m03 * (m11 * m32 - m31 * m12);
    out.m[6] = -(m00 * (m12 * m33 - m32 * m13) - m02 * (m10 * m33 - m30 * m13) + m03 * (m10 * m32 - m30 * m12));
    out.m[10] = m00 * (m11 * m33 - m31 * m13) - m01 * (m10 * m33 - m30 * m13) + m03 * (m10 * m31 - m30 * m11);
    out.m[14] = -(m00 * (m11 * m32 - m31 * m12) - m01 * (m10 * m32 - m30 * m12) + m02 * (m10 * m31 - m30 * m11));
    out.m[3] = -(m01 * (m12 * m23 - m22 * m13) - m02 * (m11 * m23 - m21 * m13) + m03 * (m11 * m22 - m21 * m12));
    out.m[7] = m00 * (m12 * m23 - m22 * m13) - m02 * (m10 * m23 - m20 * m13) + m03 * (m10 * m22 - m20 * m12);
    out.m[11] = -(m00 * (m11 * m23 - m21 * m13) - m01 * (m10 * m23 - m20 * m13) + m03 * (m10 * m21 - m20 * m11));
    out.m[15] = m00 * (m11 * m22 - m21 * m12) - m01 * (m10 * m22 - m20 * m12) + m02 * (m10 * m21 - m20 * m11);
}

float igMatrix44f::determinant(const igMatrix44f &matrix) {
    float m10, m20, m30, m11, m21, m31, m12, m22,
        m32, m13, m23, m33, m00, m01, m02, m03;
    m00 = matrix.m[0];
    m01 = matrix.m[1];
    m02 = matrix.m[2];
    m03 = matrix.m[3];
    m10 = matrix.m[4];
    m11 = matrix.m[5];
    m12 = matrix.m[6];
    m13 = matrix.m[7];
    m20 = matrix.m[8];
    m21 = matrix.m[9];
    m22 = matrix.m[10];
    m23 = matrix.m[11];
    m30 = matrix.m[12];
    m31 = matrix.m[13];
    m32 = matrix.m[14];
    m33 = matrix.m[15];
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
void igMatrix44f::transformVectors(igVec3f *vectorsIn, igVec3f *vectorsOut, unsigned int count) const {
    LoadVectorTransform(m);
    for (unsigned int i = 0; i < count; i++) {
        const float *vector = vectorsIn[i].vec;
        float *result = vectorsOut[i].vec;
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
void igMatrix44f::transformPoints(igVec3f *pointsIn, igVec3f *pointsOut, unsigned int count) const {
    LoadVectorTransform(m);
    for (unsigned int i = 0; i < count; i++) {
        const float *point = pointsIn[i].vec;
        float *result = pointsOut[i].vec;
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

void igMatrix44f::getFrustumParameters(float &frustumLeft, float &frustumRight, float &frustumBottom,
                                       float &frustumTop, float &frustumNear, float &frustumFar) {
    float halfDepth = m[14] / 2.0f;
    float sum = 1.0f + m[10];
    float difference = 1.0f - m[10];
    if (difference == 0.0f || sum == 0.0f || m[0] == 0.0f) {
        return;
    }
    frustumNear = -halfDepth * (1.0f + sum / difference);
    frustumFar = halfDepth * (1.0f + difference / sum);
    float halfWidth = frustumNear / m[0];
    frustumLeft = -(halfWidth * (1.0f - m[8]));
    frustumRight = 2.0f * halfWidth + frustumLeft;
    frustumBottom = -(halfWidth * (1.0f - m[9]));
    frustumTop = 2.0f * halfWidth + frustumBottom;
}
