/* Called when the library starts. In versions of the engine for other machines it chooses the function behind
 * igMatrix44f::multiplyAligned; on the PS2 that is always multiplyAlignedPs2, so there is nothing to choose. */
void registerMultiplyAlignedFunction(void)
{
}

void igMatrix44f::makeIdentity() {
    mat[0][0] = 1.0f;
    mat[0][1] = 0.0f;
    mat[0][2] = 0.0f;
    mat[0][3] = 0.0f;
    mat[1][0] = 0.0f;
    mat[1][1] = 1.0f;
    mat[1][2] = 0.0f;
    mat[1][3] = 0.0f;
    mat[2][0] = 0.0f;
    mat[2][1] = 0.0f;
    mat[2][2] = 1.0f;
    mat[2][3] = 0.0f;
    mat[3][0] = 0.0f;
    mat[3][1] = 0.0f;
    mat[3][2] = 0.0f;
    mat[3][3] = 1.0f;
}

void igMatrix44f::transpose() {
    igMatrix44f transposed(0);
    transposed.mat[0][0] = mat[0][0];
    transposed.mat[0][1] = mat[1][0];
    transposed.mat[0][2] = mat[2][0];
    transposed.mat[0][3] = mat[3][0];
    transposed.mat[1][0] = mat[0][1];
    transposed.mat[1][1] = mat[1][1];
    transposed.mat[1][2] = mat[2][1];
    transposed.mat[1][3] = mat[3][1];
    transposed.mat[2][0] = mat[0][2];
    transposed.mat[2][1] = mat[1][2];
    transposed.mat[2][2] = mat[2][2];
    transposed.mat[2][3] = mat[3][2];
    transposed.mat[3][0] = mat[0][3];
    transposed.mat[3][1] = mat[1][3];
    transposed.mat[3][2] = mat[2][3];
    transposed.mat[3][3] = mat[3][3];
    copyMatrix(mat[0], transposed.mat[0]);
}

void igMatrix44f::multiplyAlignedPs2(const igMatrix44f &matrix1, const igMatrix44f &matrix2) {
    MultiplyAlignedMatrices(mat[0], matrix1.mat[0], matrix2.mat[0]);
}

void igMatrix44f::multiply(const igMatrix44f &matrix1, const igMatrix44f &matrix2) {
    MultiplyMatrices(mat[0], matrix1.mat[0], matrix2.mat[0]);
}

void igMatrix44f::multiply(const igMatrix44f &matrix) {
    if ((((unsigned int)matrix.mat[0] | (unsigned int)mat[0]) & 15) == 0) {
        MultiplyAlignedMatrices(mat[0], matrix.mat[0], mat[0]);
    } else {
        LoadMatrices(matrix.mat[0], mat[0]);
        MultiplyLoadedMatrices(mat[0]);
    }
}

void igMatrix44f::copyMatrix(float *destination, const float *source) {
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
    mat[0][0]=1.0f; mat[0][1]=0; mat[0][2]=0; mat[0][3]=0;
    mat[1][0]=0; mat[1][1]=1.0f; mat[1][2]=0; mat[1][3]=0;
    mat[2][0]=0; mat[2][1]=0; mat[2][2]=1.0f; mat[2][3]=0;
    mat[3][0]=translation[0]; mat[3][1]=translation[1]; mat[3][2]=translation[2]; mat[3][3]=1.0f;
}

void igMatrix44f::setTranslation(const igVec3f &translation) {
    mat[3][0] = translation[0];
    mat[3][1] = translation[1];
    mat[3][2] = translation[2];
}

void igMatrix44f::getTranslation(igVec3f &translation) const {
    translation[0] = mat[3][0];
    translation[1] = mat[3][1];
    translation[2] = mat[3][2];
}

void igMatrix44f::preTranslation(const igVec3f &vector) {
    mat[3][0] += mat[0][0] * vector[0] + mat[1][0] * vector[1] + mat[2][0] * vector[2];
    mat[3][1] += mat[0][1] * vector[0] + mat[1][1] * vector[1] + mat[2][1] * vector[2];
    mat[3][2] += mat[0][2] * vector[0] + mat[1][2] * vector[1] + mat[2][2] * vector[2];
    mat[3][3] += mat[0][3] * vector[0] + mat[1][3] * vector[1] + mat[2][3] * vector[2];
}

