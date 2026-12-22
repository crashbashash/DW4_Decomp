#ifndef DW4_GUI_IGRADIOGROUPMODEL_H
#define DW4_GUI_IGRADIOGROUPMODEL_H

#include "dw4/gui/igModel.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gui {
/* Which button of a radio group is on. 16 bytes. */
class igRadioGroupModel : public igModel {
public:
    int _selected;                                 /* +12 */
    IG_OBJECT_DEFINE(igRadioGroupModel)
    static igMetaField *k_selected;
};
}
}

#endif
