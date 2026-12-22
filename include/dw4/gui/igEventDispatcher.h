#ifndef DW4_GUI_IGEVENTDISPATCHER_H
#define DW4_GUI_IGEVENTDISPATCHER_H

#include "dw4/windowinput/igInterfaceManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igEventReceiverOrderedList.h"
#include "dw4/windowinput/igController.h"
#include "dw4/windowinput/igControllerManager.h"
#include "dw4/windowinput/igInputEnums.h"
#include "dw4/windowinput/igMouse.h"
#include "dw4/windowinput/igWindow.h"

namespace Gap {
namespace Gui {
/* Passes each input event on to the receivers, in their order. 20 bytes. */
class igEventDispatcher : public igInterfaceManager {
public:
    igSmartPointer<igEventReceiverOrderedList> _receivers; /* +12 */
    igSmartPointer<igControllerManager> _controllerManager; /* +16 */
    IG_OBJECT_DEFINE(igEventDispatcher)
private:
    static igMetaField *k_receivers;
public:
    static igMetaField *k_controllerManager;
    inline igControllerManager *getControllerManager() const { return _controllerManager; }
    void setWindow(Display::igWindow *window);
    void appendReceiver(igEventReceiver *receiver);
    void removeReceiver(igEventReceiver *receiver);
    void appendReceiverDependency(const void *before, const void *after);
    void removeReceiverDependency(const void *before, const void *after);
    virtual void mouseMotion(Display::igWindow *window, Display::igMouse *mouse);
    virtual void mouseButtonDown(Display::igWindow *window, Display::igMouse *mouse, Display::igMouse::MOUSE_BUTTON button);
    virtual void mouseButtonUp(Display::igWindow *window, Display::igMouse *mouse, Display::igMouse::MOUSE_BUTTON button);
    virtual void windowMove(Display::igWindow *window, int positionX, int positionY);
    virtual void windowResize(Display::igWindow *window, int width, int height);
    virtual void windowClose(Display::igWindow *window);
    virtual void controllerJoystickMotion(Display::igWindow *window, Display::igController *controller, unsigned short joystick, float x, float y);
    virtual void controllerButtonDown(Display::igWindow *window, Display::igController *controller, Display::igController::BUTTONS button);
    virtual void controllerButtonUp(Display::igWindow *window, Display::igController *controller, Display::igController::BUTTONS button);
    virtual void controllerButtonPressure(Display::igWindow *window, Display::igController *controller, Display::igController::BUTTONS button, float pressure);
    virtual void controllerConnection(Display::igWindow *window, Display::igController *controller);
    virtual void controllerDisconnection(Display::igWindow *window, Display::igController *controller);
    virtual void controllerSlider(Display::igWindow *window, Display::igController *controller, unsigned short slider, float value);
    virtual void controllerPointOfView(Display::igWindow *window, Display::igController *controller, unsigned short pov, float value);
    virtual void keyDown(Display::igWindow *window, Display::igKey::KEY_VALUES key);
    virtual void keyUp(Display::igWindow *window, Display::igKey::KEY_VALUES key);
};
}
}

#endif
