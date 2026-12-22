#include "dw4/viewer/igCameraMode.h"
#include "dw4/viewer/igFlyMode.h"
#include "dw4/viewer/igPickMode.h"
#include "dw4/viewer/igRotateMode.h"
#include "dw4/viewer/igViewModel.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igMath.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/scenegraph/igHit.h"
#include "dw4/support/version.h"

namespace Gap {
namespace Viewer {

static const float SPEED = 0.2f;
static const float SMOOTHNESS = 2.0f;
static const float ROTATION_SPEED = 60.0f;
static const float ROTATION_ACCEL = 2.0f * ROTATION_SPEED;

int igViewMode::isCompatible(igModel *model)
{
    return model->isOfType(igViewModel::getClassMeta());
}

void igViewMode::notify(const igNotifyEvent &event)
{
    if (event._field == igViewModel::k_viewMatrix) {
        computeInverseMatrix();
        computePositionAndAxis();
    } else if (event._field == igViewModel::k_position || event._field == igViewModel::k_direction ||
               event._field == igViewModel::k_viewUpVector) {
        computeViewMatrixFromAxis();
    } else if (event._eventType == igNotifyEvent::ATTACH) {
        computeInverseMatrix();
        computePositionAndAxis();
        start();
    } else if (event._eventType == igNotifyEvent::DETACH) {
        stop();
    }
}

void igViewMode::stop()
{
}

void igViewMode::start()
{
}

void igViewMode::computeInverseMatrix()
{
    igViewModel *model = (igViewModel *)getModel();
    _inverseMatrix.invert(model->_viewMatrix);
}

void igViewMode::computePositionAndAxis()
{
    igViewModel *model = (igViewModel *)getModel();
    igVec3f pos;
    _inverseMatrix.getTranslation(pos);
    model->_position = pos;
    model->notifyAllViews(igNotifyEvent(igViewModel::k_position, this));
    model->_direction.transformVector(g_vec3ZAxis, _inverseMatrix);
    model->_direction.negate();
    model->notifyAllViews(igNotifyEvent(igViewModel::k_direction, this));
    model->_viewLeftVector.transformVector(g_vec3XAxis, _inverseMatrix);
    model->notifyAllViews(igNotifyEvent(igViewModel::k_viewLeftVector, this));
}

void igViewMode::computeViewMatrixFromAxis()
{
    igViewModel *model = (igViewModel *)getModel();
    igVec3f pointed = model->_position;
    pointed.add(model->_direction);
    model->_viewMatrix.makeLookAt(model->_position, pointed, model->_viewUpVector);
}

void igCameraMode::setCameraPath(igGraphPath *cameraPath)
{
    if (cameraPath) {
        _cameraPath = cameraPath;
        _camera = Sg::igCamera::dynamicCast(cameraPath->getTop());
    }
}

void igCameraMode::stop()
{
    if (_camera)
        _camera->deactivate();
}

/* The far plane is this many times as far as the near one when the camera has no near plane of its own. */
static const float FAR_TO_NEAR = 1000.0f;

/* Shows the scene through the camera: switches it on and takes over its angle and its planes. */
void igCameraMode::start()
{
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
        model->_nearPlane = nearPlane == 0.0f ? farPlane / FAR_TO_NEAR : nearPlane;
        model->notifyAllViews(igNotifyEvent(igViewModel::k_nearPlane));
    }
}

void igCameraMode::transform(float deltaTime)
{
    if (!_camera)
        return;
    igMatrix44f m;
    igViewModel *model = (igViewModel *)getModel();
    _cameraPath->getTransformMatrixInclusive(&m, model->_drawTime);
    /* The view takes the camera's rotation and place, not its scaling. */
    float rx = 0.0f, ry = 0.0f, rz = 0.0f;
    m.getRotationRadians(rx, ry, rz);
    igVec3f trans;
    m.getTranslation(trans);
    m.makeRotationRadians(rx, ry, rz);
    m.setTranslation(trans);
    model->_viewMatrix.invertOrthonormal(m);
    model->notifyAllViews(igNotifyEvent(igViewModel::k_viewMatrix));
}

void igFlyMode::keyEvent(Display::igKey::KEY_VALUES key, bool status)
{
    switch (key) {
    case Display::igKey::KEYPAD_ADD:
        if (status) _speed *= 1.5f;
        break;
    case Display::igKey::KEYPAD_SUBTRACT:
        if (status) _speed /= 1.5f;
        break;
    case Display::igKey::KEYPAD_8:
        _moveDirection[2] += status ? 1.0f : -1.0f;
        break;
    case Display::igKey::KEYPAD_2:
        _moveDirection[2] -= status ? 1.0f : -1.0f;
        break;
    case Display::igKey::PAGE_UP:
        _moveDirection[1] -= status ? 1.0f : -1.0f;
        break;
    case Display::igKey::PAGE_DOWN:
        _moveDirection[1] += status ? 1.0f : -1.0f;
        break;
    case Display::igKey::KEYPAD_4:
        _moveDirection[0] += status ? 1.0f : -1.0f;
        break;
    case Display::igKey::KEYPAD_6:
        _moveDirection[0] -= status ? 1.0f : -1.0f;
        break;
    case Display::igKey::Z:
        if (status) _aiming = !_aiming;
        resetAiming();
        break;
    }
}

void igFlyMode::mouseButtonEvent(Display::igMouse::MOUSE_BUTTON button, bool pressed)
{
    switch (button) {
    case Display::igMouse::LEFT_BUTTON:
        _moveDirection[2] += pressed ? 1.0f : -1.0f;
        break;
    case Display::igMouse::RIGHT_BUTTON:
        _moveDirection[2] -= pressed ? 1.0f : -1.0f;
        break;
    case Display::igMouse::MIDDLE_BUTTON:
        if (pressed) {
            _aiming = !_aiming;
            resetAiming();
        }
        break;
    }
}

void igFlyMode::mouseMotionEvent(float x, float y)
{
    _mousePos.set(x, y);
}

void igFlyMode::controllerMotionEvent(int controllerNum, unsigned short joystick, float x, float y)
{
    if (joystick == 0)
        _joystickR.set(x, y);
    else if (joystick == 1)
        _joystickT.set(-x, 0.0f, y);
}

void igFlyMode::resetAiming()
{
}

/* Moves the view as the keys and the stick ask. The speed changes only gradually: by no more than SMOOTHNESS allows in the
 * time. */
void igFlyMode::translate(float deltaTime)
{
    float largestChange = SMOOTHNESS * _speed * deltaTime;
    igVec3f translation = _moveDirection;
    translation.add(_joystickT);
    translation.scale(_speed);
    igVec3f change = translation;
    change.subtract(_lastTranslation);
    float length = change.length();
    if (length > largestChange) {
        change.scale(largestChange / length);
        translation.add(change, _lastTranslation);
    }
    _lastTranslation = translation;
    translation.scale(deltaTime);
    igViewModel *model = (igViewModel *)getModel();
    model->_viewMatrix.postTranslation(translation);
}

/* Turns the view as the stick asks, about the scene's up vector and about its own x axis, with the same gradual change. */
void igFlyMode::rotate(float deltaTime)
{
    float largestChange = ROTATION_ACCEL * deltaTime;
    igVec2f rotation = _joystickR;
    rotation.scale(ROTATION_SPEED);
    igVec2f change = rotation;
    change.subtract(_lastRotation);
    float length = change.length();
    if (length > largestChange) {
        change.scale(largestChange / length);
        rotation.add(change, _lastRotation);
    }
    _lastRotation = rotation;
    rotation.scale(deltaTime);
    igViewModel *model = (igViewModel *)getModel();
    igVec3f up;
    up.transformVector(model->_sceneUpVector, model->_viewMatrix);
    up.normalize();
    model->_viewMatrix.postRotation(rotation[0], up);
    model->_viewMatrix.postRotation(rotation[1], g_vec3XAxis);
}

/* Degrees the view turns for a mouse move of 1, up and down and to the sides. */
static const float AIM_PITCH = 30.0f;
static const float AIM_HEADING = 60.0f;

/* Turns the view with the mouse: to the sides about the scene's up vector, up and down about its own x axis. */
void igFlyMode::aim()
{
    igViewModel *model = (igViewModel *)getModel();
    if (_lastAimValid) {
        float pitch = AIM_PITCH * (_mousePos[1] - _lastAim[1]);
        float heading = AIM_HEADING * (_mousePos[0] - _lastAim[0]);
        igVec3f up;
        up.transformVector(model->_sceneUpVector, model->_viewMatrix);
        up.normalize();
        model->_viewMatrix.postRotation(heading, up);
        model->_viewMatrix.postRotation(-pitch, g_vec3XAxis);
    }
    _lastAim = _mousePos;
    _lastAimValid = true;
}

void igFlyMode::transform(float deltaTime)
{
    igViewModel *model = (igViewModel *)getModel();
    translate(deltaTime);
    if (_aiming) aim();
    rotate(deltaTime);
    model->notifyAllViews(igNotifyEvent(igViewModel::k_viewMatrix));
}

/* The view flies the faster, the farther it is from what is selected. */
void igFlyMode::start()
{
    _aiming = false;
    _lastAim.set(0.0f, 0.0f);
    _lastTranslation.set(0.0f, 0.0f, 0.0f);
    _lastRotation.set(0.0f, 0.0f);
    _lastAimValid = false;
    igViewModel *model = (igViewModel *)getModel();
    igVec3f toCenter = model->_selectedCenter;
    toCenter.subtract(model->_position);
    _speed = toCenter.length() * SPEED;
}

void igFlyMode::stop()
{
    if (_aiming) {
        _aiming = false;
        resetAiming();
    }
}

void igRotateMode::keyEvent(Display::igKey::KEY_VALUES key, bool status)
{
    if (_maya && (key == Display::igKey::LEFT_ALT || key == Display::igKey::RIGHT_ALT))
        _active = status;
    if (key == Display::igKey::LEFT_SHIFT || key == Display::igKey::RIGHT_SHIFT) {
        _constraint = status;
        _constraintAxis = NONE;
    }
}

void igRotateMode::mouseButtonEvent(Display::igMouse::MOUSE_BUTTON button, bool pressed)
{
    switch (button) {
    case Display::igMouse::LEFT_BUTTON:
        _leftMouseActive = pressed;
        break;
    case Display::igMouse::MIDDLE_BUTTON:
        _middleMouseActive = pressed;
        break;
    case Display::igMouse::RIGHT_BUTTON:
        _rightMouseActive = pressed;
        break;
    }
    _constraintAxis = NONE;
}

/* With the constraint key held the drag keeps to the axis it first moved along. */
void igRotateMode::mouseMotionEvent(float x, float y)
{
    igViewModel *model = (igViewModel *)getModel();
    if (_active) {
        igVec2f delta(x, y);
        delta.subtract(_lastMousePos);
        if (_constraint) {
            if (_constraintAxis == NONE) {
                if (igAbsf(delta[0]) > igAbsf(delta[1]) * model->_ratio) _constraintAxis = CONSTRAINT_X;
                else _constraintAxis = CONSTRAINT_Y;
            }
            if (_constraintAxis == CONSTRAINT_X) delta[1] = 0.0f;
            else delta[0] = 0.0f;
        }
        if (_maya) mouseMotionMaya(delta);
        else mouseMotionNormal(delta);
    }
    _lastMousePos.set(x, y);
}

/* The left button rotates, the middle one pans and the right one rolls and zooms. */
void igRotateMode::mouseMotionNormal(const igVec2f &delta)
{
    igViewModel *model = (igViewModel *)getModel();
    if (_leftMouseActive) {
        _head += delta[0] * IGPIf;
        _pitch += delta[1] * IGPIf;
    }
    if (_middleMouseActive) {
        _translation.set(delta[0], delta[1] / model->_ratio, 0);
        _translation.scale(_distance / 2.0f);
    }
    if (_rightMouseActive) {
        _roll += delta[0] * IGPIf;
        _zoom *= 1 + delta[1] / 2.0f;
    }
}

/* The left button rotates, the middle one pans and both together zoom. */
void igRotateMode::mouseMotionMaya(const igVec2f &delta)
{
    igViewModel *model = (igViewModel *)getModel();
    if (_leftMouseActive) {
        if (_middleMouseActive) {
            _zoom *= 1 - delta[0] / 2.0f;
        } else {
            _head += delta[0] * IGPIf;
            _pitch += delta[1] * IGPIf;
        }
    } else if (_middleMouseActive) {
        _translation.set(delta[0], delta[1] / model->_ratio, 0);
        _translation.scale(_distance / 2.0f);
    }
}

void igRotateMode::controllerMotionEvent(int controllerNum, unsigned short joystick, float x, float y)
{
    if (joystick == 0)
        _joystickR.set(x, y);
    else if (joystick == 1)
        _joystickT.set(x, y);
}

/* Nothing is turned or moved yet; the view turns about the centre of what is selected. */
void igRotateMode::start()
{
    igViewModel *model = (igViewModel *)getModel();
    _constraint = false;
    _constraintAxis = NONE;
    _active = !_maya;
    _head = 0.0f;
    _roll = 0.0f;
    _pitch = 0.0f;
    _zoom = 1.0f;
    _translation = g_vec3Zero;
    igVec3f toCenter = model->_selectedCenter;
    toCenter.subtract(model->_position);
    _distance = toCenter.length();
}

#if VERSION >= VERSION_EUR
static inline void turn(igMatrix44f &matrix, float radians, const igVec3f &axis)
#else
/* The angle is taken by reference: a field is read again after the test for 0. */
static inline void turn(igMatrix44f &matrix, const float &radians, const igVec3f &axis)
#endif
{
    matrix.postRotationRadians(radians, axis);
}

/* What a stick held fully over adds, as a part of ROTATION_SPEED. */
static const float STICK_SPEED = 0.1f;

/* Turns the view about the selection's centre by what the sticks and the mouse have gathered since the last frame, then
 * starts gathering anew. As in Maya, the heading can go about the scene's up vector instead of the view's. */
void igRotateMode::transform(float deltaTime)
{
    igViewModel *model = (igViewModel *)getModel();
    float speed = ROTATION_SPEED * deltaTime;
    _head += STICK_SPEED * speed * _joystickR[0];
    _pitch += STICK_SPEED * speed * _joystickR[1];
    _roll += STICK_SPEED * speed * _joystickT[0];
    _zoom *= 1.0f - _joystickT[1] * speed * STICK_SPEED;

    if (_active) {
        /* the selection's centre to the origin, turn, and back out, nearer or farther by the zoom */
        igVec3f position;
        position.transformPoint(model->_selectedCenter, model->_viewMatrix);
        position.negate();
        model->_viewMatrix.postTranslation(position);
        if (_maya) {
            if (_head != 0.0f) {
                igVec3f up;
                up.transformVector(model->_sceneUpVector, model->_viewMatrix);
                up.normalize();
                turn(model->_viewMatrix, _head, up);
            }
        } else if (_head != 0.0f) {
            turn(model->_viewMatrix, _head, g_vec3YAxis);
        }
        if (_pitch != 0.0f) turn(model->_viewMatrix, -_pitch, g_vec3XAxis);
        if (_roll != 0.0f) turn(model->_viewMatrix, _roll, g_vec3ZAxis);
        position.scale(-_zoom);
        position.add(_translation);
        _distance = position.length();
        model->_viewMatrix.postTranslation(position);
        model->notifyAllViews(igNotifyEvent(igViewModel::k_viewMatrix));
    }

    _head = 0.0f;
    _roll = 0.0f;
    _pitch = 0.0f;
    _zoom = 1.0f;
    _translation = g_vec3Zero;
}

/* The mode whose traversal is running, for its hit function. */
static igPickMode *pickMode = 0;

static Sg::IG_TRAVERSAL_RETURN hitFunction(Sg::igTraversal *trav, Sg::igNode *node, igHit *hit)
{
    if (pickMode)
        pickMode->hit(hit);
    return Sg::IG_TRAVERSAL_CONTINUE;
}

void igPickMode::transform(float deltaTime)
{
    Gui::igGuiSystemModel *guiModel = _guiSystem->getModel();
    igVec2f translation = _joystickT;
    if (translation != g_vec2Zero) {
        translation.scale(deltaTime);
        guiModel->_mousePosition.add(translation);
        guiModel->notifyAllViews(igNotifyEvent(Gui::igGuiSystemModel::k_mousePosition));
    }
}

void igPickMode::controllerMotionEvent(int controllerNum, unsigned short joystick, float x, float y)
{
    if (joystick == 0)
        _joystickT.set(x, y);
}

void igPickMode::mouseButtonEvent(Display::igMouse::MOUSE_BUTTON button, bool pressed)
{
    if (pressed) {
        if (button == Display::igMouse::LEFT_BUTTON) {
            pick();
        } else if (button == Display::igMouse::RIGHT_BUTTON) {
            _parameters->_selectedObject = 0;
            _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_selectedObject));
        }
    }
}