void igMatrix44f::postTranslation(const igVec3f &vector) {
    mat[0][0] += mat[0][3] * vector[0];
    mat[0][1] += mat[0][3] * vector[1];
    mat[0][2] += mat[0][3] * vector[2];
    mat[1][0] += mat[1][3] * vector[0];
    mat[1][1] += mat[1][3] * vector[1];
    mat[1][2] += mat[1][3] * vector[2];
    mat[2][0] += mat[2][3] * vector[0];
    mat[2][1] += mat[2][3] * vector[1];
    mat[2][2] += mat[2][3] * vector[2];
    mat[3][0] += mat[3][3] * vector[0];
    mat[3][1] += mat[3][3] * vector[1];
    mat[3][2] += mat[3][3] * vector[2];
}

void igMatrix44f::makeScale(const igVec3f &scale) {
    makeIdentity();
    mat[0][0] = scale[0];
    mat[1][1] = scale[1];
    mat[2][2] = scale[2];
}

void igMatrix44f::preScale(const igVec3f &scale) {
    mat[0][0] *= scale[0];
    mat[0][1] *= scale[0];
    mat[0][2] *= scale[0];
    mat[0][3] *= scale[0];
    mat[1][0] *= scale[1];
    mat[1][1] *= scale[1];
    mat[1][2] *= scale[1];
    mat[1][3] *= scale[1];
    mat[2][0] *= scale[2];
    mat[2][1] *= scale[2];
    mat[2][2] *= scale[2];
    mat[2][3] *= scale[2];
}

void igMatrix44f::postScale(const igVec3f &scale) {
    mat[0][0] *= scale[0];
    mat[0][1] *= scale[1];
    mat[0][2] *= scale[2];
    mat[1][0] *= scale[0];
    mat[1][1] *= scale[1];
    mat[1][2] *= scale[2];
    mat[2][0] *= scale[0];
    mat[2][1] *= scale[1];
    mat[2][2] *= scale[2];
    mat[3][0] *= scale[0];
    mat[3][1] *= scale[1];
    mat[3][2] *= scale[2];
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
    setLastRowAndColumn(mat[0]);
}

void igMatrix44f::makeRotationRadians(const float radiansX, const float radiansY, const float radiansZ) {
    setRotationRadians(radiansX, radiansY, radiansZ);
    setLastRowAndColumn(mat[0]);
}

