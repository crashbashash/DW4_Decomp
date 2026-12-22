#ifndef DW4_GUI_IGONOFFCOLORCHANGER_H
#define DW4_GUI_IGONOFFCOLORCHANGER_H

#include "dw4/gui/igBasicColorChanger.h"
#include "dw4/core/igObjectMacros.h"

class igVec4f;

namespace Gap {
namespace Gui {
/* Other colours for a component that is on than for one that is off. 88 bytes. */
class igOnOffColorChanger : public igBasicColorChanger {
public:
    IG_OBJECT_DEFINE(igOnOffColorChanger)
    virtual const igVec4f &getColor(igGuiComponentModel *model);
    void setColor(bool focused, bool pushed, bool disabled, const igVec4f &color);
};
}
}

#endif
