#ifndef DW4_GUI_IGGUISYSTEM_H
#define DW4_GUI_IGGUISYSTEM_H

#include "dw4/gui/igEventReceiver.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igGui.h"
#include "dw4/gui/igGuiSystemModel.h"
#include "dw4/gui/igGuiSystemRenderer.h"
#include "dw4/gui/igMouseCursor.h"
#include "dw4/gui/igViewList.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igAttrSet.h"
#include "dw4/scenegraph/igTransform.h"
#include "dw4/windowinput/igController.h"
#include "dw4/windowinput/igInputEnums.h"
#include "dw4/windowinput/igMouse.h"
#include "dw4/windowinput/igWindow.h"

namespace Gap {
namespace Gui {
/* The user interface: gets the events, keeps the focus and the mouse cursor, and draws the root component. 36 bytes. */
class igGuiSystem : public igEventReceiver {
public:
    igSmartPointer<igGuiSystemRenderer> _renderer; /* +8 */
    igSmartPointer<igGuiSystemModel> _model;       /* +12 */
    igSmartPointer<igViewList> _viewList;          /* +16 */
    igSmartPointer<igAttrSet> _root;               /* +20 */
    igSmartPointer<igMouseCursor> _mouseCursor;    /* +24 */
    igSmartPointer<igTransform> _mouseCursorTransform; /* +28 */
    bool _mouseCursorVisible;                      /* +32 */
    char _pad33[3];
    IG_OBJECT_DEFINE(igGuiSystem)
private:
    static igMetaField *k_renderer;
public:
    static igMetaField *k_model;
    static igMetaField *k_viewList;
    static igMetaField *k_root;
    static igMetaField *k_mouseCursor;
    static igMetaField *k_mouseCursorTransform;
    static igMetaField *k_mouseCursorVisible;
    inline igGuiSystemRenderer *getRenderer() const { return _renderer; }
    inline igGuiSystemModel *getModel() const { return _model; }
    inline igMouseCursor *getMouseCursor() const { return _mouseCursor; }
    inline bool getMouseCursorVisible() const { return _mouseCursorVisible; }
    virtual bool keyEvent(Display::igKey::KEY_VALUES key, bool status);
    virtual bool mouseMotionEvent(float x, float y);
    virtual bool mouseButtonEvent(Display::igMouse::MOUSE_BUTTON button, bool status);
    virtual bool controllerMotionEvent(int controllerNum, unsigned short joystick, float x, float y);
    virtual bool controllerButtonEvent(int controllerNum, Display::igController::BUTTONS button, bool status);
    virtual bool windowResizeEvent(int width, int height);
    virtual bool windowCloseEvent();
    void setRootComponent(igGuiComponent *component);
    void setMouseCursor(igMouseCursor *cursor);
    void showCursor(bool visible);
    inline bool closeRequested() { return _model->_windowCloseRequested; }
    inline void setFocusedComponent(igGuiComponent *component) { _model->setFocusedComponent(component); }
    void updateMouseCursorPosition(igVec3f position);
protected:
    virtual void userResetFields(bool resetPersistent);
public:
    void move(IG_DIRECTION direction);
    void pressFocusedComponent();
    igGuiComponent *getNextComponent(igGuiComponent *component, IG_DIRECTION direction);
};
}
}

#endif
