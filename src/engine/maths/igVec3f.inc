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

void Vec3f_TransformDirection(float *out, const float *v, const float *m) {
    float x = v[0];
    float y = v[1];
    float z = v[2];
    out[0] = x * m[0] + y * m[4] + z * m[8];
    out[1] = x * m[1] + y * m[5] + z * m[9];
    out[2] = x * m[2] + y * m[6] + z * m[10];
}

void Vec3f_TransformProjective(float *out, const float *v, const float *m) {
    float x = v[0], y = v[1], z = v[2];
    float w;
    out[0] = m[12] + (x * m[0] + y * m[4] + z * m[8]);
    out[1] = m[13] + (x * m[1] + y * m[5] + z * m[9]);
    out[2] = m[14] + (x * m[2] + y * m[6] + z * m[10]);
    w = m[15] + (x * m[3] + y * m[7] + z * m[11]);
    if (w != 1.0f) {
        float inv;
        if (igAbsf(w) < IGMINVALUE) w = IGMINVALUE;
        inv = 1.0f / w;
        out[0] *= inv; out[1] *= inv; out[2] *= inv;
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