void igPickMode::controllerButtonEvent(int controllerNum, Display::igController::BUTTONS button, bool status)
{
    if (button == Display::igController::RIGHT_PAD_DOWN_BUTTON && status)
        pick();
}

void igPickMode::start()
{
    _inverseProjectionMatrix.invert(_parameters->_projectionMatrix);
    igSmartPointer<Sg::igProbe> probe = Sg::igProbe::_instantiateRef();
    probe->appendRay(_ray, Math::igRay::BOTH_SIDES);
    _intersectTraversal->setProbe(probe);
    _intersectTraversal->_mode = 0;
    _intersectTraversal->setMode(Sg::igIntersectTraversal::RAYS_POLYGON);
    _intersectTraversal->setHitFunction(hitFunction);
    _intersectTraversal->setUserTimeState(true);
    if (_guiSystem) {
        _savedCursor = _guiSystem->getMouseCursor();
        _savedCursorState = _guiSystem->getMouseCursorVisible();
        _guiSystem->setMouseCursor(_cursor);
        _guiSystem->showCursor(true);
    }
}

void igPickMode::stop()
{
    if (_guiSystem) {
        _guiSystem->setMouseCursor(_savedCursor);
        _guiSystem->showCursor(_savedCursorState);
    }
}

/* Keeps the path to the nearest thing the ray has hit. */
void igPickMode::hit(igHit *hit)
{
    Sg::igNodeList *path = hit->_path;
    if (hit->_len <= _impactLength) {
        _hit = true;
        _impactLength = hit->_len;
        _hitPath = igSmartPointer<Sg::igGraphPath>(Sg::igGraphPath::_instantiateRef());
        _hitPath->configure(path);
    }
}

void igPickMode::pick()
{
    igViewModel *model = (igViewModel *)getModel();
    Gui::igGuiSystemModel *guiModel = _guiSystem->getModel();
    igVec3f point(guiModel->_mousePosition[0], guiModel->_mousePosition[1], 1.0f);
    point.transformPoint(point, _inverseProjectionMatrix);
    _ray->make(g_vec3Zero, point);
    _ray->transform(_inverseMatrix);
    _impactLength = _ray->_len;
    _hit = false;
    _hitPath = 0;
    _intersectTraversal->reset();
    _intersectTraversal->setTimeAsLong(model->_drawTime);
    pickMode = this;
    _intersectTraversal->apply(_parameters->_scene);
    pickMode = 0;
    _parameters->_selectedObject = _hitPath;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_selectedObject));
}
}
}

igVec4f g_whiteColor(1.0f, 1.0f, 1.0f, 1.0f);
igVec4f g_redColor(1.0f, 0.0f, 0.0f, 1.0f);
