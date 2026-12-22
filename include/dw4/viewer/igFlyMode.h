#ifndef DW4_VIEWER_IGFLYMODE_H
#define DW4_VIEWER_IGFLYMODE_H

#include "dw4/viewer/igViewMode.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec2f.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/windowinput/igInputEnums.h"
#include "dw4/windowinput/igMouse.h"
#include "dw4/windowinput/igWindow.h"

namespace Gap {
namespace Viewer {
/* Moves the view freely, by keys, mouse and sticks. 160 bytes. */
class igFlyMode : public igViewMode {
public:
    igVec3f _moveDirection;                        /* +76 */
    igVec3f _joystickT;                            /* +88 */
    igVec2f _joystickR;                            /* +100 */
    igVec3f _lastTranslation;                      /* +108 */
    igVec2f _lastRotation;                         /* +120 */
    float _speed;                                  /* +128 */
    bool _aiming;                                  /* +132 */
    char _pad133[3];
    igSmartPointer<igWindow> _window;              /* +136 */
    igVec2f _mousePos;                             /* +140 */
    igVec2f _lastAim;                              /* +148 */
    bool _lastAimValid;                            /* +156 */
    char _pad157[3];
    IG_OBJECT_DEFINE(igFlyMode)
    static igMetaField *k_moveDirection;
    static igMetaField *k_joystickT;
    static igMetaField *k_joystickR;
    static igMetaField *k_lastTranslation;
    static igMetaField *k_lastRotation;
    static igMetaField *k_speed;
    static igMetaField *k_aiming;
    static igMetaField *k_window;
    static igMetaField *k_mousePos;
    static igMetaField *k_lastAim;
    static igMetaField *k_lastAimValid;
    virtual void keyEvent(Display::igKey::KEY_VALUES key, bool status);
    virtual void mouseMotionEvent(float x, float y);
    virtual void mouseButtonEvent(Display::igMouse::MOUSE_BUTTON button, bool status);
    virtual void controllerMotionEvent(int controllerNum, unsigned short joystick, float x, float y);
    virtual void transform(float deltaTime);
    virtual void start();
    virtual void stop();
    void translate(float deltaTime);
    void rotate(float deltaTime);
    void aim();
    void resetAiming();
    inline void setWindow(igWindow *window) { _window = window; }
};
}
}

#endif
