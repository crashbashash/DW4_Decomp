#ifndef DW4_GUI_IGCOLORCHANGER_H
#define DW4_GUI_IGCOLORCHANGER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

class igVec4f;

namespace Gap {
namespace Gui {
/* Chooses the colour of an element by the state of its component. 8 bytes. */
class igColorChanger : public igObject {
public:
    IG_OBJECT_DEFINE(igColorChanger)
    virtual const igVec4f &getColor(igGuiComponentModel *model);
};
}
}

#endif
