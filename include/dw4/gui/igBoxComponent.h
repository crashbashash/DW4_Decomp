#ifndef DW4_GUI_IGBOXCOMPONENT_H
#define DW4_GUI_IGBOXCOMPONENT_H

#include "dw4/gui/igGuiComponent.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gui {
/* A component that holds others. 36 bytes. */
class igBoxComponent : public igGuiComponent {
public:
    IG_OBJECT_DEFINE(igBoxComponent)
    void appendChild(igGuiComponent *child);
};
}
}

namespace Gap {
namespace Gui {

/* The kit's model of a box (alchemy-kit_202309 igGui/igBoxComponent.h). Nothing here registers it: that part of it the original's
 * linker removed. */
class igBoxModel : public igGuiComponentModel {
public:
    IG_OBJECT_DEFINE(igBoxModel)
    igSmartPointer<igGuiComponentList> _children;
    static igMetaField *k_children;
    void appendChild(igGuiComponent *child);
    void insertChild(int i, igGuiComponent *child);
};
}
}

#endif
