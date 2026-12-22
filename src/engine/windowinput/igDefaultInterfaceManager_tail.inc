namespace Gap {
namespace Display {

void igDefaultInterfaceManager::mouseMotion(igWindow *window, igMouse *mouse)
{
    igMouseMotionFunction *function = getMouseMotionFunction();
    if (function != 0)
        function(window, mouse);
}

void igDefaultInterfaceManager::mouseButtonDown(igWindow *window, igMouse *mouse, igMouse::MOUSE_BUTTON button)
{
    igMouseButtonDownFunction *function = getMouseButtonDownFunction();
    if (function != 0)
        function(window, mouse, button);
}

void igDefaultInterfaceManager::mouseButtonUp(igWindow *window, igMouse *mouse, igMouse::MOUSE_BUTTON button)
{
    igMouseButtonUpFunction *function = getMouseButtonUpFunction();
    if (function != 0)
        function(window, mouse, button);
}

void igDefaultInterfaceManager::windowMove(igWindow *window, int positionX, int positionY)
{
    igWindowMoveFunction *function = getWindowMoveFunction();
    if (function != 0)
        function(window, positionX, positionY);
}

void igDefaultInterfaceManager::windowResize(igWindow *window, int width, int height)
{
    igWindowResizeFunction *function = getWindowResizeFunction();
    if (function != 0)
        function(window, width, height);
}

void igDefaultInterfaceManager::windowClose(igWindow *window)
{
    bool close = true;
    igWindowCloseFunction *function = getWindowCloseFunction();
    if (function != 0)
        close = function(window);
    if (close)
        window->close();
}

void igDefaultInterfaceManager::keyDown(igWindow *window, igKey::KEY_VALUES key)
{
    igKeyDownFunction *function = getKeyDownFunction();
    if (function != 0)
        function(window, key);
}

void igDefaultInterfaceManager::keyUp(igWindow *window, igKey::KEY_VALUES key)
{
    igKeyUpFunction *function = getKeyUpFunction();
    if (function != 0)
        function(window, key);
}

void igDefaultInterfaceManager::controllerJoystickMotion(igWindow *window, igController *controller, unsigned short joystick, float x, float y)
{
    igControllerJoystickMotionFunction *function = getControllerJoystickMotionFunction();
    if (function != 0)
        function(window, controller, joystick, x, y);
}

void igDefaultInterfaceManager::controllerButtonDown(igWindow *window, igController *controller, igController::BUTTONS button)
{
    igControllerButtonDownFunction *function = getControllerButtonDownFunction();
    if (function != 0)
        function(window, controller, button);
}

void igDefaultInterfaceManager::controllerButtonUp(igWindow *window, igController *controller, igController::BUTTONS button)
{
    igControllerButtonUpFunction *function = getControllerButtonUpFunction();
    if (function != 0)
        function(window, controller, button);
}

void igDefaultInterfaceManager::controllerButtonPressure(igWindow *window, igController *controller, igController::BUTTONS button, float pressure)
{
    igControllerButtonPressureFunction *function = getControllerButtonPressureFunction();
    if (function != 0)
        function(window, controller, button, pressure);
}

void igDefaultInterfaceManager::controllerConnection(igWindow *window, igController *controller)
{
    igControllerConnectionFunction *function = getControllerConnectionFunction();
    if (function != 0)
        function(window, controller);
}

void igDefaultInterfaceManager::controllerDisconnection(igWindow *window, igController *controller)
{
    igControllerDisconnectionFunction *function = getControllerDisconnectionFunction();
    if (function != 0)
        function(window, controller);
}

void igDefaultInterfaceManager::controllerSlider(igWindow *window, igController *controller, unsigned short slider, float value)
{
    igControllerSliderFunction *function = getControllerSliderFunction();
    if (function != 0)
        function(window, controller, slider, value);
}

void igDefaultInterfaceManager::controllerPointOfView(igWindow *window, igController *controller, unsigned short pov, float value)
{
    igControllerPointOfViewFunction *function = getControllerPointOfViewFunction();
    if (function != 0)
        function(window, controller, pov, value);
}

void igInterfaceManager::removeAllEventProducers()
{
    _devices->removeAll();
    if (0 >= _devices->getCount())
        _devices->setCapacity(0, sizeof(igObject *));
}

void igInterfaceManager::handleEvents()
{
    int count = _devices->getCount();
    for (int i = 0; i < count; i++)
        _devices->get(i)->getEvents(this);
}
}
}

