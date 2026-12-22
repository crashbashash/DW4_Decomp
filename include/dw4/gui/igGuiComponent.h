#ifndef DW4_GUI_IGGUICOMPONENT_H
#define DW4_GUI_IGGUICOMPONENT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igGui.h"
#include "dw4/gui/igGuiComponentAspect.h"
#include "dw4/gui/igGuiComponentController.h"
#include "dw4/gui/igGuiComponentModel.h"
#include "dw4/gui/igGuiComponentNode.h"

namespace Gap {
namespace Gui {
/* A part of the user interface, joined from a model, a look and a controller, with its node in the scene. 36 bytes. */
class igGuiComponent : public igObject {
public:
    igGuiSystem *_guiSystem;                       /* +8 */
    igSmartPointer<igGuiComponentController> _controller; /* +12 */
    igSmartPointer<igGuiComponentModel> _model;    /* +16 */
    igSmartPointer<igGuiComponentAspect> _aspect;  /* +20 */
    igGuiComponent *_parent;                       /* +24 */
    igSmartPointer<igGuiComponentNode> _node;      /* +28 */
    bool _linked;                                  /* +32 */
    char _pad33[3];
    IG_OBJECT_DEFINE(igGuiComponent)
private:
    static igMetaField *k_guiSystem;
protected:
    static igMetaField *k_controller;
public:
    static igMetaField *k_model;
    static igMetaField *k_aspect;
    static igMetaField *k_parent;
    static igMetaField *k_node;
    static igMetaField *k_linked;
    inline igGuiComponentController *getController() const { return _controller; }
    inline igGuiComponentModel *getModel() const { return _model; }
    inline igGuiComponentAspect *getAspect() const { return _aspect; }
    inline void setParent(igGuiComponent *parentParam) { _parent = parentParam; }
    inline igGuiComponent *getParent() const { return _parent; }
    inline void setGuiSystem(igGuiSystem *guiSystemParam) { _guiSystem = guiSystemParam; }
    inline igGuiComponentNode *getNode() const { return _node; }
    inline bool isLinked() { return _linked; }
    void unlink();
    igGuiComponent *getNextChild(igGuiComponent *child, IG_DIRECTION direction);
    bool isEnabled();
    void setHasFocus(bool hasFocus);
    void setMouseOver(bool mouseOver);
    void setPushed(bool pushed);
    bool isPushed();
    static igGuiComponent *getFromPath(igGraphPath *gp);
    virtual void userResetFields(bool resetPersistent);
    virtual void userRelease();
};
}
}

#endif
