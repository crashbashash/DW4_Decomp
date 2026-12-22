#ifndef DW4_IGMOUSE_H
#define DW4_IGMOUSE_H

#ifdef __cplusplus
namespace Gap {
namespace Display {

/* The kit's mouse. This build registers no such class, but the event dispatcher reads one. */
class igMouse : public igEventProducer {
public:
    enum MOUSE_BUTTON { LEFT_BUTTON = 0, RIGHT_BUTTON = 1, MIDDLE_BUTTON = 2, WHEEL_UP = 3, WHEEL_DOWN = 4 };
protected:
    bool _buttonDown[3];
    short _positionX;
    short _positionY;
    igWindow *_attachedWindow;
    mutable bool _isNormal;
    mutable float _normalizedX;
    mutable float _normalizedY;
public:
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
private:
    inline void normalize() const
    {
        int width, height;
        _attachedWindow->getSize(&width, &height);
        _normalizedX = (((float)_positionX / (float)width) - 0.5f) * 2.0f;
        _normalizedY = (((float)_positionY / (float)height) - 0.5f) * 2.0f;
        _isNormal = true;
    }
};
}
}
#endif

#endif
