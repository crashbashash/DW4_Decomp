#ifndef DW4_GUI_IGGUISYSTEMMODEL_H
#define DW4_GUI_IGGUISYSTEMMODEL_H

#include "dw4/gui/igModel.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igGuiComponent.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igVec2f.h"

namespace Gap {
namespace Gui {
/* The state of the user interface: the mouse, and which component is focused, pressed or under it. 184 bytes. */
class igGuiSystemModel : public igModel {
public:
    igVec2f _windowSize;                           /* +12 */
    igVec2f _mousePosition;                        /* +20 */
    bool _mousePressed;                            /* +28 */
    char _pad29[3];
    igMatrix44f _viewMatrix;                       /* +32 */
    igMatrix44f _projectionMatrix;                 /* +96 */
    bool _active;                                  /* +160 */
    char _pad161[3];
    igSmartPointer<igGuiComponent> _rootComponent; /* +164 */
    igSmartPointer<igGuiComponent> _focusedComponent; /* +168 */
    igSmartPointer<igGuiComponent> _componentUnderMouse; /* +172 */
    igSmartPointer<igGuiComponent> _pushedComponent; /* +176 */
    bool _windowCloseRequested;                    /* +180 */
    char _pad181[3];
    IG_OBJECT_DEFINE(igGuiSystemModel)
    static igMetaField *k_windowSize;
    static igMetaField *k_mousePosition;
    static igMetaField *k_mousePressed;
    static igMetaField *k_viewMatrix;
    static igMetaField *k_projectionMatrix;
    static igMetaField *k_active;
    static igMetaField *k_rootComponent;
    static igMetaField *k_focusedComponent;
    static igMetaField *k_componentUnderMouse;
    static igMetaField *k_pushedComponent;
    static igMetaField *k_windowCloseRequested;
    virtual void userResetFields(bool resetPersistent);
    void setFocusedComponent(igGuiComponent *component);
};
}
}

#endif
