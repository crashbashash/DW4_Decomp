#ifndef DW4_GUI_IGONOFFMODEL_H
#define DW4_GUI_IGONOFFMODEL_H

#include "dw4/gui/igGuiComponentModel.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gui {
/* The state of a component that is on or off. 40 bytes. */
class igOnOffModel : public igGuiComponentModel {
public:
    bool _value;                                   /* +36 */
    char _pad37[3];
    IG_OBJECT_DEFINE(igOnOffModel)
    static igMetaField *k_value;
};
}
}

#endif
