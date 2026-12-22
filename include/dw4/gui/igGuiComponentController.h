#ifndef DW4_GUI_IGGUICOMPONENTCONTROLLER_H
#define DW4_GUI_IGGUICOMPONENTCONTROLLER_H

#include "dw4/gui/igView.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gui/igGui.h"

namespace Gap { namespace Gui { class igNotifyEvent; } }

namespace Gap {
namespace Gui {
/* How a component answers to the mouse and the keys. 12 bytes. */
class igGuiComponentController : public igView {
public:
    IG_OBJECT_DEFINE(igGuiComponentController)
    virtual int isCompatible(igModel *model);
    virtual void notify(const igNotifyEvent &event);
    virtual igGuiComponent *getNextChild(igGuiComponent *component, IG_DIRECTION direction) { return 0; }
    virtual void onEnable() {}
    virtual void onDisable() {}
    virtual void onGetFocus() {}
    virtual void onLoseFocus() {}
    virtual void onMouseEnter() {}
    virtual void onMouseLeave() {}
    virtual void onPush() {}
    virtual void onPull() {}
    virtual bool userMove(IG_DIRECTION direction) { return false; }
};
}
}

#endif
