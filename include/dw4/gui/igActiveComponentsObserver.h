#ifndef DW4_GUI_IGACTIVECOMPONENTSOBSERVER_H
#define DW4_GUI_IGACTIVECOMPONENTSOBSERVER_H

#include "dw4/gui/igGuiSystemModel.h"
#include "dw4/gui/igView.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igGuiComponent.h"

namespace Gap { namespace Gui { class igNotifyEvent; } }

namespace Gap {
namespace Gui {
/* Tells the components when the one under the mouse, the focused one or the pressed one changes. 24 bytes. */
class igActiveComponentsObserver : public igView {
public:
    igSmartPointer<igGuiComponent> _oldComponentUnderMouse; /* +12 */
    igSmartPointer<igGuiComponent> _oldFocusedComponent; /* +16 */
    igSmartPointer<igGuiComponent> _oldPushedComponent; /* +20 */
    IG_OBJECT_DEFINE(igActiveComponentsObserver)
private:
    static igMetaField *k_oldComponentUnderMouse;
public:
    static igMetaField *k_oldFocusedComponent;
    static igMetaField *k_oldPushedComponent;
    virtual int isCompatible(igModel *model) { return model->isOfType(igGuiSystemModel::getClassTypeSafe()); }
protected:
    virtual void notify(const igNotifyEvent &event);
private:
    void propagateChildHasFocus(igGuiComponent *component, igGuiComponent *stop, bool childHasFocus);
public:
    igGuiComponent *findFocusedComponentUp(igGuiComponent *component);
};
}
}

#endif
