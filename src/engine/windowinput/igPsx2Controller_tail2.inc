void igPsx2Controller_ResetState(igPsx2Controller *arg0) {
    int i;
    for (i = 0; i < 6; i++) {
        arg0->_actuatorData[i] = 0;
    }
    for (i = 0; i < 12; i++) {
        arg0->_lastPressure[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        arg0->_x[i] = 0;
        arg0->_y[i] = 0;
        arg0->_oldJoyX[i] = 0;
        arg0->_oldJoyY[i] = 0;
    }
    arg0->_connected = 0;
    arg0->_buttonState = 0xFFFF;
    arg0->_hasPressure = 0;
    arg0->_phase = 0;
    arg0->_term_id = 0;
    arg0->_lockState = 1;
    arg0->_analogState = 1;
}

void igPsx2Controller_InitDefaults(igPsx2Controller *self) {
    igObject_InitDefaults((igObject *)self);
    igPsx2Controller_ResetState(self);
}

void igPsx2Controller_ReleaseDefaults(igPsx2Controller *self) {
    int temp_a0;

    scePadPortClose(self->_port, self->_slot);
    temp_a0 = self->_dmaBuffer;
    if (temp_a0 != 0) {
        Memory_FreeBuffer((void *)temp_a0);
    }
    igObject_ReleaseDefaults((igObject *)self);
}

void Gap__igPsx2Controller__vfunc_31(igPsx2Controller *self, int arg1, float *arg2, float *arg3) {
    int temp_a1;
    int idx;
    int temp_v1;
    temp_a1 = arg1 & 0xFFFF;
    if (temp_a1 < (int) self->_joyCount) {
        idx = temp_a1 * 4;
        temp_v1 = idx + (int)self;
        *arg2 = *(float *)(temp_v1 + 36);
        *arg3 = *(float *)(temp_v1 + 44);
    }
}

/* matching construct: a small sweep of spellings */
extern "C" void Gap__igPsx2Controller__vfunc_23(igPsx2Controller *self, igInterfaceManagerDispatchView *manager) {
    int state;
    unsigned char analog;
    unsigned char lock;
    bool firstConnect;
    int id;

    state = scePadGetState(self->_port, self->_slot);
    if (state == 0 || self->_userReset) {
        if (self->_connected || self->_userReset) {
            analog = self->_analogState;
            lock = self->_lockState;
            igPsx2Controller_ResetState(self);
            self->_analogState = analog;
            self->_lockState = lock;
            if (manager) {
                manager->ControllerDisconnection(self->_attachedWindow, self);
            }
            self->_userReset = 0;
        }
        return;
    }
    switch (self->_phase) {
    case 0:
        if (state == 6 || state == 2) {
            self->_curr_id = scePadInfoMode(self->_port, self->_slot, 1, 0);
            if (self->_curr_id) {
                id = scePadInfoMode(self->_port, self->_slot, 2, 0);
                if (id > 0) {
                    self->_curr_id = id;
                }
                firstConnect = !self->_connected;
                self->_connected = 1;
                if (firstConnect && manager) {
                    manager->ControllerConnection(self->_attachedWindow, self);
                    self->_reseting = 1;
                }
                if (self->_curr_id == 4 || self->_curr_id == 7) {
                    if (self->_reseting) {
                        self->_type = 1;
                        self->_phase = 1;
                    } else if (self->_curr_id == 4) {
                        self->_phase = 7;
                    } else if (self->_userResetAnalogOnly) {
                        self->_type = 6;
                        self->_phase = 7;
                    } else {
                        self->_type = 6;
                        self->_phase = 3;
                    }
                } else {
                    self->_reseting = 0;
                    self->_type = 7;
                    self->_phase = 7;
                }
            }
        }
        break;
    case 1:
        self->_reseting = 0;
        if (scePadInfoMode(self->_port, self->_slot, 2, 0) == 0) {
            self->_analogState = 0;
        } else {
            scePadSetMainMode(self->_port, self->_slot, 1, self->_lockState ? 3 : 2);
            self->_analogState = 1;
        }
        self->_phase = 2;
        break;
    case 2:
        if (scePadGetReqState(self->_port, self->_slot) == 1) {
            self->_phase = 1;
        }
        if (scePadGetReqState(self->_port, self->_slot) == 0) {
            self->_phase = 0;
        }
        break;
    case 3:
        if (scePadInfoComb(self->_port, self->_slot, -1, 0) == 0) {
            self->_phase = 7;
        } else {
            PadActAlign align = { { 0, 1, 0xff, 0xff, 0xff, 0xff } };
            scePadSetActAlign(self->_port, self->_slot, align.data);
            self->_phase = 4;
        }
        break;
    case 4:
        if (scePadGetReqState(self->_port, self->_slot) == 1) {
            self->_phase = 3;
        }
        if (scePadGetReqState(self->_port, self->_slot) == 0) {
            self->_phase = 5;
        }
        break;
    case 5:
        if (scePadInfoPressMode(self->_port, self->_slot) == 0) {
            self->_hasPressure = 0;
            self->_phase = 7;
        } else {
            self->_hasPressure = 1;
            if (self->_usePressure) {
                scePadEnterPressMode(self->_port, self->_slot);
            } else {
                scePadExitPressMode(self->_port, self->_slot);
            }
            self->_phase = 6;
        }
        break;
    case 6:
        if (scePadGetReqState(self->_port, self->_slot) == 1) {
            self->_phase = 5;
        }
        if (scePadGetReqState(self->_port, self->_slot) == 0) {
            self->_phase = 7;
        }
        break;
    default:
        if (state == 6 || state == 2) {
            igPsx2Controller_ReadPad(self, manager);
            if (self->_term_id != self->_curr_id) {
                if (self->_term_id == 7) {
                    self->_analogState = 1;
                    self->_phase = 0;
                } else if (self->_term_id == 4) {
                    self->_curr_id = self->_term_id;
                    self->_analogState = 0;
                }
                self->_phase = 0;
            }
        }
        break;
    }
}

void Gap__igPsx2Controller__vfunc_37(igPsx2Controller *arg0, int arg1, float fparg0) {
    if ((arg1 >= 0) && (arg1 < 6)) {
        arg0->_actuatorData[arg1] = (unsigned char)(255.0f * fparg0);
        scePadSetActDirect(arg0->_port, arg0->_slot, &arg0->_actuatorData[0]);
    }
}

int igPsx2Controller_PressureIndexToButton(igPsx2Controller *pad, unsigned int pressureIndex) {
    int var_a1;

    switch (pressureIndex) {
    case 0:
        var_a1 = 5;
        break;
    case 1:
        var_a1 = 7;
        break;
    case 2:
        var_a1 = 4;
        break;
    case 3:
        var_a1 = 6;
        break;
    case 4:
        var_a1 = 0xC;
        break;
    case 5:
        var_a1 = 0xD;
        break;
    case 6:
        var_a1 = 0xE;
        break;
    case 7:
        var_a1 = 0xF;
        break;
    case 8:
        var_a1 = 0xA;
        break;
    case 9:
        var_a1 = 0xB;
        break;
    case 10:
        var_a1 = 8;
        break;
    default:
        var_a1 = 9;
        break;
    }
    if (pad->_isMapped) {
        return igController_MapButton(pad, var_a1);
    }
    return var_a1;
}

int igPsx2Controller_ButtonToPressureIndex(igPsx2Controller *pad, int button) {
    int v = pad->_isMapped != 0 ? igController_UnmapButton(pad, button) : button;
    unsigned t = v - 4;
    switch (t) {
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
static inline int mapButton(igPsx2Controller *pad, int button) {
    return pad->_isMapped ? igController_MapButton(pad, button) : button;
}

/* Reads the pad and reports what changed since the last read to `manager`: stick motion, button
   presses and releases (a set bit in the reply is a released button) and pressure changes. */
/* matching construct: declaration-order search — the function-level order of the locals sets their registers */
void igPsx2Controller_ReadPad(igPsx2Controller *pad, igInterfaceManagerDispatchView *manager) {
    unsigned char reply[32];
    const scePadData *data;
    int button;
    unsigned short changed;
    int window;
    const unsigned char *reading;
    unsigned char *last;
    unsigned int pressure;
    int i;
    if (scePadRead(pad->_port, pad->_slot, reply) != 0 && reply[0] == 0) {
        pad->_term_id = reply[1] >> 4;
        switch (pad->_type) {
        case 2:
        case 4:
        case 6:
            /* matching construct: the fields read through a pointer to the buffer, which keeps one base register */
            data = (const scePadData *)reply;
            pad->_x[0] = (data->leftX - 128) / 128.0f;
            pad->_y[0] = -((data->leftY - 128) / 128.0f);
            if (data->leftX != pad->_oldJoyX[0] || data->leftY != pad->_oldJoyY[0]) {
                pad->_oldJoyX[0] = data->leftX;
                pad->_oldJoyY[0] = data->leftY;
                if (manager != 0) manager->ControllerJoystickMotion(pad->_attachedWindow, pad, 0, pad->_x[0], pad->_y[0]);
            }
            pad->_x[1] = (data->rightX - 128) / 128.0f;
            pad->_y[1] = -((data->rightY - 128) / 128.0f);
            if (data->rightX != pad->_oldJoyX[1] || data->rightY != pad->_oldJoyY[1]) {
                pad->_oldJoyX[1] = data->rightX;
                pad->_oldJoyY[1] = data->rightY;
                if (manager != 0) manager->ControllerJoystickMotion(pad->_attachedWindow, pad, 1, pad->_x[1], pad->_y[1]);
            }
            changed = data->buttons ^ pad->_buttonState;
            if (manager != 0) {
                for (button = 0; changed; button++, changed >>= 1) {
                    if (changed & 1) {
                        if ((data->buttons >> button) & 1) {
                            manager->ControllerButtonUp(pad->_attachedWindow, pad, mapButton(pad, button));
                        } else {
                            manager->ControllerButtonDown(pad->_attachedWindow, pad, mapButton(pad, button));
                        }
                    }
                }
            }
            pad->_buttonState = data->buttons;
            if (pad->_hasPressure && pad->_usePressure) {
                for (i = 0; i < 12; i++) {
                    reading = &data->pressure[i];
                    pressure = *reading;
                    last = &pad->_lastPressure[i];
                    if (pressure != *last) {
                        if (manager != 0) {
                            window = pad->_attachedWindow;
                            manager->ControllerButtonPressure(window, pad, igPsx2Controller_PressureIndexToButton(pad, i), pressure / 255.0f);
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
                changed = data->buttons ^ pad->_buttonState;
                for (button = 0; changed; button++, changed >>= 1) {
                    if (changed & 1) {
                        if ((data->buttons >> button) & 1) {
                            manager->ControllerButtonUp(pad->_attachedWindow, pad, mapButton(pad, button));
                        } else {
                            manager->ControllerButtonDown(pad->_attachedWindow, pad, mapButton(pad, button));
                        }
                    }
                }
            }
            pad->_buttonState = data->buttons;
            break;
        }
    }
}
