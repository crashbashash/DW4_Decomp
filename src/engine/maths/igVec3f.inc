void Vec3_Lerp(float *out, float t, const float *from, const float *to) {
    float start;

    start = from[0];
    out[0] = start + t * (to[0] - start);
    start = from[1];
    out[1] = start + t * (to[1] - start);
    start = from[2];
    out[2] = start + t * (to[2] - start);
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
        if (absf(w) < 5e-7f) w = 5e-7f;
        inv = 1.0f / w;
        out[0] *= inv; out[1] *= inv; out[2] *= inv;
    }
}

void Vec3_Bezier(float *out, const float *from, const float *controlPoint1, const float *controlPoint2, const float *to, float t) {
    igVec3f fromControl, control, controlTo, left, right;
    Vec3_Lerp(fromControl.vec, t, from, controlPoint1);
    Vec3_Lerp(control.vec, t, controlPoint1, controlPoint2);
    Vec3_Lerp(controlTo.vec, t, controlPoint2, to);
    Vec3_Lerp(left.vec, t, fromControl.vec, control.vec);
    Vec3_Lerp(right.vec, t, control.vec, controlTo.vec);
    Vec3_Lerp(out, t, left.vec, right.vec);
}

