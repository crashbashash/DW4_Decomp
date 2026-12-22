#ifndef DW4_MATHS_IGQUATERNIONF_H
#define DW4_MATHS_IGQUATERNIONF_H

#include "dw4/maths/igVec4f.h"

/* Alchemy's quaternion: a vector of the imaginary part and the real part (Alchemy 5.0 kit,
 * igMath/igQuaternionf.h). */
class igQuaternionf : public igVec4f {
public:
    igQuaternionf() : igVec4f() {}
    igQuaternionf(float a, float b, float c, float d) : igVec4f(a, b, c, d) {}

    /* The rotation of `mat`. */
    void setMatrix(const igMatrix44f &mat);
    /* A unit quaternion as a matrix, or as the first three elements of its first three rows only. */
    void getMatrix(igMatrix44f &matrix) const;
    void getRotationMatrix(igMatrix44f &matrix) const;
    void getRotationRadians(float &radiansX, float &radiansY, float &radiansZ) const;
    /* Interpolations along the shorter arc; lerp's result is normalized. */
    void lerp(float param, const igQuaternionf &quat1, const igQuaternionf &quat2);
    void slerp(float s, const igQuaternionf &q1, const igQuaternionf &q2);

    float length2() const { return vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2] + vec[3] * vec[3]; }
    float length() const { return sqrtf(length2()); }
    void normalize() { scale(1.0f / length()); }
};

#endif
