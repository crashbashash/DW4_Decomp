static inline bool isUnitLength(float length) { return igAbsf(igAbsf(length) - 1.0f) < 1e-6; }

void igBillboard_BuildRotation(float *matrix, const float *upVector, const float *direction) {
    igVec3f right;
    igVec3f forward;
    igVec3f up;
    igVec3f dir;
    up.set(upVector);
    up.normalize();
    dir.set(direction);
    dir.normalize();
    if (isUnitLength(up.dot(dir))) {
        right.set(1.0f, 0.0f, 0.0f);
        if (isUnitLength(up.dot(right))) {
            forward.set(0.0f, 0.0f, 1.0f);
            right.cross(up, forward);
            right.normalize();
            forward.cross(right, up);
            forward.normalize();
        } else {
            forward.cross(right, up);
            forward.normalize();
            right.cross(up, forward);
            right.normalize();
        }
    } else {
        right.cross(up, dir);
        right.normalize();
        forward.cross(right, *(const igVec3f *)upVector);
        forward.normalize();
    }
    matrix[0] = right[0];
    matrix[1] = right[1];
    matrix[2] = right[2];
    matrix[3] = 0.0f;
    matrix[4] = up[0];
    matrix[5] = up[1];
    matrix[6] = up[2];
    matrix[7] = 0.0f;
    matrix[8] = forward[0];
    matrix[9] = forward[1];
    matrix[10] = forward[2];
    matrix[11] = 0.0f;
    matrix[14] = 0.0f;
    matrix[13] = 0.0f;
    matrix[12] = 0.0f;
    matrix[15] = 1.0f;
}

namespace Gap {
namespace Sg {

/* Turns the billboard to face the camera: `matrix` gets the billboard's rotation for its mode and the
 * model-view position moved by the billboard's origin. */
void igBillboard::computeTransform(igMatrix44f *matrix, const igMatrix44f *modelMat, const igMatrix44f *viewMatInv) {
    igVec3f position;
    igVec3f up;
    igVec3f origin;
    modelMat->getTranslation(position);
    origin.transformVector(_origin, *modelMat);
    position.add(origin);
    igVec3f viewPosition(viewMatInv->m[12], viewMatInv->m[13], viewMatInv->m[14]);
    igVec3f direction = viewPosition - position;
    switch (_mode) {
    case 1:
        up.transformVector(_axis, *modelMat);
        break;
    case 2: {
        igVec3f side;
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        side.cross(up, direction);
        up.cross(direction, side);
        break;
    }
    case 3:
        if (viewMatInv != 0) {
            igVec3f viewUp;
            igVec3f side;
            viewUp[0] = 0.0f;
            viewUp[1] = 1.0f;
            viewUp[2] = 0.0f;
            viewUp.transformVector(viewUp, *viewMatInv);
            side.cross(viewUp, direction);
            side.scale(1.0f / sqrtf(side.dot(side)));
            up.cross(direction, side);
            up.scale(1.0f / sqrtf(up.dot(up)));
        }
        break;
    case 0:
    default:
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        break;
    }
    igBillboard_BuildRotation(matrix->m, up.vec, direction.vec);
    matrix->setTranslation(position);
}
}
}
