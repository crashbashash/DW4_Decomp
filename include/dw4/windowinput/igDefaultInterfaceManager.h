#ifndef DW4_WINDOWINPUT_IGDEFAULTINTERFACEMANAGER_H
#define DW4_WINDOWINPUT_IGDEFAULTINTERFACEMANAGER_H

#include "dw4/windowinput/igInterfaceManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/windowinput/igController.h"
#include "dw4/windowinput/igInputEnums.h"
#include "dw4/windowinput/igMouse.h"
#include "dw4/windowinput/igWindow.h"

namespace Gap {
namespace Display {
/* Passes each kind of event to a function that the program sets. 76 bytes. */
class igDefaultInterfaceManager : public igInterfaceManager {
public:
    int _mouseMotionFunction;                      /* +12 */
    int _mouseButtonDownFunction;                  /* +16 */
    int _mouseButtonUpFunction;                    /* +20 */
    int _windowMoveFunction;                       /* +24 */
    int _windowResizeFunction;                     /* +28 */
    int _windowCloseFunction;                      /* +32 */
    int _controllerJoystickMotionFunction;         /* +36 */
    int _controllerButtonDownFunction;             /* +40 */
    int _controllerButtonUpFunction;               /* +44 */
    int _controllerButtonPressureFunction;         /* +48 */
    int _controllerConnectionFunction;             /* +52 */
    int _controllerDisconnectionFunction;          /* +56 */
    int _controllerSliderFunction;                 /* +60 */
    int _controllerPointOfViewFunction;            /* +64 */
    int _keyDownFunction;                          /* +68 */
    int _keyUpFunction;                            /* +72 */
    IG_OBJECT_DEFINE(igDefaultInterfaceManager)
private:
    static igMetaField *k_mouseMotionFunction;
public:
    static igMetaField *k_mouseButtonDownFunction;
    static igMetaField *k_mouseButtonUpFunction;
    static igMetaField *k_windowMoveFunction;
    static igMetaField *k_windowResizeFunction;
    static igMetaField *k_windowCloseFunction;
    static igMetaField *k_controllerJoystickMotionFunction;
    static igMetaField *k_controllerButtonDownFunction;
    static igMetaField *k_controllerButtonUpFunction;
    static igMetaField *k_controllerButtonPressureFunction;
    static igMetaField *k_controllerConnectionFunction;
    static igMetaField *k_controllerDisconnectionFunction;
    static igMetaField *k_controllerSliderFunction;
    static igMetaField *k_controllerPointOfViewFunction;
    static igMetaField *k_keyDownFunction;
    static igMetaField *k_keyUpFunction;
    typedef void igMouseMotionFunction(igWindow *window, igMouse *mouse);
    inline igMouseMotionFunction *getMouseMotionFunction() const { return (igMouseMotionFunction *)_mouseMotionFunction; }
    typedef void igMouseButtonDownFunction(igWindow *window, igMouse *mouse, igMouse::MOUSE_BUTTON button);
    inline igMouseButtonDownFunction *getMouseButtonDownFunction() const { return (igMouseButtonDownFunction *)_mouseButtonDownFunction; }
    typedef void igMouseButtonUpFunction(igWindow *window, igMouse *mouse, igMouse::MOUSE_BUTTON button);
    inline igMouseButtonUpFunction *getMouseButtonUpFunction() const { return (igMouseButtonUpFunction *)_mouseButtonUpFunction; }
    typedef void igWindowMoveFunction(igWindow *window, int positionX, int positionY);
    inline igWindowMoveFunction *getWindowMoveFunction() const { return (igWindowMoveFunction *)_windowMoveFunction; }
    typedef void igWindowResizeFunction(igWindow *window, int width, int height);
    inline igWindowResizeFunction *getWindowResizeFunction() const { return (igWindowResizeFunction *)_windowResizeFunction; }
    typedef bool igWindowCloseFunction(igWindow *window);
    inline igWindowCloseFunction *getWindowCloseFunction() const { return (igWindowCloseFunction *)_windowCloseFunction; }
    typedef void igControllerJoystickMotionFunction(igWindow *window, igController *controller, unsigned short joystick, float x, float y);
    inline igControllerJoystickMotionFunction *getControllerJoystickMotionFunction() const { return (igControllerJoystickMotionFunction *)_controllerJoystickMotionFunction; }
    typedef void igControllerButtonDownFunction(igWindow *window, igController *controller, igController::BUTTONS button);
    inline igControllerButtonDownFunction *getControllerButtonDownFunction() const { return (igControllerButtonDownFunction *)_controllerButtonDownFunction; }
    typedef void igControllerButtonUpFunction(igWindow *window, igController *controller, igController::BUTTONS button);
    inline igControllerButtonUpFunction *getControllerButtonUpFunction() const { return (igControllerButtonUpFunction *)_controllerButtonUpFunction; }
    typedef void igControllerButtonPressureFunction(igWindow *window, igController *controller, igController::BUTTONS button, float pressure);
    inline igControllerButtonPressureFunction *getControllerButtonPressureFunction() const { return (igControllerButtonPressureFunction *)_controllerButtonPressureFunction; }
    typedef void igControllerConnectionFunction(igWindow *window, igController *controller);
    inline igControllerConnectionFunction *getControllerConnectionFunction() const { return (igControllerConnectionFunction *)_controllerConnectionFunction; }
    typedef void igControllerDisconnectionFunction(igWindow *window, igController *controller);
    inline igControllerDisconnectionFunction *getControllerDisconnectionFunction() const { return (igControllerDisconnectionFunction *)_controllerDisconnectionFunction; }
    typedef void igControllerSliderFunction(igWindow *window, igController *controller, unsigned short slider, float value);
    inline igControllerSliderFunction *getControllerSliderFunction() const { return (igControllerSliderFunction *)_controllerSliderFunction; }
    typedef void igControllerPointOfViewFunction(igWindow *window, igController *controller, unsigned short pov, float value);
    inline igControllerPointOfViewFunction *getControllerPointOfViewFunction() const { return (igControllerPointOfViewFunction *)_controllerPointOfViewFunction; }
    typedef void igKeyDownFunction(igWindow *window, igKey::KEY_VALUES key);
    inline igKeyDownFunction *getKeyDownFunction() const { return (igKeyDownFunction *)_keyDownFunction; }
    typedef void igKeyUpFunction(igWindow *window, igKey::KEY_VALUES key);
    inline igKeyUpFunction *getKeyUpFunction() const { return (igKeyUpFunction *)_keyUpFunction; }
    virtual void mouseMotion(igWindow *window, igMouse *mouse);
    virtual void mouseButtonDown(igWindow *window, igMouse *mouse, igMouse::MOUSE_BUTTON button);
    virtual void mouseButtonUp(igWindow *window, igMouse *mouse, igMouse::MOUSE_BUTTON button);
    virtual void windowMove(igWindow *window, int positionX, int positionY);
    virtual void windowResize(igWindow *window, int width, int height);
    virtual void windowClose(igWindow *window);
    virtual void controllerJoystickMotion(igWindow *window, igController *controller, unsigned short joystick, float x, float y);
    virtual void controllerButtonDown(igWindow *window, igController *controller, igController::BUTTONS button);
    virtual void controllerButtonUp(igWindow *window, igController *controller, igController::BUTTONS button);
    virtual void controllerButtonPressure(igWindow *window, igController *controller, igController::BUTTONS button, float pressure);
    virtual void controllerConnection(igWindow *window, igController *controller);
    virtual void controllerDisconnection(igWindow *window, igController *controller);
    virtual void controllerSlider(igWindow *window, igController *controller, unsigned short slider, float value);
    virtual void controllerPointOfView(igWindow *window, igController *controller, unsigned short pov, float value);
    virtual void keyDown(igWindow *window, igKey::KEY_VALUES key);
    virtual void keyUp(igWindow *window, igKey::KEY_VALUES key);
};
}
}

#endif
