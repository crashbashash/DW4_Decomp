namespace Gap {
namespace Display {

void igPsx2Controller::resetState()
{
    int i;
    for (i = 0; i < 6; i++)
        _actuatorData[i] = 0;
    for (i = 0; i < 12; i++)
        _lastPressure[i] = 0;
    for (i = 0; i < 2; i++) {
        _x[i] = 0;
        _y[i] = 0;
        _oldJoyX[i] = 0;
        _oldJoyY[i] = 0;
    }
    _connected = false;
    _buttonState = 0xFFFF;
    _hasPressure = false;
    _phase = SET_TYPE;
    _term_id = 0;
    _lockState = true;
    _analogState = true;
}

void igPsx2Controller::initDefaults()
{
    igObject::initDefaults();
    resetState();
}

void igPsx2Controller::releaseDefaults()
{
    scePadPortClose(_port, _slot);
    if (_dmaBuffer != 0)
        Memory_FreeBuffer(_dmaBuffer);
    igObject::releaseDefaults();
}

void igPsx2Controller::getJoystick(unsigned short joystick, float *x, float *y) const
{
    if (joystick < _joyCount) {
        *x = _x[joystick];
        *y = _y[joystick];
    }
}

/* matching construct: a small sweep of spellings */
void igPsx2Controller::getEvents(igInterfaceManager *manager)
{
    int state = scePadGetState(_port, _slot);
    if (state == 0 || _userReset) {
        if (_connected || _userReset) {
            bool analog = _analogState;
            bool lock = _lockState;
            resetState();
            _analogState = analog;
            _lockState = lock;
            if (manager)
                manager->controllerDisconnection(_attachedWindow, this);
            _userReset = false;
        }
        return;
    }
    switch (_phase) {
    case SET_TYPE:
        if (state == 6 || state == 2) {
            _curr_id = scePadInfoMode(_port, _slot, 1, 0);
            if (_curr_id) {
                int id = scePadInfoMode(_port, _slot, 2, 0);
                if (id > 0)
                    _curr_id = id;
                bool firstConnect = !_connected;
                _connected = true;
                if (firstConnect && manager) {
                    manager->controllerConnection(_attachedWindow, this);
                    _reseting = true;
                }
                if (_curr_id == 4 || _curr_id == 7) {
                    if (_reseting) {
                        _type = 1;
                        _phase = SET_ANALOG_SWITCH;
                    } else if (_curr_id == 4) {
                        _phase = GET_DATA;
                    } else if (_userResetAnalogOnly) {
                        _type = 6;
                        _phase = GET_DATA;
                    } else {
                        _type = 6;
                        _phase = SET_ACTUATORS;
                    }
                } else {
                    _reseting = false;
                    _type = 7;
                    _phase = GET_DATA;
                }
            }
        }
        break;
    case SET_ANALOG_SWITCH:
        _reseting = false;
        if (scePadInfoMode(_port, _slot, 2, 0) == 0) {
            _analogState = false;
        } else {
            scePadSetMainMode(_port, _slot, 1, _lockState ? 3 : 2);
            _analogState = true;
        }
        _phase = WAIT_SET_ANALOG_SWITCH;
        break;
    case WAIT_SET_ANALOG_SWITCH:
        if (scePadGetReqState(_port, _slot) == 1)
            _phase = SET_ANALOG_SWITCH;
        if (scePadGetReqState(_port, _slot) == 0)
            _phase = SET_TYPE;
        break;
    case SET_ACTUATORS:
        if (scePadInfoComb(_port, _slot, -1, 0) == 0) {
            _phase = GET_DATA;
        } else {
            PadActAlign align = { { 0, 1, 0xff, 0xff, 0xff, 0xff } };
            scePadSetActAlign(_port, _slot, align.data);
            _phase = WAIT_SET_ACTUATORS;
        }
        break;
    case WAIT_SET_ACTUATORS:
        if (scePadGetReqState(_port, _slot) == 1)
            _phase = SET_ACTUATORS;
        if (scePadGetReqState(_port, _slot) == 0)
            _phase = SET_PRESSURE_BUTTONS;
        break;
    case SET_PRESSURE_BUTTONS:
        if (scePadInfoPressMode(_port, _slot) == 0) {
            _hasPressure = false;
            _phase = GET_DATA;
        } else {
            _hasPressure = true;
            if (_usePressure)
                scePadEnterPressMode(_port, _slot);
            else
                scePadExitPressMode(_port, _slot);
            _phase = WAIT_SET_PRESSURE_BUTTONS;
        }
        break;
    case WAIT_SET_PRESSURE_BUTTONS:
        if (scePadGetReqState(_port, _slot) == 1)
            _phase = SET_PRESSURE_BUTTONS;
        if (scePadGetReqState(_port, _slot) == 0)
            _phase = GET_DATA;
        break;
    default:
        if (state == 6 || state == 2) {
            readPad(manager);
            if (_term_id != _curr_id) {
                if (_term_id == 7) {
                    _analogState = true;
                    _phase = SET_TYPE;
                } else if (_term_id == 4) {
                    _curr_id = _term_id;
                    _analogState = false;
                }
                _phase = SET_TYPE;
            }
        }
        break;
    }
}

void igPsx2Controller::setMotor(int motor, float speed)
{
    if (motor >= 0 && motor < 6) {
        _actuatorData[motor] = (unsigned char)(255.0f * speed);
        scePadSetActDirect(_port, _slot, _actuatorData);
    }
}

igController::BUTTONS igPsx2Controller::pressureIndexToButton(unsigned int pressureIndex) const
{
    int button;
    switch (pressureIndex) {
    case 0:
        button = 5;
        break;
    case 1:
        button = 7;
        break;
    case 2:
        button = 4;
        break;
    case 3:
        button = 6;
        break;
    case 4:
        button = 12;
        break;
    case 5:
        button = 13;
        break;
    case 6:
        button = 14;
        break;
    case 7:
        button = 15;
        break;
    case 8:
        button = 10;
        break;
    case 9:
        button = 11;
        break;
    case 10:
        button = 8;
        break;
    default:
        button = 9;
        break;
    }
    if (_isMapped)
        return getRemappedButtonFromOriginal((BUTTONS)button);
    return (BUTTONS)button;
}

int igPsx2Controller::buttonToPressureIndex(BUTTONS button) const
{
    int original = _isMapped ? getOriginalButtonFromRemapped(button) : button;
    switch ((unsigned int)(original - 4)) {
    case 1: return 0;
    case 3: return 1;
    case 0: return 2;
    case 2: return 3;
    case 8: return 4;
    case 9: return 5;
    case 10: return 6;
    case 11: return 7;
    case 6: return 8;
    case 7: return 9;
    case 4: return 10;
    case 5: return 11;
    default: return -1;
    }
}
}
}
static inline int mapButton(igPsx2Controller *pad, int button) {
    return pad->_isMapped ? ((Gap::Display::igController *)pad)->getRemappedButtonFromOriginal((Gap::Display::igController::BUTTONS)button) : button;
}

