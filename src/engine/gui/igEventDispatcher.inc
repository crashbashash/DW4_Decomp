namespace Gap {
namespace Gui {

void igEventDispatcher::setWindow(Display::igWindow *window)
{
#if VERSION == VERSION_JPN
    igSmartPointer<Display::igPsx2Mouse> mouse = Display::igPsx2Mouse::_instantiateRefFromPool(getMemoryPool());
    mouse->setAttachedWindow(window);
    addEventProducer(mouse);
    igSmartPointer<Display::igPsx2Keyboard> keyboard = Display::igPsx2Keyboard::_instantiateRefFromPool(getMemoryPool());
    keyboard->setAttachedWindow(window);
    addEventProducer(keyboard);
#endif
    _controllerManager->initializeControllers(window);
    addEventProducer(_controllerManager);
    addEventProducer(window);
    int width, height;
    window->getSize(&width, &height);
    windowResize(window, width, height);
}

void igEventDispatcher::appendReceiver(igEventReceiver *receiver)
{
    _receivers->append(receiver);
}

void igEventDispatcher::removeReceiver(igEventReceiver *receiver)
{
    _receivers->remove(receiver);
}

void igEventDispatcher::appendReceiverDependency(const void *before, const void *after)
{
    _receivers->appendDependency(before, after);
}

void igEventDispatcher::removeReceiverDependency(const void *before, const void *after)
{
    _receivers->removeDependency(before, after);
}

void igEventDispatcher::mouseMotion(Display::igWindow *window, Display::igMouse *mouse)
{
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        igEventReceiver *receiver = _receivers->get(i);
        float x = mouse->getNormalizedX();
        float y = mouse->getNormalizedY();
        bool handled = receiver->mouseMotionEvent(x, y);
        if (handled)
            break;
    }
}

void igEventDispatcher::mouseButtonDown(Display::igWindow *window, Display::igMouse *mouse, Display::igMouse::MOUSE_BUTTON button)
{
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        bool handled = _receivers->get(i)->mouseButtonEvent(button, true);
        if (handled)
            break;
    }
}

void igEventDispatcher::mouseButtonUp(Display::igWindow *window, Display::igMouse *mouse, Display::igMouse::MOUSE_BUTTON button)
{
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        bool handled = _receivers->get(i)->mouseButtonEvent(button, false);
        if (handled)
            break;
    }
}

void igEventDispatcher::windowMove(Display::igWindow *window, int positionX, int positionY)
{
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        bool handled = _receivers->get(i)->windowMoveEvent(positionX, positionY);
        if (handled)
            break;
    }
}

void igEventDispatcher::windowResize(Display::igWindow *window, int width, int height)
{
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        bool handled = _receivers->get(i)->windowResizeEvent(width, height);
        if (handled)
            break;
    }
}

void igEventDispatcher::windowClose(Display::igWindow *window)
{
    bool handled = false;
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        handled = _receivers->get(i)->windowCloseEvent();
        if (handled)
            break;
    }
    if (!handled)
        window->close();
}

void igEventDispatcher::controllerJoystickMotion(Display::igWindow *window, Display::igController *controller, unsigned short joystick, float x, float y)
{
    int controllerNum = _controllerManager->_controllers->find(controller, 0);
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        bool handled = _receivers->get(i)->controllerMotionEvent(controllerNum, joystick, x, y);
        if (handled)
            break;
    }
}

void igEventDispatcher::controllerButtonDown(Display::igWindow *window, Display::igController *controller, Display::igController::BUTTONS button)
{
    int controllerNum = _controllerManager->_controllers->find(controller, 0);
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        bool handled = _receivers->get(i)->controllerButtonEvent(controllerNum, button, true);
        if (handled)
            break;
    }
}

void igEventDispatcher::controllerButtonUp(Display::igWindow *window, Display::igController *controller, Display::igController::BUTTONS button)
{
    int controllerNum = _controllerManager->_controllers->find(controller, 0);
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        bool handled = _receivers->get(i)->controllerButtonEvent(controllerNum, button, false);
        if (handled)
            break;
    }
}

void igEventDispatcher::controllerButtonPressure(Display::igWindow *window, Display::igController *controller, Display::igController::BUTTONS button, float pressure)
{
    int controllerNum = _controllerManager->_controllers->find(controller, 0);
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        bool handled = _receivers->get(i)->controllerButtonPressureEvent(controllerNum, button, pressure);
        if (handled)
            break;
    }
}

void igEventDispatcher::controllerPointOfView(Display::igWindow *window, Display::igController *controller, unsigned short pov, float value)
{
    int controllerNum = _controllerManager->_controllers->find(controller, 0);
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        bool handled = _receivers->get(i)->controllerPointOfView(controllerNum, pov, value);
        if (handled)
            break;
    }
}

void igEventDispatcher::controllerSlider(Display::igWindow *window, Display::igController *controller, unsigned short slider, float value)
{
    int controllerNum = _controllerManager->_controllers->find(controller, 0);
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        bool handled = _receivers->get(i)->controllerSlider(controllerNum, slider, value);
        if (handled)
            break;
    }
}

void igEventDispatcher::controllerConnection(Display::igWindow *window, Display::igController *controller)
{
    int controllerNum = _controllerManager->_controllers->find(controller, 0);
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        bool handled = _receivers->get(i)->controllerConnectionEvent(controllerNum, true);
        if (handled)
            break;
    }
}

void igEventDispatcher::controllerDisconnection(Display::igWindow *window, Display::igController *controller)
{
    int controllerNum = _controllerManager->_controllers->find(controller, 0);
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        bool handled = _receivers->get(i)->controllerConnectionEvent(controllerNum, false);
        if (handled)
            break;
    }
}

void igEventDispatcher::keyDown(Display::igWindow *window, Display::igKey::KEY_VALUES key)
{
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        bool handled = _receivers->get(i)->keyEvent(key, true);
        if (handled)
            break;
    }
}

void igEventDispatcher::keyUp(Display::igWindow *window, Display::igKey::KEY_VALUES key)
{
    int count = _receivers->getCount();
    for (int i = 0; i < count; i++) {
        bool handled = _receivers->get(i)->keyEvent(key, false);
        if (handled)
            break;
    }
}
}
}
