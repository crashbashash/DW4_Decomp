/* What getEvents makes of a controller: igPsx2Controller::_type. */
enum { kPadDigital = 1, kPadAnalog = 6, kPadOther = 7 };
/* Kinds readPad also knows and nothing sets: two it reads like an analog controller, one it does not read. */
enum { kPadType2 = 2, kPadType3 = 3, kPadType4 = 4 };

/* A stick's reading in the middle, which is also how far it goes from there, and a button's pressed all the way down. */
enum { kStickCentre = 128 };
#define FULL_PRESSURE 255.0f

/* The buttons that report how hard they are pressed, and the bytes that drive the motors. */
enum { kPressureButtonCount = 12, kActuatorCount = 6 };

/* scePadSetActAlign: the small motor, the large one, and what stands for none. */
enum { kSmallMotor = 0, kLargeMotor = 1, kNoMotor = 0xFF };

namespace Gap {
namespace Display {

void igPsx2Controller::resetController()
{
    int i;
    for (i = 0; i < kActuatorCount; i++)
        _actuatorData[i] = 0;
    for (i = 0; i < kPressureButtonCount; i++)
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
    resetController();
}

void igPsx2Controller::releaseDefaults()
{
    scePadPortClose(_port, _slot);
    if (_dmaBuffer != 0)
        Core::igMemory::igFree((igMemoryRef)_dmaBuffer);
    igObject::releaseDefaults();
}

void igPsx2Controller::getJoystick(unsigned short joystick, float *x, float *y) const
{
    if (joystick < _joyCount) {
        *x = _x[joystick];
        *y = _y[joystick];
    }
}

void igPsx2Controller::getEvents(igInterfaceManager *manager)
{
    int state = scePadGetState(_port, _slot);
    if (state == scePadStateDiscon || _userReset) {
        if (_connected || _userReset) {
            bool analog = _analogState;
            bool lock = _lockState;
            resetController();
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
        if (state == scePadStateStable || state == scePadStateFindCTP1) {
            _curr_id = scePadInfoMode(_port, _slot, InfoModeCurID, 0);
            if (_curr_id) {
                int id = scePadInfoMode(_port, _slot, InfoModeCurExID, 0);
                if (id > 0)
                    _curr_id = id;
                bool firstConnect = !_connected;
                _connected = true;
                if (firstConnect && manager) {
                    manager->controllerConnection(_attachedWindow, this);
                    _reseting = true;
                }
                if (_curr_id == PAD_ID_DIGITAL || _curr_id == PAD_ID_ANALOG) {
                    if (_reseting) {
                        _type = kPadDigital;
                        _phase = SET_ANALOG_SWITCH;
                    } else if (_curr_id == PAD_ID_DIGITAL) {
                        _phase = GET_DATA;
                    } else if (_userResetAnalogOnly) {
                        _type = kPadAnalog;
                        _phase = GET_DATA;
                    } else {
                        _type = kPadAnalog;
                        _phase = SET_ACTUATORS;
                    }
                } else {
                    _reseting = false;
                    _type = kPadOther;
                    _phase = GET_DATA;
                }
            }
        }
        break;
    case SET_ANALOG_SWITCH:
        _reseting = false;
        if (scePadInfoMode(_port, _slot, InfoModeCurExID, 0) == 0) {
            _analogState = false;
        } else {
            scePadSetMainMode(_port, _slot, 1, _lockState ? PAD_MODE_LOCK : PAD_MODE_UNLOCK);
            _analogState = true;
        }
        _phase = WAIT_SET_ANALOG_SWITCH;
        break;
    case WAIT_SET_ANALOG_SWITCH:
        if (scePadGetReqState(_port, _slot) == scePadReqStateFaild)
            _phase = SET_ANALOG_SWITCH;
        if (scePadGetReqState(_port, _slot) == scePadReqStateComplete)
            _phase = SET_TYPE;
        break;
    case SET_ACTUATORS:
        if (scePadInfoComb(_port, _slot, -1, 0) == 0) {
            _phase = GET_DATA;
        } else {
            PadActAlign align = { { kSmallMotor, kLargeMotor, kNoMotor, kNoMotor, kNoMotor, kNoMotor } };
            scePadSetActAlign(_port, _slot, align.data);
            _phase = WAIT_SET_ACTUATORS;
        }
        break;
    case WAIT_SET_ACTUATORS:
        if (scePadGetReqState(_port, _slot) == scePadReqStateFaild)
            _phase = SET_ACTUATORS;
        if (scePadGetReqState(_port, _slot) == scePadReqStateComplete)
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
        if (scePadGetReqState(_port, _slot) == scePadReqStateFaild)
            _phase = SET_PRESSURE_BUTTONS;
        if (scePadGetReqState(_port, _slot) == scePadReqStateComplete)
            _phase = GET_DATA;
        break;
    default:
        if (state == scePadStateStable || state == scePadStateFindCTP1) {
            readPad(manager);
            if (_term_id != _curr_id) {
                if (_term_id == PAD_ID_ANALOG) {
                    _analogState = true;
                    _phase = SET_TYPE;
                } else if (_term_id == PAD_ID_DIGITAL) {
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
    if (motor >= 0 && motor < kActuatorCount) {
        _actuatorData[motor] = (unsigned char)(255.0f * speed);
        scePadSetActDirect(_port, _slot, _actuatorData);
    }
}

igController::BUTTONS igPsx2Controller::getButtonFromPressureIndex(unsigned int pressureIndex) const
{
    BUTTONS button;
    switch (pressureIndex) {
    case 0:
        button = LEFT_PAD_RIGHT_BUTTON;
        break;
    case 1:
        button = LEFT_PAD_LEFT_BUTTON;
        break;
    case 2:
        button = LEFT_PAD_UP_BUTTON;
        break;
    case 3:
        button = LEFT_PAD_DOWN_BUTTON;
        break;
    case 4:
        button = RIGHT_PAD_UP_BUTTON;
        break;
    case 5:
        button = RIGHT_PAD_RIGHT_BUTTON;
        break;
    case 6:
        button = RIGHT_PAD_DOWN_BUTTON;
        break;
    case 7:
        button = RIGHT_PAD_LEFT_BUTTON;
        break;
    case 8:
        button = UPPER_LEFT_TRIGGER;
        break;
    case 9:
        button = UPPER_RIGHT_TRIGGER;
        break;
    case 10:
        button = LOWER_LEFT_TRIGGER;
        break;
    default:
        button = LOWER_RIGHT_TRIGGER;
        break;
    }
    if (_isMapped)
        return getRemappedButtonFromOriginal(button);
    return button;
}

int igPsx2Controller::getPressureIndexFromButton(BUTTONS button) const
{
    int original = _isMapped ? getOriginalButtonFromRemapped(button) : button;
    switch (original) {
    case LEFT_PAD_RIGHT_BUTTON: return 0;
    case LEFT_PAD_LEFT_BUTTON: return 1;
    case LEFT_PAD_UP_BUTTON: return 2;
    case LEFT_PAD_DOWN_BUTTON: return 3;
    case RIGHT_PAD_UP_BUTTON: return 4;
    case RIGHT_PAD_RIGHT_BUTTON: return 5;
    case RIGHT_PAD_DOWN_BUTTON: return 6;
    case RIGHT_PAD_LEFT_BUTTON: return 7;
    case UPPER_LEFT_TRIGGER: return 8;
    case UPPER_RIGHT_TRIGGER: return 9;
    case LOWER_LEFT_TRIGGER: return 10;
    case LOWER_RIGHT_TRIGGER: return 11;
    default: return -1;
    }
}

/* Reads the pad and reports what changed since the last read to `manager`: stick motion, button
   presses and releases (a set bit in the reply is a released button) and pressure changes. */
/* matching construct: the order of the declarations; the pressures read without their pointers, or `button` and `changed`
 * declared at first use, take other registers, and the reply as a scePadData gives 4 bytes more */
void igPsx2Controller::readPad(igInterfaceManager *manager)
{
    unsigned char reply[sizeof(scePadData)];
    const scePadData *data;
    int button;
    unsigned short changed;
    igWindow *window;
    const unsigned char *reading;
    unsigned int pressure;
    /* the first byte is 0 when the reading is good, the second has the kind of controller in its high half */
    if (scePadRead(_port, _slot, reply) != 0 && reply[0] == 0) {
        _term_id = reply[1] >> 4;
        switch (_type) {
        case kPadType2:
        case kPadType4:
        case kPadAnalog:
            data = (const scePadData *)reply;
            _x[0] = (data->leftX - kStickCentre) / (float)kStickCentre;
            _y[0] = -((data->leftY - kStickCentre) / (float)kStickCentre);
            if (data->leftX != _oldJoyX[0] || data->leftY != _oldJoyY[0]) {
                _oldJoyX[0] = data->leftX;
                _oldJoyY[0] = data->leftY;
                if (manager != 0)
                    manager->controllerJoystickMotion(_attachedWindow, this, 0, _x[0], _y[0]);
            }
            _x[1] = (data->rightX - kStickCentre) / (float)kStickCentre;
            _y[1] = -((data->rightY - kStickCentre) / (float)kStickCentre);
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
                for (int i = 0; i < kPressureButtonCount; i++) {
                    reading = &data->pressure[i];
                    pressure = *reading;
                    unsigned char *last = &_lastPressure[i];
                    if (pressure != *last) {
                        if (manager != 0) {
                            window = _attachedWindow.p;
                            manager->controllerButtonPressure(window, this, getButtonFromPressureIndex(i),
                                                              pressure / FULL_PRESSURE);
                        }
                        *last = *reading;
                    }
                }
            }
            break;
        case kPadType3:
            break;
        case kPadDigital:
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
