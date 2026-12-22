namespace Gap {
namespace Display {

igController::BUTTONS igController::getRemappedButtonFromOriginal(BUTTONS button) const
{
    return (BUTTONS)_buttonMap[button];
}

igController::BUTTONS igController::getOriginalButtonFromRemapped(BUTTONS button) const
{
    for (int i = 0; i < 32; i++) {
        if (button == _buttonMap[i])
            return (BUTTONS)i;
    }
    return (BUTTONS)-1;
}
}
}
