#ifndef DW4_VIEWER_IGVIEWMODE_H
#define DW4_VIEWER_IGVIEWMODE_H

#include "dw4/gui/igView.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gui/igNotifyEvent.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/windowinput/igController.h"
#include "dw4/windowinput/igInputEnums.h"
#include "dw4/windowinput/igMouse.h"
#include "dw4/windowinput/igWindow.h"

namespace Gap {
namespace Viewer {
/* A way to move the camera. 76 bytes. */
class igViewMode : public igView {
public:
    igMatrix44f _inverseMatrix;                    /* +12 */
    IG_OBJECT_DEFINE(igViewMode)
    static igMetaField *k_inverseMatrix;
    virtual int isCompatible(igModel *model);
    virtual void notify(const igNotifyEvent &event);
    virtual void keyEvent(Display::igKey::KEY_VALUES key, bool status);
    virtual void mouseMotionEvent(float x, float y);
    virtual void mouseButtonEvent(Display::igMouse::MOUSE_BUTTON button, bool status);
    virtual void controllerMotionEvent(int controllerNum, unsigned short joystick, float x, float y);
    virtual void controllerButtonEvent(int controllerNum, Display::igController::BUTTONS button, bool status);
    virtual void transform(float deltaTime);
    virtual void start();
    virtual void stop();
    void computeInverseMatrix();
    void computePositionAndAxis();
    void computeViewMatrixFromAxis();
};
}
}

#endif
