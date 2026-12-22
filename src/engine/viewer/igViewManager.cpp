#include "dw4/gui/igFieldSynchronizer.h"
#include "dw4/scenegraph/igBoundingBoxesMaker.h"
#include "dw4/viewer/igViewManager.h"
#include "dw4/viewer/igViewerParameters.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igOutput.h"
#include "dw4/insight/igCommandLine.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/support/version.h"

namespace Gap {
namespace Viewer {

/* Keeps each field of the view model and the field of the same name in the viewer's parameters `vp` equal, with a synchronizer for
 * each pair. */
void igViewManager::attachToViewerParameters(igViewerParameters *vp)
{
    igSmartPointer<Gui::igFieldSynchronizer> synchronizer;
    synchronizer = Gui::igFieldSynchronizer::_instantiateRef();
    synchronizer->appendModelAndField(_viewModel, igViewModel::k_viewMatrix);
    synchronizer->appendModelAndField(vp, igViewerParameters::k_viewMatrix);
    _synchronizers->append(synchronizer);
    synchronizer = Gui::igFieldSynchronizer::_instantiateRef();
    synchronizer->appendModelAndField(_viewModel, igViewModel::k_ratio);
    synchronizer->appendModelAndField(vp, igViewerParameters::k_ratio);
    _synchronizers->append(synchronizer);
    synchronizer = Gui::igFieldSynchronizer::_instantiateRef();
    synchronizer->appendModelAndField(_viewModel, igViewModel::k_hfov);
    synchronizer->appendModelAndField(vp, igViewerParameters::k_hfov);
    _synchronizers->append(synchronizer);
    synchronizer = Gui::igFieldSynchronizer::_instantiateRef();
    synchronizer->appendModelAndField(_viewModel, igViewModel::k_nearPlane);
    synchronizer->appendModelAndField(vp, igViewerParameters::k_nearPlane);
    _synchronizers->append(synchronizer);
    synchronizer = Gui::igFieldSynchronizer::_instantiateRef();
    synchronizer->appendModelAndField(_viewModel, igViewModel::k_farPlane);
    synchronizer->appendModelAndField(vp, igViewerParameters::k_farPlane);
    _synchronizers->append(synchronizer);
    synchronizer = Gui::igFieldSynchronizer::_instantiateRef();
    synchronizer->appendModelAndField(_viewModel, igViewModel::k_drawTime);
    synchronizer->appendModelAndField(vp, igViewerParameters::k_drawTime);
    _synchronizers->append(synchronizer);
}

void igViewManager::setViewMode(igViewMode *viewMode)
{
    if (_viewMode) _viewMode->setModel(0);
    _viewMode = viewMode;
    if (viewMode) viewMode->setModel(_viewModel);
}

/* How far the view stands from what it shows, in sizes of that. */
static const float VIEW_DISTANCE = 1.5f;

/* A time is divided by this to fit into an int, at the cost of its last digits: units of about a quarter of a millisecond. */
static const int TIME_FACTOR = 1 << 18;
#define SECONDS_PER_NANOSECOND 1.e-9f

/* Moves the view on by a time in nanoseconds; the mode wants seconds. */
void igViewManager::transform(long long deltaTime)
{
    int scaledDelta = (int)(deltaTime / TIME_FACTOR);
    float delta = (float)scaledDelta * SECONDS_PER_NANOSECOND * TIME_FACTOR;
    _viewMode->transform(delta);
}

void igViewMode::transform(float deltaTime)
{
}

void igViewManager::setUpVector(const igVec3f &vector)
{
    _viewModel->_sceneUpVector = vector;
    _viewModel->notifyAllViews(igNotifyEvent(igViewModel::k_sceneUpVector));
}

/* The centre of `geometry`'s bounding box and the length of its diagonal, over every sequence or at `time`. */
void igViewManager::getObjectProps(igNode *geometry, igVec3f *center, float *len, bool allSequences, long long time)
{
    igSmartPointer<Sg::igBoundingBoxesMaker> helper = Sg::igBoundingBoxesMaker::_instantiateRef();
    if (allSequences) helper->setUseWholeAnimation();
    else helper->setTime(time);
    igSmartPointer<Math::igAABox> box(helper->getBoundingBox(geometry));
    /* The maker hands the box over with a reference of its own. */
    box->release();
    if (box->isEmpty()) {
        center->set(0.0f, 0.0f, 0.0f);
        *len = 0.0f;
    } else {
        box->getCenter(*center);
        igVec3f diagonal;
        diagonal.subtract(box->_max, box->_min);
        *len = diagonal.length();
    }
}

bool igViewManager::keyEvent(Display::igKey::KEY_VALUES key, bool status)
{
    _viewMode->keyEvent(key, status);
    return true;
}

/* Looks at the scene from one and a half of its sizes away, across its up vector. */
void igViewManager::resetView(igNode *sceneRoot)
{
    igVec3f center(0.0f, 0.0f, 0.0f);
    float length = 0.0f;
    getObjectProps(sceneRoot, &center, &length, true, -1);
    if (length == 0.0f) length = 1.0f;
    length *= VIEW_DISTANCE;
    igVec3f position;
    igVec3f up = _viewModel->_sceneUpVector;
    position.set(up[2], up[0], up[1]);
#if VERSION >= VERSION_EUR
    position.scale(length);
#else
    position *= length;
#endif
    position.add(center);

    _viewModel->_viewMatrix.makeLookAt(position, center, up);
    _viewModel->notifyAllViews(igNotifyEvent(igViewModel::k_viewMatrix));
    _viewModel->_selectedCenter = center;
    _viewModel->_selectedLength = length;
}

/* Takes the angle of view from the defaults, and the near and far planes too unless they are to follow the scene: then a
 * hundredth of its size and three times it. */
void igViewManager::resetProjection(igNode *sceneRoot)
{
    igVec3f center;
    float size;
    getObjectProps(sceneRoot, &center, &size, true, -1);
    Insight::igViewerDefaults *defaults = Insight::igViewerDefaults::getInstance();
    if (size > 0.0f && defaults->autoPlanes) {
        _viewModel->_nearPlane = size / 100.0f;
        _viewModel->_farPlane = size * 3.0f;
    } else {
        _viewModel->_nearPlane = defaults->nearPlane;
        _viewModel->_farPlane = defaults->farPlane;
    }
    _viewModel->notifyAllViews(igNotifyEvent(igViewModel::k_nearPlane));
    _viewModel->notifyAllViews(igNotifyEvent(igViewModel::k_farPlane));
    _viewModel->_hfov = defaults->hfov;
    _viewModel->notifyAllViews(igNotifyEvent(igViewModel::k_hfov));
    Insight::igViewerDefaults::releaseInstance();
}

/* Looks at the selection's centre from where the view is, or (`resetPosition`) from one and a half of its sizes away. */
void igViewManager::centerOnSelected(bool resetPosition)
{
    igVec3f center = _viewModel->_selectedCenter;
    if (resetPosition) {
        igVec3f position;
        igVec3f up = _viewModel->_sceneUpVector;
        float distance = VIEW_DISTANCE * _viewModel->_selectedLength;
        position.set(up[2], up[0], up[1]);
        position.scale(distance);
        position.add(center);
        _viewModel->_viewMatrix.makeLookAt(position, center, up);
    } else {
        _viewModel->_viewMatrix.makeLookAt(_viewModel->_position, center, _viewModel->_viewUpVector);
    }
    _viewModel->notifyAllViews(igNotifyEvent(igViewModel::k_viewMatrix));
}

/* Moves the view along its line to the selection's centre until the selection fills it. */
void igViewManager::fitSelected()
{
    igVec3f center = _viewModel->_selectedCenter;
    igVec3f position = _viewModel->_position;
    position.subtract(center);
    float distance = position.length();
    if (distance == 0.0) {
        position = _viewModel->_direction;    /* already there: back off along the line of sight */
        distance = 1;
    }
    position.scale(VIEW_DISTANCE * _viewModel->_selectedLength / distance);
    position.add(center);
    _viewModel->_viewMatrix.makeLookAt(position, center, _viewModel->_viewUpVector);
    _viewModel->notifyAllViews(igNotifyEvent(igViewModel::k_viewMatrix));
}

bool igViewManager::mouseMotionEvent(float x, float y)
{
    _viewMode->mouseMotionEvent(x, y);
    return true;
}

bool igViewManager::mouseButtonEvent(Display::igMouse::MOUSE_BUTTON button, bool status)
{
    _viewMode->mouseButtonEvent(button, status);
    return true;
}

/* Pulls each stick axis `trigger` towards zero, and to zero inside it. */
static void sharpen(float &x, float &y, float trigger)
{
    if (x > trigger) x -= trigger;
    else if (x < -trigger) x += trigger;
    else x = 0.0f;
    if (y > trigger) y -= trigger;
    else if (y < -trigger) y += trigger;
    else y = 0.0f;
}

bool igViewManager::controllerMotionEvent(int controllerNum, unsigned short joystick, float x, float y)
{
    sharpen(x, y, 0.3f);
    _viewMode->controllerMotionEvent(controllerNum, joystick, x, y);
    return true;
}

bool igViewManager::controllerButtonEvent(int controllerNum, Display::igController::BUTTONS button, bool status)
{
    _viewMode->controllerButtonEvent(controllerNum, button, status);
    return true;
}

bool igViewManager::windowResizeEvent(int width, int height)
{
    _viewModel->_ratio = float(width) / float(height);
    _viewModel->notifyAllViews(igNotifyEvent(igViewModel::k_ratio));
    return false;
}

void igViewManager::dumpMatrix()
{
    const float (*mat)[4] = _viewModel->_viewMatrix.mat;
    IG_REPORT_ALWAYS(INFO, ("current view matrix :\n"
                            "%.8f,\t%.8f,\t%.8f,\t%.8f,\n"
                            "%.8f,\t%.8f,\t%.8f,\t%.8f,\n"
                            "%.8f,\t%.8f,\t%.8f,\t%.8f,\n"
                            "%.8f,\t%.8f,\t%.8f,\t%.8f\n",
                            mat[0][0], mat[0][1], mat[0][2], mat[0][3], mat[1][0], mat[1][1], mat[1][2], mat[1][3],
                            mat[2][0], mat[2][1], mat[2][2], mat[2][3], mat[3][0], mat[3][1], mat[3][2], mat[3][3]));

    igMatrix44f inverseView;
    inverseView.invert(_viewModel->_viewMatrix);
    mat = inverseView.mat;
    IG_REPORT_ALWAYS(INFO, ("current inverse view matrix :\n"
                            "%.8f,\t%.8f,\t%.8f,\t%.8f,\n"
                            "%.8f,\t%.8f,\t%.8f,\t%.8f,\n"
                            "%.8f,\t%.8f,\t%.8f,\t%.8f,\n"
                            "%.8f,\t%.8f,\t%.8f,\t%.8f\n",
                            mat[0][0], mat[0][1], mat[0][2], mat[0][3], mat[1][0], mat[1][1], mat[1][2], mat[1][3],
                            mat[2][0], mat[2][1], mat[2][2], mat[2][3], mat[3][0], mat[3][1], mat[3][2], mat[3][3]));
}

/* The fields have their first values: the mode by which the view is moved is told which view that is. */
void igViewManager::userResetFields(bool resetPersistent)
{
    _viewMode->setModel(_viewModel);
}
}
}
