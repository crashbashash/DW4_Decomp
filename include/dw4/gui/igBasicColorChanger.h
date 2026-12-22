#ifndef DW4_GUI_IGBASICCOLORCHANGER_H
#define DW4_GUI_IGBASICCOLORCHANGER_H

#include "dw4/gui/igColorChanger.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec4f.h"

namespace Gap {
namespace Gui {
/* One colour for each state of a component. 88 bytes. */
class igBasicColorChanger : public igColorChanger {
public:
    igVec4f _colors[4];                            /* +8 */
    igVec4f _disabledColor;                        /* +72 */
    IG_OBJECT_DEFINE(igBasicColorChanger)
protected:
    static igMetaField *k_colors;
public:
    static igMetaField *k_disabledColor;
    virtual const igVec4f &getColor(igGuiComponentModel *model);
    void setColor(bool focused, bool pushed, bool disabled, const igVec4f &color);
};
}
}

#endif
