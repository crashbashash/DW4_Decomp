#ifndef DW4_VIEWER_IGPICKMODE_H
#define DW4_VIEWER_IGPICKMODE_H

#include "dw4/viewer/igViewMode.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igGuiSystem.h"
#include "dw4/gui/igMouseCursor.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igRay.h"
#include "dw4/maths/igVec2f.h"
#include "dw4/scenegraph/igGraphPath.h"
#include "dw4/scenegraph/igIntersectTraversal.h"
#include "dw4/viewer/igViewerParameters.h"
#include "dw4/windowinput/igController.h"
#include "dw4/windowinput/igMouse.h"
#include "dw4/windowinput/igWindow.h"

class igHit;

namespace Gap {
namespace Viewer {
/* Selects what is under the cursor. 188 bytes. */
class igPickMode : public igViewMode {
public:
    igSmartPointer<igViewerParameters> _parameters; /* +76 */
    igSmartPointer<igGuiSystem> _guiSystem;        /* +80 */
    igSmartPointer<igMouseCursor> _cursor;         /* +84 */
    igSmartPointer<igMouseCursor> _savedCursor;    /* +88 */
    bool _savedCursorState;                        /* +92 */
    char _pad93[3];
    igSmartPointer<igIntersectTraversal> _intersectTraversal; /* +96 */
    igSmartPointer<igRay> _ray;                    /* +100 */
    float _impactLength;                           /* +104 */
    bool _hit;                                     /* +108 */
    char _pad109[3];
    igSmartPointer<igGraphPath> _hitPath;          /* +112 */
    igMatrix44f _inverseProjectionMatrix;          /* +116 */
    igVec2f _joystickT;                            /* +180 */
    IG_OBJECT_DEFINE(igPickMode)
    static igMetaField *k_parameters;
    static igMetaField *k_guiSystem;
    static igMetaField *k_cursor;
    static igMetaField *k_savedCursor;
    static igMetaField *k_savedCursorState;
    static igMetaField *k_intersectTraversal;
    static igMetaField *k_ray;
    static igMetaField *k_impactLength;
    static igMetaField *k_hit;
    static igMetaField *k_hitPath;
    static igMetaField *k_inverseProjectionMatrix;
    static igMetaField *k_joystickT;
    virtual void mouseButtonEvent(Display::igMouse::MOUSE_BUTTON button, bool status);
    virtual void controllerMotionEvent(int controllerNum, unsigned short joystick, float x, float y);
    virtual void controllerButtonEvent(int controllerNum, Display::igController::BUTTONS button, bool status);
    virtual void transform(float deltaTime);
    virtual void start();
    virtual void stop();
    void hit(igHit *hit);
    void pick();
    inline void setCursor(igMouseCursor *cursor) { _cursor = cursor; }
    inline void setParameters(igViewerParameters *parameters) { _parameters = parameters; }
    inline void setGuiSystem(igGuiSystem *guiSystem) { _guiSystem = guiSystem; }
};
}
}

#endif