void igMatrix44f::setRotationRadians(const float radians, const igVec3f &axis) {
    if (igAbsf(radians) < IGMINVALUE) {
        mat[0][0] = mat[1][1] = mat[2][2] = 1.0f;
        mat[0][1] = mat[0][2] = mat[1][0] = mat[1][2] = mat[2][0] = mat[2][1] = 0.0f;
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
    mat[0][0] = cosine + restX * axis[0];
    xy = restX * axis[1];
    mat[0][1] = xy + sineZ;
    mat[0][2] = restX * axis[2] - sineY;
    restY = rest * axis[1];
    mat[1][0] = restY * axis[0] - sineZ;
    mat[1][1] = cosine + restY * axis[1];
    yz = restY * axis[2];
    mat[1][2] = yz + sineX;
    restZ = rest * axis[2];
    zx = restZ * axis[0];
    mat[2][0] = zx + sineY;
    mat[2][1] = restZ * axis[1] - sineX;
    mat[2][2] = cosine + restZ * axis[2];
}

void igMatrix44f::setRotationRadians(const float radiansX, const float radiansY, const float radiansZ) {
    float sinX;
    float sinY;
    float sinZ;
    sinX = 0.0f;
    float cosX;
    if (radiansX != 0.0f) {
        sinX = sinf(radiansX);
        cosX = cosf(radiansX);
    } else {
        cosX = 1.0f;
    }
    sinY = 0.0f;
    float sinXsinY;
    float cosY;
    if (radiansY != 0.0f) {
        sinY = sinf(radiansY);
        cosY = cosf(radiansY);
        sinXsinY = sinX * sinY;
    } else {
        cosY = 1.0f;
        sinXsinY = sinY;
    }
    sinZ = 0.0f;
    float cosZ;
    float cosXsinZ;
    if (radiansZ != 0.0f) {
        sinZ = sinf(radiansZ);
        cosZ = cosf(radiansZ);
        cosXsinZ = cosX * sinZ;
    } else {
        cosZ = 1.0f;
        cosXsinZ = sinZ;
    }
    mat[0][0] = cosY * cosZ;
    mat[0][1] = cosY * sinZ;
    mat[0][2] = -sinY;
    mat[1][0] = sinXsinY * cosZ - cosXsinZ;
    mat[1][1] = sinXsinY * sinZ + cosX * cosZ;
    mat[1][2] = sinX * cosY;
    float cosXcosZ = cosX * cosZ;
    mat[2][0] = cosXcosZ * sinY + sinX * sinZ;
    mat[2][1] = cosXsinZ * sinY - sinX * cosZ;
    mat[2][2] = cosX * cosY;
}

/* Recovers the Euler angles of the matrix's rotation: the rows are scaled by 1/w, Gram-Schmidt
 * orthonormalised, and flipped when the basis is left-handed. The
 * pitch is the arcsine of the clamped third element; gimbal lock (cos pitch == 0) takes the roll
 * from the second row and leaves the yaw at zero. */
void igMatrix44f::getRotationRadians(float &radiansX, float &radiansY, float &radiansZ) const {
    igVec3f cross;
    igVec3f rowX;
    rowX.set(&mat[0][0]);
    igVec3f rowY;
    rowY.set(&mat[1][0]);
    igVec3f rowZ;
    rowZ.set(&mat[2][0]);
    if (mat[3][3] != 1.0f) {
        float inverseW = 1.0f / mat[3][3];
        rowX.scale(inverseW);
        rowY.scale(inverseW);
        rowZ.scale(inverseW);
    }
    rowX.normalize();
    rowY.addScaled(-rowX.dot(rowY), rowX);
    rowY.normalize();
    rowZ.addScaled(-rowX.dot(rowZ), rowX);
    rowZ.addScaled(-rowY.dot(rowZ), rowY);
    rowZ.normalize();
    cross.cross(rowY, rowZ);
    if (rowX.dot(cross) < 0.0f) {
        rowX.negate();
        rowY.negate();
        rowZ.negate();
    }
    radiansY = igAsinf(-rowX[2]);
    if (cosf(radiansY) != 0.0f) {
        radiansX = atan2f(rowY[2], rowZ[2]);
        radiansZ = atan2f(rowX[1], rowX[0]);
    } else {
        radiansX = atan2f(rowY[0], rowY[1]);
        radiansZ = 0.0f;
    }
}

void igMatrix44f::preRotationRadians(const float radians, const igVec3f &axis) {
    igMatrix44f rotation(0);
    rotation.makeRotationRadians(radians, axis);
    multiply(rotation);
}

void igMatrix44f::postRotationRadians(const float radians, const igVec3f &axis) {
    igMatrix44f rotation(0);
    rotation.makeRotationRadians(radians, axis);
    multiply(*this, rotation);
}

void igMatrix44f::makeQuaternion(const igQuaternionf &quaternion) {
    setQuaternion(quaternion);
    setLastRowAndColumn(mat[0]);
}

void igMatrix44f::setQuaternion(const igQuaternionf &quaternion) {
    float x = quaternion[0], y = quaternion[1], z = quaternion[2], w = quaternion[3];
    float inverseLength = 1.0f / sqrtf(z * z + (x * x + y * y) + w * w);
    y = y * inverseLength;
    z = z * inverseLength;
    w = w * inverseLength;
    x = x * inverseLength;
    mat[0][0] = 1.0f - 2.0f * (y * y + z * z);
    mat[0][1] = 2.0f * (x * y - z * w);
    mat[0][2] = 2.0f * (z * x + y * w);
    mat[1][0] = 2.0f * (x * y + z * w);
    mat[1][1] = 1.0f - 2.0f * (z * z + x * x);
    mat[1][2] = 2.0f * (y * z - x * w);
    mat[2][0] = 2.0f * (z * x - y * w);
    mat[2][1] = 2.0f * (y * z + x * w);
    mat[2][2] = 1.0f - 2.0f * (y * y + x * x);
}

void igMatrix44f::makeOrthographicProjection(const float left, const float right, const float bottom, const float top,
                                             const float zNear, const float zFar) {
    float inverseWidth = 1.0f / (right - left);
    mat[0][0] = 2.0f * inverseWidth;
    mat[1][0] = 0.0f;
    mat[2][0] = 0.0f;
    mat[3][0] = inverseWidth * -(right + left);
    float inverseHeight = 1.0f / (top - bottom);
    mat[0][1] = 0.0f;
    mat[1][1] = 2.0f * inverseHeight;
    mat[2][1] = 0.0f;
    mat[3][1] = inverseHeight * -(top + bottom);
    float inverseDepth = 1.0f / (zFar - zNear);
    mat[0][2] = 0.0f;
    mat[1][2] = 0.0f;
    mat[2][2] = -2.0f * inverseDepth;
    mat[3][2] = inverseDepth * -(zFar + zNear);
    mat[0][3] = 0.0f;
    mat[1][3] = 0.0f;
    mat[2][3] = 0.0f;
    mat[3][3] = 1.0f;
}

void igMatrix44f::makePerspectiveProjection(const float left, const float right, const float bottom, const float top,
                                            const float zNear, const float zFar) {
    float inverseWidth = 1.0f / (right - left);
    float twiceNear = 2.0f * zNear;
    mat[0][0] = twiceNear * inverseWidth;
    mat[1][0] = 0.0f;
    mat[2][0] = inverseWidth * (right + left);
    mat[3][0] = 0.0f;
    float inverseHeight = 1.0f / (top - bottom);
    mat[0][1] = 0.0f;
    mat[1][1] = twiceNear * inverseHeight;
    mat[2][1] = inverseHeight * (top + bottom);
    mat[3][1] = 0.0f;
    float inverseDepth = 1.0f / (zFar - zNear);
    mat[0][2] = 0.0f;
    mat[1][2] = 0.0f;
    mat[2][2] = inverseDepth * -(zFar + zNear);
    mat[3][2] = inverseDepth * (-2.0f * zFar * zNear);
    mat[0][3] = 0.0f;
    mat[1][3] = 0.0f;
    mat[2][3] = -1.0f;
    mat[3][3] = 0.0f;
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

/* Scales the axis to unit length (igVec3f::normalize) unless the square of its length is no greater than FLT_MIN. */
static inline void normalizeAxis(igVec3f &axis) {
    float lengthSquared = axis.length2();
    if (FLT_MIN < lengthSquared) {
        float length = sqrtf(lengthSquared);
        axis.scale(1.0f / length);
    }
}

/* The view matrix looking from `eye` at `point`: the columns of the rotation are the camera's x, y and
 * z axes (z points from the point back to the eye), and the last row holds the eye rotated by them, negated
 * (igMatrix44f::makeLookAt). */
void igMatrix44f::makeLookAt(const igVec3f &eye, const igVec3f &point, const igVec3f &up) {
    igVec3f z;
    z.subtract(eye, point);
    normalizeAxis(z);
    igVec3f upAxis;
    upAxis.set(up);
    normalizeAxis(upAxis);
    igVec3f x;
    x.cross(upAxis, z);
    normalizeAxis(x);
    igVec3f y;
    y.cross(z, x);
    mat[0][0] = x[0];
    mat[0][1] = y[0];
    mat[0][2] = z[0];
    mat[0][3] = 0.0f;
    mat[1][0] = x[1];
    mat[1][1] = y[1];
    mat[1][2] = z[1];
    mat[1][3] = 0.0f;
    mat[2][0] = x[2];
    mat[2][1] = y[2];
    mat[2][2] = z[2];
    mat[2][3] = 0.0f;
    mat[3][0] = -(mat[0][0] * eye[0] + mat[1][0] * eye[1] + mat[2][0] * eye[2]);
    mat[3][1] = -(mat[0][1] * eye[0] + mat[1][1] * eye[1] + mat[2][1] * eye[2]);
    mat[3][2] = -(mat[0][2] * eye[0] + mat[1][2] * eye[1] + mat[2][2] * eye[2]);
    mat[3][3] = 1.0f - (mat[0][3] * eye[0] + mat[1][3] * eye[1] + mat[2][3] * eye[2]);
}

igResult igMatrix44f::invertOrthonormal(const igMatrix44f &matrix) {
    mat[0][0] = matrix.mat[0][0]; mat[0][1] = matrix.mat[1][0]; mat[0][2] = matrix.mat[2][0];
    mat[1][0] = matrix.mat[0][1]; mat[1][1] = matrix.mat[1][1]; mat[1][2] = matrix.mat[2][1];
    mat[2][0] = matrix.mat[0][2]; mat[2][1] = matrix.mat[1][2]; mat[2][2] = matrix.mat[2][2];
    mat[2][3] = 0; mat[1][3] = 0; mat[0][3] = 0;
    mat[3][3] = 1.0f;
    mat[3][0] = -(matrix.mat[3][0] * mat[0][0] + matrix.mat[3][1] * mat[1][0] + matrix.mat[3][2] * mat[2][0]);
    mat[3][1] = -(matrix.mat[3][0] * mat[0][1] + matrix.mat[3][1] * mat[1][1] + matrix.mat[3][2] * mat[2][1]);
    mat[3][2] = -(matrix.mat[3][0] * mat[0][2] + matrix.mat[3][1] * mat[1][2] + matrix.mat[3][2] * mat[2][2]);
    return g_resultSuccess;
}

igResult igMatrix44f::invert(const igMatrix44f &matrix) {
    igMatrix44f adjugate(0);
    adjoint(matrix, adjugate);
    float determinant = igMatrix44f::determinant(matrix);
    if (igAbsf(determinant) < FLT_MIN) {
        return g_resultFailure;
    }
    float inverseDeterminant = 1.0f / determinant;
    for (int row = 0; row < 4; row++) {
        for (int column = 0; column < 4; column++) {
            mat[row][column] = inverseDeterminant * adjugate.mat[row][column];
        }
    }
    return g_resultSuccess;
}

void igMatrix44f::adjoint(const igMatrix44f &in, igMatrix44f &out) {
    float m00, m10, m20, m30;
    float m01, m11, m21, m31;
    float m02, m12, m22, m32;
    float m03, m13, m23, m33;

    m00 = in.mat[0][0];
    m01 = in.mat[0][1];
    m02 = in.mat[0][2];
    m03 = in.mat[0][3];
    m10 = in.mat[1][0];
    m11 = in.mat[1][1];
    m12 = in.mat[1][2];
    m13 = in.mat[1][3];
    m20 = in.mat[2][0];
    m21 = in.mat[2][1];
    m22 = in.mat[2][2];
    m23 = in.mat[2][3];
    m30 = in.mat[3][0];
    m31 = in.mat[3][1];
    m32 = in.mat[3][2];
    m33 = in.mat[3][3];
    out.mat[0][0] = m11 * (m22 * m33 - m32 * m23) - m12 * (m21 * m33 - m31 * m23) + m13 * (m21 * m32 - m31 * m22);
    out.mat[1][0] = -(m10 * (m22 * m33 - m32 * m23) - m12 * (m20 * m33 - m30 * m23) + m13 * (m20 * m32 - m30 * m22));
    out.mat[2][0] = m10 * (m21 * m33 - m31 * m23) - m11 * (m20 * m33 - m30 * m23) + m13 * (m20 * m31 - m30 * m21);
    out.mat[3][0] = -(m10 * (m21 * m32 - m31 * m22) - m11 * (m20 * m32 - m30 * m22) + m12 * (m20 * m31 - m30 * m21));
    out.mat[0][1] = -(m01 * (m22 * m33 - m32 * m23) - m02 * (m21 * m33 - m31 * m23) + m03 * (m21 * m32 - m31 * m22));
    out.mat[1][1] = m00 * (m22 * m33 - m32 * m23) - m02 * (m20 * m33 - m30 * m23) + m03 * (m20 * m32 - m30 * m22);
    out.mat[2][1] = -(m00 * (m21 * m33 - m31 * m23) - m01 * (m20 * m33 - m30 * m23) + m03 * (m20 * m31 - m30 * m21));
    out.mat[3][1] = m00 * (m21 * m32 - m31 * m22) - m01 * (m20 * m32 - m30 * m22) + m02 * (m20 * m31 - m30 * m21);
    out.mat[0][2] = m01 * (m12 * m33 - m32 * m13) - m02 * (m11 * m33 - m31 * m13) + m03 * (m11 * m32 - m31 * m12);
    out.mat[1][2] = -(m00 * (m12 * m33 - m32 * m13) - m02 * (m10 * m33 - m30 * m13) + m03 * (m10 * m32 - m30 * m12));
    out.mat[2][2] = m00 * (m11 * m33 - m31 * m13) - m01 * (m10 * m33 - m30 * m13) + m03 * (m10 * m31 - m30 * m11);
    out.mat[3][2] = -(m00 * (m11 * m32 - m31 * m12) - m01 * (m10 * m32 - m30 * m12) + m02 * (m10 * m31 - m30 * m11));
    out.mat[0][3] = -(m01 * (m12 * m23 - m22 * m13) - m02 * (m11 * m23 - m21 * m13) + m03 * (m11 * m22 - m21 * m12));
    out.mat[1][3] = m00 * (m12 * m23 - m22 * m13) - m02 * (m10 * m23 - m20 * m13) + m03 * (m10 * m22 - m20 * m12);
    out.mat[2][3] = -(m00 * (m11 * m23 - m21 * m13) - m01 * (m10 * m23 - m20 * m13) + m03 * (m10 * m21 - m20 * m11));
    out.mat[3][3] = m00 * (m11 * m22 - m21 * m12) - m01 * (m10 * m22 - m20 * m12) + m02 * (m10 * m21 - m20 * m11);
}

float igMatrix44f::determinant(const igMatrix44f &matrix) {
    float m10, m20, m30, m11, m21, m31, m12, m22,
        m32, m13, m23, m33, m00, m01, m02, m03;
    m00 = matrix.mat[0][0];
    m01 = matrix.mat[0][1];
    m02 = matrix.mat[0][2];
    m03 = matrix.mat[0][3];
    m10 = matrix.mat[1][0];
    m11 = matrix.mat[1][1];
    m12 = matrix.mat[1][2];
    m13 = matrix.mat[1][3];
    m20 = matrix.mat[2][0];
    m21 = matrix.mat[2][1];
    m22 = matrix.mat[2][2];
    m23 = matrix.mat[2][3];
    m30 = matrix.mat[3][0];
    m31 = matrix.mat[3][1];
    m32 = matrix.mat[3][2];
    m33 = matrix.mat[3][3];
    return m00 * (m11 * (m22 * m33 - m32 * m23) - m12 * (m21 * m33 - m31 * m23) + m13 * (m21 * m32 - m31 * m22)) -
           m01 * (m10 * (m22 * m33 - m32 * m23) - m12 * (m20 * m33 - m30 * m23) + m13 * (m20 * m32 - m30 * m22)) +
           m02 * (m10 * (m21 * m33 - m31 * m23) - m11 * (m20 * m33 - m30 * m23) + m13 * (m20 * m31 - m30 * m21)) -
           m03 * (m10 * (m21 * m32 - m31 * m22) - m11 * (m20 * m32 - m30 * m22) + m12 * (m20 * m31 - m30 * m21));
}

/* Loads a matrix from any address into vf1 to vf4, a row in each. */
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

/* Rotates count packed three-float vectors by the matrix's upper 3x3: result = v.x * row0 + v.y * row1 + v.z * row2. */
void igMatrix44f::transformVectors(igVec3f *vectorsIn, igVec3f *vectorsOut, unsigned int count) const {
    LoadVectorTransform(mat[0]);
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

/* Transforms count packed three-float points by the matrix and divides by w:
 * p = v.x * row0 + v.y * row1 + v.z * row2 + row3, result = p / p.w. */
void igMatrix44f::transformPoints(igVec3f *pointsIn, igVec3f *pointsOut, unsigned int count) const {
    LoadVectorTransform(mat[0]);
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
    float halfDepth = mat[3][2] / 2.0f;
    float sum = 1.0f + mat[2][2];
    float difference = 1.0f - mat[2][2];
    if (difference == 0.0f || sum == 0.0f || mat[0][0] == 0.0f) {
        return;
    }
    frustumNear = -halfDepth * (1.0f + sum / difference);
    frustumFar = halfDepth * (1.0f + difference / sum);
    float halfWidth = frustumNear / mat[0][0];
    frustumLeft = -(halfWidth * (1.0f - mat[2][0]));
    frustumRight = 2.0f * halfWidth + frustumLeft;
    frustumBottom = -(halfWidth * (1.0f - mat[2][1]));
    frustumTop = 2.0f * halfWidth + frustumBottom;
}
