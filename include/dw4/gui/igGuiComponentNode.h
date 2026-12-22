#ifndef DW4_GUI_IGGUICOMPONENTNODE_H
#define DW4_GUI_IGGUICOMPONENTNODE_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gui {
/* The scene node of a component; a hit on it leads back to the component. 36 bytes. */
class igGuiComponentNode : public igGroup {
public:
    igGuiComponent *_component;                    /* +32 */
    IG_OBJECT_DEFINE(igGuiComponentNode)
private:
    static igMetaField *k_component;
public:
    inline void setComponent(igGuiComponent *componentParam) { _component = componentParam; }
    inline igGuiComponent *getComponent() const { return _component; }
protected:
    virtual void userResetFields(bool resetPersistent);
};
}
}

#endif
