namespace Gap {
namespace Sg {

void igTransformSequence::setMatrix(int i, const igMatrix44f *matrix) {
    float inverseScale[3];
    igVec3f &translation = _xlateList->get(i);
    translation[0] = matrix->mat[3][0];
    translation[1] = matrix->mat[3][1];
    translation[2] = matrix->mat[3][2];
    float *scale = _scaleList->get(i).vec;
    for (int axis = 0; axis < 3; axis++) {
        const float *row = &matrix->mat[axis][0];
        scale[axis] = sqrtf(row[0] * row[0] + row[1] * row[1] + row[2] * row[2]);
    }
    igMatrix44f rotation(*matrix);
    if (igMatrix44f::determinant(*matrix) < 0.0f) {
        scale[0] = -scale[0];
        scale[1] = -scale[1];
        scale[2] = -scale[2];
    }
    {
        float z = 1.0f / scale[2];
        float x = 1.0f / scale[0];
        float y = 1.0f / scale[1];
        inverseScale[0] = x;
        inverseScale[2] = z;
        inverseScale[1] = y;
    }
    rotation.preScale(*(igVec3f *)inverseScale);
    ((igQuaternionf &)_quatList->get(i)).setMatrix(rotation);
}

void igTransformSequence::getMatrix(int i, igMatrix44f *matrix) const {
    ((igQuaternionf &)_quatList->get(i)).getMatrix(*matrix);
    const igVec3f &translation = _xlateList->get(i);
    float x = translation[0];
    float y = translation[1];
    float z = translation[2];
    if (!(_centerOfRotation.vec[0] == 0.0f && _centerOfRotation.vec[1] == 0.0f && _centerOfRotation.vec[2] == 0.0f)) {
        igVec3f rotated;
        rotated.transformVector(_centerOfRotation, *matrix);
        x = x - rotated.vec[0];
        y = y - rotated.vec[1];
        z = z - rotated.vec[2];
        x = x + _centerOfRotation.vec[0];
        y = y + _centerOfRotation.vec[1];
        z = z + _centerOfRotation.vec[2];
    }
    matrix->mat[3][0] = x;
    matrix->mat[3][1] = y;
    matrix->mat[3][2] = z;
    matrix->preScale(_scaleList->get(i));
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
        key.multiply(key, matrix);
        setMatrix(i, &key);
        _centerOfRotation = g_vec3Zero;
    }
}

void igTransformSequence::setUniformTimeState(bool enabled) {
    _uniformTimeEnabled = enabled;
}

void igTransformSequence::reset() {
    _lastTime = 1;
}

bool igTransformSequence::evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags) {
    igMatrix44f matrix(0);
    bool result = ((igTransformSource *)this)->getMatrix(matrix, time, cachedLastTimeFrame, flags);
    ((igQuaternionf *)quaternion)->setMatrix(matrix);
    return result;
}

igQuaternionfList *igTransformSequence::getQuaternionList() {
    return _quatList;
}

igVec3fList *igTransformSequence::getScaleList() {
    return _scaleList;
}
}
}
