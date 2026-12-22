#ifndef DW4_WINDOWINPUT_IGMOUSE_H
#define DW4_WINDOWINPUT_IGMOUSE_H

#include "dw4/windowinput/igEventProducer.h"
#include "dw4/windowinput/igWindow.h"

namespace Gap {
namespace Display {

/* A mouse of a window. Only the Japanese version registers and creates one; the event dispatcher handles its events in all. */
class igMouse : public igEventProducer {
public:
    enum MOUSE_BUTTON { LEFT_BUTTON = 0, RIGHT_BUTTON = 1, MIDDLE_BUTTON = 2, WHEEL_UP = 3, WHEEL_DOWN = 4 };
protected:
    bool _buttonDown[3];                           /* +8    igBoolArrayMetaField */
    short _positionX;                              /* +12   igShortMetaField */
    short _positionY;                              /* +14   igShortMetaField */
    igWindow *_attachedWindow;                     /* +16   igObjectRefMetaField */
    mutable bool _isNormal;                        /* +20   igBoolMetaField */
    mutable float _normalizedX;                    /* +24   igFloatMetaField */
    mutable float _normalizedY;                    /* +28   igFloatMetaField */
    IG_OBJECT_DEFINE(igMouse)
protected:
    static igMetaField *k_buttonDown;
    static igMetaField *k_positionX;
    static igMetaField *k_positionY;
    static igMetaField *k_attachedWindow;
    static igMetaField *k_isNormal;
    static igMetaField *k_normalizedX;
    static igMetaField *k_normalizedY;
public:
    inline void setAttachedWindow(igWindow *attachedWindowParam) { _attachedWindow = attachedWindowParam; }
    inline virtual void initDefaults() { _buttonDown[0] = false; _buttonDown[1] = false; _buttonDown[2] = false; }
    inline float getNormalizedX() const
    {
        if (!_isNormal)
            normalize();
        return _normalizedX;
    }
    inline float getNormalizedY() const
    {
        if (!_isNormal)
            normalize();
        return _normalizedY;
    }
    inline void setPositionX(short positionX) { _positionX = positionX; _isNormal = false; }
    inline void setPositionY(short positionY) { _positionY = positionY; _isNormal = false; }
    inline virtual void getEvents(igInterfaceManager *manager) { }
private:
    inline void normalize() const
    {
        int width, height;
        _attachedWindow->getSize(&width, &height);
        _normalizedX = ((float)_positionX / (float)width - 0.5f) * 2.0f;
        _normalizedY = ((float)_positionY / (float)height - 0.5f) * 2.0f;
        _isNormal = true;
    }
};
}
}
#endif
