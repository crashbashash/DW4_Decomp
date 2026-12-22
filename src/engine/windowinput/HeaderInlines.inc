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

bool igPsx2Controller::getButtonState(BUTTONS button) const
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

bool igPsx2Controller::getConnectionState() const
{
    return _connected;
}

igWindow *igPsx2Controller::getWindow() const
{
    return _attachedWindow;
}

void igInterfaceManager::addEventProducer(igEventProducer *device)
{
    _devices->append(device);
}
}
}

/* Retail's copy of igNonRefCountedObjectStack::getMeta, kept in this unit. */
igMetaObject *igNonRefCountedObjectStack_GetMeta(void) {
    return Gap::Utils::igNonRefCountedObjectStack::getClassMeta();
}

void igNonRefCountedObjectStack_TrimCapacity(igDataList *list) {
    int count = list->_count;
    if (count < list->_capacity)
        ((Gap::Core::igDataList *)list)->setCapacity(count, 4);
}
