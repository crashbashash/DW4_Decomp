igMetaObject *igPsx2Controller_GetMeta(void) {
    return g_igPsx2Controller_metaObject;
}

int Gap__igPsx2Controller__vfunc_24(igPsx2Controller *self) {
    return self->_buttonCount;
}

void Gap__igPsx2Controller__vfunc_25(igPsx2Controller *self, int arg1) {
    self->_buttonCount = arg1;
}

unsigned short Gap__igPsx2Controller__vfunc_26(igPsx2Controller *self) {
    return self->_joyCount;
}

void Gap__igPsx2Controller__vfunc_27(igPsx2Controller *self, short arg1) {
    self->_joyCount = arg1;
}

unsigned short Gap__igPsx2Controller__vfunc_32(igPsx2Controller *self) {
    return self->_id;
}

/* The field must be shifted as unsigned (srlv); (unsigned short) promotes to signed int, so the
 * (unsigned int) cast is needed or the compiler emits srav. */
int Gap__igPsx2Controller__vfunc_28(void *arg0, int arg1) {
    return (((unsigned int) * (unsigned short *)((char *)(arg0) + 68) >> arg1) & 1) == 0;
}

float Gap__igPsx2Controller__vfunc_29(O_149230 *arg0, int arg1) {
    int i;
    int t;
    unsigned v;
    double d;
    unsigned char *p;
    float r;
    i = igPsx2Controller_ButtonToPressureIndex((igPsx2Controller *)arg0, arg1);
    if (i >= 0) {
        p = (unsigned char *)(i + (int)arg0);
        v = p[97];
        r = (float)v / 255.0f;
    } else {
    t = arg0->vX(arg1);
    d = 0.0;
    if (t != 0) {
        d = 1.0;
    }
    r = dptofp(d);
    }
    return r;
}

int Gap__igPsx2Controller__vfunc_30(igPsx2Controller *self) {
    return ~self->_buttonState & 0xFFFF;
}

/* Reports whether the controller is connected: returns _connected (+52). */

unsigned char Gap__igPsx2Controller__vfunc_34(igPsx2Controller *self) {
    return self->_connected;
}

/* IgPsx2Controller vtable slot 35, a plain getter that returns the reflected field _attachedWindow
 * (the window the controller is attached to, igPsx2Controller +32). */

int Gap__igPsx2Controller__vfunc_35(igPsx2Controller *self) {
    return self->_attachedWindow;
}

