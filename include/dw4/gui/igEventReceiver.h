#ifndef DW4_GUI_IGEVENTRECEIVER_H
#define DW4_GUI_IGEVENTRECEIVER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/windowinput/igController.h"
#include "dw4/windowinput/igInputEnums.h"
#include "dw4/windowinput/igMouse.h"
#include "dw4/windowinput/igWindow.h"

namespace Gap {
namespace Gui {
/* Gets the events of keyboard, mouse, controllers and window. 8 bytes. */
class igEventReceiver : public igObject {
public:
    IG_OBJECT_DEFINE(igEventReceiver)
    virtual bool keyEvent(Display::igKey::KEY_VALUES key, bool status) { return false; }
    virtual bool mouseMotionEvent(float x, float y) { return false; }
    virtual bool mouseButtonEvent(Display::igMouse::MOUSE_BUTTON button, bool status) { return false; }
    virtual bool controllerMotionEvent(int controllerNum, unsigned short joystick, float x, float y) { return false; }
    virtual bool controllerButtonEvent(int controllerNum, Display::igController::BUTTONS button, bool status) { return false; }
    virtual bool controllerButtonPressureEvent(int controllerNum, Display::igController::BUTTONS button, float pressure) { return false; }
    virtual bool controllerSlider(int controllerNum, unsigned short joystick, float value) { return false; }
    virtual bool controllerPointOfView(int controllerNum, unsigned short pov, float value) { return false; }
    virtual bool controllerConnectionEvent(int controllerNum, bool status) { return false; }
    virtual bool windowResizeEvent(int width, int height) { return false; }
    virtual bool windowMoveEvent(int X, int Y) { return false; }
    virtual bool windowCloseEvent() { return false; }
};
}
}

#endif
