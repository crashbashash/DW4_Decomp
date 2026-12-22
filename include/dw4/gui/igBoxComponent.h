#ifndef DW4_IGBOXCOMPONENT_H
#define DW4_IGBOXCOMPONENT_H

#include "dw4/support/reflected.h"

namespace Gap {
namespace Gui {

/* The kit's model of a box (alchemy-kit_202309 igGui/igBoxComponent.h). This build registers igBoxComponent only. */
class igBoxModel : public igGuiComponentModel {
public:
    igSmartPointer<igGuiComponentList> _children;
    static igMetaField *k_children;
    void appendChild(igGuiComponent *child);
    void insertChild(int i, igGuiComponent *child);
};
}
}

#endif
