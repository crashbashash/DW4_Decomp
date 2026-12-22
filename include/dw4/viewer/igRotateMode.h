#ifndef DW4_VIEWER_IGROTATEMODE_H
#define DW4_VIEWER_IGROTATEMODE_H

#include "dw4/viewer/igViewMode.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec2f.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/windowinput/igInputEnums.h"
#include "dw4/windowinput/igMouse.h"
#include "dw4/windowinput/igWindow.h"

namespace Gap {
namespace Viewer {
/* Turns the view around the scene, and pans and zooms it. 148 bytes. */
class igRotateMode : public igViewMode {
public:
    enum CONSTRAINT_AXIS { NONE, CONSTRAINT_X, CONSTRAINT_Y };
    float _distance;                               /* +76 */
    igVec2f _lastMousePos;                         /* +80 */
    bool _leftMouseActive;                         /* +88 */
    bool _middleMouseActive;                       /* +89 */
    bool _rightMouseActive;                        /* +90 */
    char _pad91[1];
    igVec2f _joystickT;                            /* +92 */
    igVec2f _joystickR;                            /* +100 */
    bool _constraint;                              /* +108 */
    char _pad109[3];
    CONSTRAINT_AXIS _constraintAxis;               /* +112 */
    bool _active;                                  /* +116 */
    bool _maya;                                    /* +117 */
    char _pad118[2];
    float _head;                                   /* +120 */
    float _roll;                                   /* +124 */
    float _pitch;                                  /* +128 */
    float _zoom;                                   /* +132 */
    igVec3f _translation;                          /* +136 */
    IG_OBJECT_DEFINE(igRotateMode)
    static igMetaField *k_distance;
    static igMetaField *k_lastMousePos;
    static igMetaField *k_leftMouseActive;
    static igMetaField *k_middleMouseActive;
    static igMetaField *k_rightMouseActive;
    static igMetaField *k_joystickT;
    static igMetaField *k_joystickR;
    static igMetaField *k_constraint;
    static igMetaField *k_constraintAxis;
    static igMetaField *k_active;
    static igMetaField *k_maya;
    static igMetaField *k_head;
    static igMetaField *k_roll;
    static igMetaField *k_pitch;
    static igMetaField *k_zoom;
    static igMetaField *k_translation;
    static igMetaEnum *getCONSTRAINT_AXISMetaEnum();
    virtual void keyEvent(Display::igKey::KEY_VALUES key, bool status);
    virtual void mouseMotionEvent(float x, float y);
    virtual void mouseButtonEvent(Display::igMouse::MOUSE_BUTTON button, bool status);
    virtual void controllerMotionEvent(int controllerNum, unsigned short joystick, float x, float y);
    virtual void transform(float deltaTime);
    virtual void start();
    virtual void mouseMotionNormal(const igVec2f &delta);
    virtual void mouseMotionMaya(const igVec2f &delta); /* our name */
};
}
}

#endif
