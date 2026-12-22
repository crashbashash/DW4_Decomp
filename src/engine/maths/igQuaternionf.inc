/* Ken Shoemake's Qt_FromMatrix (Graphics Gems IV, "Polar Matrix Decomposition"): it takes the largest component from the
 * diagonal first, so that nothing is divided by a number near zero. A trace of 0 or more makes w large enough. */
void igQuaternionf::setMatrix(const igMatrix44f &mat) {
    const float *m = mat.mat[0];
    float trace = m[10] + (m[0] + m[5]);
    if (trace >= 0.0f) {
        float root = sqrtf(1.0f + trace);
        vec[3] = 0.5f * root;
        root = 0.5f / root;
        vec[0] = root * (m[9] - m[6]);
        vec[1] = root * (m[2] - m[8]);
        vec[2] = root * (m[4] - m[1]);
        return;
    }
    int largest = 0;
    if (m[5] > m[0]) largest = 1;
    if (m[10] > ((const float (*)[4])m)[largest][largest]) largest = 2;
    switch (largest) {
    case 0: {
        float root = sqrtf(m[15] + (m[0] - (m[5] + m[10])));
        vec[0] = 0.5f * root;
        root = 0.5f / root;
        vec[1] = root * (m[1] + m[4]);
        vec[2] = root * (m[8] + m[2]);
        vec[3] = root * (m[9] - m[6]);
        break;
    }
    case 1: {
        float root = sqrtf(m[15] + (m[5] - (m[10] + m[0])));
        vec[1] = 0.5f * root;
        root = 0.5f / root;
        vec[2] = root * (m[6] + m[9]);
        vec[0] = root * (m[1] + m[4]);
        vec[3] = root * (m[2] - m[8]);
        break;
    }
    case 2: {
        float root = sqrtf(m[15] + (m[10] - (m[0] + m[5])));
        vec[2] = 0.5f * root;
        root = 0.5f / root;
        vec[0] = root * (m[8] + m[2]);
        vec[1] = root * (m[6] + m[9]);
        vec[3] = root * (m[4] - m[1]);
        break;
    }
    }
}

/* The first three elements of the matrix's first three rows, from a unit quaternion. */
static inline void setRotationElements(float *m, const igQuaternionf &quaternion) {
    float x2, y2, z2, wx, wy, wz, xx, xy, xz, yy, yz, zz, w, x, y, z;
    x = quaternion.vec[0];
    y = quaternion.vec[1];
    z = quaternion.vec[2];
    w = quaternion.vec[3];
    x2 = 2.0f * x;
    y2 = 2.0f * y;
    z2 = 2.0f * z;
    wx = x2 * w;
    wy = y2 * w;
    wz = z2 * w;
    xx = x2 * x;
    xy = y2 * x;
    xz = z2 * x;
    yy = y2 * y;
    yz = z2 * y;
    zz = z2 * z;
    m[0] = 1.0f - (yy + zz);
    m[1] = xy - wz;
    m[2] = xz + wy;
    m[4] = xy + wz;
    m[5] = 1.0f - (xx + zz);
    m[6] = yz - wx;
    m[8] = xz - wy;
    m[9] = yz + wx;
    m[10] = 1.0f - (xx + yy);
}

void igQuaternionf::getMatrix(igMatrix44f &matrix) const {
    setRotationElements(matrix.mat[0], *this);
    matrix.mat[0][3] = 0.0f;
    matrix.mat[1][3] = 0.0f;
    matrix.mat[2][3] = 0.0f;
    matrix.mat[3][0] = 0.0f;
    matrix.mat[3][1] = 0.0f;
    matrix.mat[3][2] = 0.0f;
    matrix.mat[3][3] = 1.0f;
}

void igQuaternionf::getRotationMatrix(igMatrix44f &matrix) const {
    setRotationElements(matrix.mat[0], *this);
}

void igQuaternionf::getRotationRadians(float &radiansX, float &radiansY, float &radiansZ) const {
    igMatrix44f matrix;

    matrix.makeQuaternion(*this);
    radiansY = igAsinf(-matrix.mat[0][2]);
    if (cosf(radiansY) != 0.0f) {
        radiansX = atan2f(matrix.mat[1][2], matrix.mat[2][2]);
        radiansZ = atan2f(matrix.mat[0][1], matrix.mat[0][0]);
    } else {
        radiansY = atan2f(matrix.mat[1][0], matrix.mat[1][1]);
        radiansZ = 0.0f;
    }
}

/* The spherical interpolation's two weights as polynomials in the interpolation factor s and the quaternions' cosine c:
 * the rows go with s, s^2, s^3 and 1, the columns with c, c^2, c^3 and 1. */
float quaternionSlerpFromWeights[4][4] __attribute__((aligned(16))) = {
    { -1.67769766f, 0.932855904f, -0.301663756f, 0.0465055406f },
    { 2.26251626f, -1.13500059f, 0.355032355f, -1.48254812f },
    { -0.584818542f, 0.202144668f, -0.0533686206f, 0.436042517f },
    { 0.0039327261f, -0.00403263187f, 0.00146585365f, 0.99863404f },
};

float quaternionSlerpToWeights[4][4] __attribute__((aligned(16))) = {
    { -1.09287894f, 0.730710685f, -0.248294786f, 1.61046302f },
    { 0.508060098f, -0.528565109f, 0.194925562f, -0.17442055f },
    { 0.58481884f, -0.202145636f, 0.0533692576f, -0.436042488f },
    { 0.00393273169f, -0.0040326342f, 0.00146585039f, -0.00136594765f },
};

