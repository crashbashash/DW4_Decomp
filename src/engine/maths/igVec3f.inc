void igVec3f::cross(const igVec3f &vector1, const igVec3f &vector2) {
    float x = vector1.vec[1] * vector2.vec[2] - vector1.vec[2] * vector2.vec[1];
    float y = vector1.vec[2] * vector2.vec[0] - vector1.vec[0] * vector2.vec[2];
    float z = vector1.vec[0] * vector2.vec[1] - vector1.vec[1] * vector2.vec[0];
    set(x, y, z);
}

void igVec3f::cross(const igVec3f &vector) {
    float x = vec[1] * vector.vec[2] - vec[2] * vector.vec[1];
    float y = vec[2] * vector.vec[0] - vec[0] * vector.vec[2];
    float z = vec[0] * vector.vec[1] - vec[1] * vector.vec[0];
    set(x, y, z);
}

IG_MATH_SPATIAL_REGION igVec3f::getOctant() const {
    if (vec[0] < 0.0f) {
        if (vec[1] < 0.0f)
            return vec[2] < 0.0f ? IG_MATH_SPATIAL_REGION_XN_YN_ZN : IG_MATH_SPATIAL_REGION_XN_YN_ZP;
        return vec[2] < 0.0f ? IG_MATH_SPATIAL_REGION_XN_YP_ZN : IG_MATH_SPATIAL_REGION_XN_YP_ZP;
    }
    if (vec[1] < 0.0f)
        return vec[2] < 0.0f ? IG_MATH_SPATIAL_REGION_XP_YN_ZN : IG_MATH_SPATIAL_REGION_XP_YN_ZP;
    return vec[2] < 0.0f ? IG_MATH_SPATIAL_REGION_XP_YP_ZN : IG_MATH_SPATIAL_REGION_XP_YP_ZP;
}

void igVec3f::lerp(const float scalar, const igVec3f &vector1, const igVec3f &vector2) {
    vec[0] = vector1[0] + scalar * (vector2[0] - vector1[0]);
    vec[1] = vector1[1] + scalar * (vector2[1] - vector1[1]);
    vec[2] = vector1[2] + scalar * (vector2[2] - vector1[2]);
}

void igVec3f::transformVector(const igVec3f &vector, const igMatrix44f &matrix) {
    float x = vector[0];
    float y = vector[1];
    float z = vector[2];
    vec[0] = x * matrix.mat[0][0] + y * matrix.mat[1][0] + z * matrix.mat[2][0];
    vec[1] = x * matrix.mat[0][1] + y * matrix.mat[1][1] + z * matrix.mat[2][1];
    vec[2] = x * matrix.mat[0][2] + y * matrix.mat[1][2] + z * matrix.mat[2][2];
}

void igVec3f::transformPoint(const igVec3f &point, const igMatrix44f &matrix) {
    float x = point[0], y = point[1], z = point[2];
    float w;
    vec[0] = matrix.mat[3][0] + (x * matrix.mat[0][0] + y * matrix.mat[1][0] + z * matrix.mat[2][0]);
    vec[1] = matrix.mat[3][1] + (x * matrix.mat[0][1] + y * matrix.mat[1][1] + z * matrix.mat[2][1]);
    vec[2] = matrix.mat[3][2] + (x * matrix.mat[0][2] + y * matrix.mat[1][2] + z * matrix.mat[2][2]);
    w = matrix.mat[3][3] + (x * matrix.mat[0][3] + y * matrix.mat[1][3] + z * matrix.mat[2][3]);
    if (w != 1.0f) {
        float inv;
        if (igAbsf(w) < IGMINVALUE) w = IGMINVALUE;
        inv = 1.0f / w;
        vec[0] *= inv; vec[1] *= inv; vec[2] *= inv;
    }
}

void igVec3f::bezierInterpolate(float ratio, const igVec3f &p1, const igVec3f &p2, const igVec3f &p3, const igVec3f &p4) {
    igVec3f p12, p23, p34, left, right;
    p12.lerp(ratio, p1, p2);
    p23.lerp(ratio, p2, p3);
    p34.lerp(ratio, p3, p4);
    left.lerp(ratio, p12, p23);
    right.lerp(ratio, p23, p34);
    lerp(ratio, left, right);
}
