namespace Gap {
namespace Sg {

void igTransformSequence::setMatrix(int i, const igMatrix44f *matrix) {
    float rotation[16];
    float inverseScale[3];
    igVec3f &translation = _xlateList->get(i);
    translation[0] = matrix->m[12];
    translation[1] = matrix->m[13];
    translation[2] = matrix->m[14];
    float *scale = _scaleList->get(i).vec;
    for (int axis = 0; axis < 3; axis++) {
        const float *row = &matrix->m[axis * 4];
        scale[axis] = sqrtf(row[0] * row[0] + row[1] * row[1] + row[2] * row[2]);
    }
    igMatrix44f_Copy(rotation, matrix->m);
    if (igMatrix44f_Determinant(matrix->m) < 0.0f) {
        scale[0] = -scale[0];
        scale[1] = -scale[1];
        scale[2] = -scale[2];
    }
    {
        float z;
        float y;
        float x;
        z = 1.0f / scale[2];
        x = 1.0f / scale[0];
        y = 1.0f / scale[1];
        inverseScale[0] = x;
        inverseScale[2] = z;
        inverseScale[1] = y;
    }
    igMatrix44f_PreScale(rotation, inverseScale);
    ((igQuaternionf &)_quatList->get(i)).setMatrix(*(igMatrix44f *)rotation);
}

void igTransformSequence::getMatrix(int i, igMatrix44f *matrix) const {
    ((igQuaternionf &)_quatList->get(i)).getMatrix(*matrix);
    const igVec3f &translation = _xlateList->get(i);
    float x = translation[0];
    float y = translation[1];
    float z = translation[2];
    if (!(_centerOfRotation.vec[0] == 0.0f && _centerOfRotation.vec[1] == 0.0f && _centerOfRotation.vec[2] == 0.0f)) {
        igVec3f rotated;
        Vec3f_TransformDirection(rotated.vec, _centerOfRotation.vec, matrix->m);
        x = x - rotated.vec[0];
        y = y - rotated.vec[1];
        z = z - rotated.vec[2];
        x = x + _centerOfRotation.vec[0];
        y = y + _centerOfRotation.vec[1];
        z = z + _centerOfRotation.vec[2];
    }
    matrix->m[12] = x;
    matrix->m[13] = y;
    matrix->m[14] = z;
    igMatrix44f_PreScale(matrix->m, _scaleList->get(i).vec);
}

bool igTransformSequence::isTransformable() const {
    return !(_centerOfRotation != g_vec3Zero);
}

void igTransformSequence::transform(const igMatrix44f &matrix)
{
    int count = getKeyFrameCount();
    for (int i = 0; i < count; i++) {
        igMatrix44f key;
        getMatrix(i, &key);
        igMatrix44f_Multiply(key.m, key.m, matrix.m);
        setMatrix(i, &key);
        _centerOfRotation = g_vec3Zero;
    }
}
}
}

/* How many whole {cycleTime}s {time} holds, and the time into the last one. The last answer is kept: every track of
 * an animation asks for the same one. */
unsigned int getCycleTime(long long time, long long cycleTime, long long *deltaTime) {
    static long long lastTime;
    static long long lastCycleTime;
    static unsigned int lastCycle;
    static long long lastDeltaTime;
    if (lastTime == time && cycleTime == lastCycleTime) {
        *deltaTime = lastDeltaTime;
        return lastCycle;
    }
    lastTime = time;
    lastCycleTime = cycleTime;
    long long cycle = (unsigned long long)time / (unsigned long long)cycleTime;
    long long rest = time - cycle * cycleTime;
    lastDeltaTime = rest;
    *deltaTime = rest;
    lastCycle = (unsigned int)cycle;
    return lastCycle;
}