/* Quaternions whose cosine is no farther than this from 1 are interpolated linearly. */
#define SLERP_LINEAR_LIMIT 0.08f

/* Interpolates spherically from one quaternion to another along the shorter arc; nearly equal ones are
 * interpolated linearly. */
void igQuaternionf::slerp(float s, const igQuaternionf &q1, const igQuaternionf &q2) {
    const float *from = q1.vec;
    float cosine = q1.dot(q2);

    igVec4f target;
    if (cosine < 0.0f) {
        cosine = -cosine;
        target[0] = -1.0f * q2[0];
        target[1] = -1.0f * q2[1];
        target[2] = -1.0f * q2[2];
        target[3] = -1.0f * q2[3];
    } else {
        target[0] = q2[0];
        target[1] = q2[1];
        target[2] = q2[2];
        target[3] = q2[3];
    }
    if (1.0f - cosine > SLERP_LINEAR_LIMIT) {
        int cosineBits;
        int factorBits;
        asm volatile {
            mfc1 cosineBits, cosine
            mfc1 factorBits, s
            qmtc2 cosineBits, vf1
            qmtc2 factorBits, vf2
        }
        const float *fromWeights = quaternionSlerpFromWeights[0];
        const float *toWeights = quaternionSlerpToWeights[0];
        /* c is the cosine and s the factor. Out: vf15.w and vf16.w the weights of from and to, vf17 from. */
        asm volatile {
            /* vf1 = (c, c^2, c^3, 1), vf2.xyz = (s, s^2, s^3), between the loads of the two tables */
            vmulw.w vf1, vf0, vf0w
            vaddx.yz vf1, vf0, vf1x
            vaddx.yz vf2, vf0, vf2x
            lqc2 vf3, 0(fromWeights)
            lqc2 vf4, 16(fromWeights)
            vmulx.yz vf1, vf1, vf1x
            vmulx.yz vf2, vf2, vf2x
            lqc2 vf5, 32(fromWeights)
            lqc2 vf6, 48(fromWeights)
            lqc2 vf7, 0(toWeights)
            vmulx.z vf1, vf1, vf1x
            vmulx.z vf2, vf2, vf2x
            lqc2 vf8, 16(toWeights)
            lqc2 vf9, 32(toWeights)
            lqc2 vf10, 48(toWeights)
            /* vf11 = s * row0 + s^2 * row1 + s^3 * row2 + row3 of the from table, vf12 of the to table */
            vmulax.xyzw ACC, vf3, vf2x
            vmadday.xyzw ACC, vf4, vf2y
            vmaddaz.xyzw ACC, vf5, vf2z
            vmaddw.xyzw vf11, vf6, vf0w
            vmulax.xyzw ACC, vf7, vf2x
            vmadday.xyzw ACC, vf8, vf2y
            vmaddaz.xyzw ACC, vf9, vf2z
            vmaddw.xyzw vf12, vf10, vf0w
            /* times the powers of c, and the four products added up in w */
            vmul.xyzw vf13, vf11, vf1
            vmul.xyzw vf14, vf12, vf1
            vaddax.w ACC, vf13, vf13x
            vmadday.w ACC, vf0, vf13y
            vmaddz.w vf15, vf0, vf13z
            vaddax.w ACC, vf14, vf14x
            vmadday.w ACC, vf0, vf14y
            vmaddz.w vf16, vf0, vf14z
            mtsab from, 0
            lq a2, 0(from)
            lq a3, 16(from)
            qfsrv a2, a3, a2
            qmtc2 a2, vf17
        }
        const float *shorter = target.vec;
        float *out = vec;
        /* out = from * its weight + shorter * its weight, from and to any address */
        asm volatile {
            mtsab shorter, 0
            lq a2, 0(shorter)
            lq a3, 16(shorter)
            qfsrv a2, a3, a2
            qmtc2 a2, vf18
            vmulaw.xyzw ACC, vf17, vf15w
            vmaddw.xyzw vf19, vf18, vf16w
            qmfc2 a2, vf19
            sw a2, 0(out)
            prot3w a3, a2
            pcpyud a2, a2, a2
            sw a3, 4(out)
            sw a2, 8(out)
            prot3w a2, a2
            sw a2, 12(out)
        }
    } else {
        float fromWeight = 1.0f - s;
        vec[0] = fromWeight * q1[0] + s * target[0];
        vec[1] = fromWeight * q1[1] + s * target[1];
        vec[2] = fromWeight * q1[2] + s * target[2];
        vec[3] = fromWeight * q1[3] + s * target[3];
    }
}

void igQuaternionf::lerp(float param, const igQuaternionf &quat1, const igQuaternionf &quat2) {
    float x, y, z, w;
    if (quat1.dot(quat2) < 0.0f) {
        x = -1.0f * quat2.vec[0];
        y = -1.0f * quat2.vec[1];
        z = -1.0f * quat2.vec[2];
        w = -1.0f * quat2.vec[3];
    } else {
        x = quat2.vec[0];
        y = quat2.vec[1];
        z = quat2.vec[2];
        w = quat2.vec[3];
    }
    float weight1 = 1.0f - param;
    vec[0] = weight1 * quat1.vec[0] + param * x;
    vec[1] = weight1 * quat1.vec[1] + param * y;
    vec[2] = weight1 * quat1.vec[2] + param * z;
    vec[3] = weight1 * quat1.vec[3] + param * w;
    normalize();
}
