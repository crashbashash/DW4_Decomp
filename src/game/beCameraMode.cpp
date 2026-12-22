#include "dw4/support/reflected.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Bec {

void beCameraMode::stop() {
    if (_camera) _camera->deactivate();
}

void beCameraMode::start() {
    if (_camera) {
        _camera->activate();
        igViewModel *model = (igViewModel *)getModel();
        float hfov = _camera->_horizontalFieldOfView;
        float farPlane = _camera->_farPlane;
        float nearPlane = _camera->_nearPlane;
        model->_hfov = hfov;
        model->notifyAllViews(igNotifyEvent(igViewModel::k_hfov));
        model->_farPlane = farPlane;
        model->notifyAllViews(igNotifyEvent(igViewModel::k_farPlane));
        model->_nearPlane = (nearPlane == 0.0f) ? farPlane / 1000.0f : nearPlane;
        model->notifyAllViews(igNotifyEvent(igViewModel::k_nearPlane));
    }
}

/* Moves the view along the camera path by the world time since the last frame, 50 ms at most. */
void beCameraMode::transform(float deltaTime) {
    if (!_camera) return;
    if (_isFreeze) {
        _svWorldTimeL = _insight->_worldTime;
        return;
    }
    if (!_isEnd) {
        long long now = _insight->_worldTime;
        /* matching construct: hand sweep (about 25 spellings) — an unsigned delta with a signed clamp sets the daddu operand order */
        unsigned long long delta = _svWorldTimeL != 0 ? now - _svWorldTimeL : 0;
        if ((long long)delta > 50000000) delta = 50000000;
        _nowTimeL = delta + _nowTimeL;
        _svWorldTimeL = now;
        if (_nowTimeL >= _timeLength) {
            _isEnd = 1;
            _nowTimeL = _timeLength;
        }
    }
    igMatrix44f m;
    igViewModel *model = (igViewModel *)getModel();
    _cameraPath->getTransformMatrixInclusive(&m, _nowTimeL);
    /* The view takes the camera's rotation and place, not its scaling. */
    float rx = 0.0f, ry = 0.0f, rz = 0.0f;
    igVec3f trans;
    m.getRotationRadians(rx, ry, rz);
    igMatrix44f_GetTranslation(m.m, trans.vec);
    m.makeRotationRadians(rx, ry, rz);
    igMatrix44f_SetTranslation(m.m, trans.vec);
    model->_viewMatrix.invertOrthonormal(m);
    model->notifyAllViews(igNotifyEvent(igViewModel::k_viewMatrix));
}
}
}

namespace Gap {
namespace Viewer {

void igViewMode::keyEvent(Display::igKey::KEY_VALUES key, bool status)
{
}

void igViewMode::mouseMotionEvent(float x, float y)
{
}

void igViewMode::mouseButtonEvent(Display::igMouse::MOUSE_BUTTON button, bool status)
{
}

void igViewMode::controllerMotionEvent(int controllerNum, unsigned short joystick, float x, float y)
{
}

void igViewMode::controllerButtonEvent(int controllerNum, Display::igController::BUTTONS button, bool status)
{
}
}
}

