namespace Gap {
namespace Display {

unsigned int igPsx2Controller::getButtonCount() const
{
    return _buttonCount;
}

void igPsx2Controller::setButtonCount(unsigned int count)
{
    _buttonCount = count;
}

unsigned short igPsx2Controller::getJoystickCount() const
{
    return _joyCount;
}

void igPsx2Controller::setJoystickCount(unsigned short count)
{
    _joyCount = count;
}

unsigned short igPsx2Controller::getId() const
{
    return _id;
}

/* The field must be shifted as unsigned (srlv); (unsigned short) promotes to signed int, so the
 * (unsigned int) cast is needed or the compiler emits srav. */
int igPsx2Controller::getButtonState(BUTTONS button) const
{
    return (((unsigned int)_buttonState >> button) & 1) == 0;
}

float igPsx2Controller::getButtonPressure(BUTTONS button) const
{
    int index = buttonToPressureIndex(button);
    if (index >= 0)
        return _lastPressure[index] / 255.0f;
    return getButtonState(button) ? 1.0 : 0.0;
}

unsigned int igPsx2Controller::getButtonsState() const
{
    return ~_buttonState & 0xFFFF;
}

/* Reports whether the controller is connected: returns _connected (+52). */

int igPsx2Controller::getConnectionState() const
{
    return _connected;
}

/* IgPsx2Controller vtable slot 35, a plain getter that returns the reflected field _attachedWindow
 * (the window the controller is attached to, igPsx2Controller +32). */

igWindow *igPsx2Controller::getWindow() const
{
    return _attachedWindow;
}
}
}

