#ifndef DW4_GUI_IGFIELDCHANGEVIEWLIST_H
#define DW4_GUI_IGFIELDCHANGEVIEWLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gui/igFieldChangeView.h"

namespace Gap {
namespace Gui {
/* 20 bytes */
class igFieldChangeViewList : public Core::igTObjectList<igFieldChangeView> {
public:
    IG_OBJECT_DEFINE(igFieldChangeViewList)
};
}
}

#endif
