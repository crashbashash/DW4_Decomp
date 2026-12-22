#ifndef DW4_WINDOWINPUT_IGINTERFACEMANAGER_H
#define DW4_WINDOWINPUT_IGINTERFACEMANAGER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/windowinput/igController.h"
#include "dw4/windowinput/igEventProducerList.h"
#include "dw4/windowinput/igInputEnums.h"
#include "dw4/windowinput/igMouse.h"
#include "dw4/windowinput/igWindow.h"

namespace Gap {
namespace Display {
/* Asks the event producers for their events and gets them, one function for each kind. 12 bytes. */
class igInterfaceManager : public igObject {
public:
    igSmartPointer<igEventProducerList> _devices;  /* +8 */
    IG_ABSTRACT_OBJECT_DEFINE(igInterfaceManager)
private:
    static igMetaField *k_devices;
public:
    static igMetaEnum *getKEY_VALUESMetaEnum();
    virtual void handleEvents();
    virtual void addEventProducer(igEventProducer *device);
    virtual void removeAllEventProducers();
    virtual void mouseMotion(igWindow *window, igMouse *mouse) = 0;
    virtual void mouseButtonDown(igWindow *window, igMouse *mouse, igMouse::MOUSE_BUTTON button) = 0;
    virtual void mouseButtonUp(igWindow *window, igMouse *mouse, igMouse::MOUSE_BUTTON button) = 0;
    virtual void windowMove(igWindow *window, int positionX, int positionY) = 0;
    virtual void windowResize(igWindow *window, int width, int height) = 0;
    virtual void windowClose(igWindow *window) = 0;
    virtual void controllerJoystickMotion(igWindow *window, igController *controller, unsigned short joystick, float x, float y) = 0;
    virtual void controllerButtonDown(igWindow *window, igController *controller, igController::BUTTONS button) = 0;
    virtual void controllerButtonUp(igWindow *window, igController *controller, igController::BUTTONS button) = 0;
    virtual void controllerButtonPressure(igWindow *window, igController *controller, igController::BUTTONS button, float pressure) = 0;
    virtual void controllerConnection(igWindow *window, igController *controller) = 0;
    virtual void controllerDisconnection(igWindow *window, igController *controller) = 0;
    virtual void controllerSlider(igWindow *window, igController *controller, unsigned short slider, float value) = 0;
    virtual void controllerPointOfView(igWindow *window, igController *controller, unsigned short pov, float value) = 0;
    virtual void keyDown(igWindow *window, igKey::KEY_VALUES key) = 0;
    virtual void keyUp(igWindow *window, igKey::KEY_VALUES key) = 0;
};
}
}

#endif