namespace Gap {
namespace Display {

/* Reads the pad and reports what changed since the last read to `manager`: stick motion, button
   presses and releases (a set bit in the reply is a released button) and pressure changes. */
/* matching construct: declaration-order search — the function-level order of the locals sets their registers */
void igPsx2Controller::readPad(igInterfaceManager *manager)
{
    unsigned char reply[32];
    const scePadData *data;
    int button;
    unsigned short changed;
    igWindow *window;
    const unsigned char *reading;
    unsigned char *last;
    unsigned int pressure;
    int i;
    if (scePadRead(_port, _slot, reply) != 0 && reply[0] == 0) {
        _term_id = reply[1] >> 4;
        switch (_type) {
        case 2:
        case 4:
        case 6:
            /* matching construct: the fields read through a pointer to the buffer, which keeps one base register */
            data = (const scePadData *)reply;
            _x[0] = (data->leftX - 128) / 128.0f;
            _y[0] = -((data->leftY - 128) / 128.0f);
            if (data->leftX != _oldJoyX[0] || data->leftY != _oldJoyY[0]) {
                _oldJoyX[0] = data->leftX;
                _oldJoyY[0] = data->leftY;
                if (manager != 0)
                    manager->controllerJoystickMotion(_attachedWindow, this, 0, _x[0], _y[0]);
            }
            _x[1] = (data->rightX - 128) / 128.0f;
            _y[1] = -((data->rightY - 128) / 128.0f);
            if (data->rightX != _oldJoyX[1] || data->rightY != _oldJoyY[1]) {
                _oldJoyX[1] = data->rightX;
                _oldJoyY[1] = data->rightY;
                if (manager != 0)
                    manager->controllerJoystickMotion(_attachedWindow, this, 1, _x[1], _y[1]);
            }
            changed = data->buttons ^ _buttonState;
            if (manager != 0) {
                for (button = 0; changed; button++, changed >>= 1) {
                    if (changed & 1) {
                        if ((data->buttons >> button) & 1)
                            manager->controllerButtonUp(_attachedWindow, this, mapButton(button));
                        else
                            manager->controllerButtonDown(_attachedWindow, this, mapButton(button));
                    }
                }
            }
            _buttonState = data->buttons;
            if (_hasPressure && _usePressure) {
                for (i = 0; i < 12; i++) {
                    reading = &data->pressure[i];
                    pressure = *reading;
                    last = &_lastPressure[i];
                    if (pressure != *last) {
                        if (manager != 0) {
                            window = _attachedWindow.p;
                            manager->controllerButtonPressure(window, this, pressureIndexToButton(i),
                                                              pressure / 255.0f);
                        }
                        *last = *reading;
                    }
                }
            }
            break;
        case 3:
            break;
        case 1:
            data = (const scePadData *)reply;
            if (manager != 0) {
                changed = data->buttons ^ _buttonState;
                for (button = 0; changed; button++, changed >>= 1) {
                    if (changed & 1) {
                        if ((data->buttons >> button) & 1)
                            manager->controllerButtonUp(_attachedWindow, this, mapButton(button));
                        else
                            manager->controllerButtonDown(_attachedWindow, this, mapButton(button));
                    }
                }
            }
            _buttonState = data->buttons;
            break;
        }
    }
}
}
}
