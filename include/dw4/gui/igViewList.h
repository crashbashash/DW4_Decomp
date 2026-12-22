#ifndef DW4_GUI_IGVIEWLIST_H
#define DW4_GUI_IGVIEWLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gui/igView.h"

namespace Gap {
namespace Gui {
/* 20 bytes */
class igViewList : public Core::igTObjectList<igView> {
public:
    IG_OBJECT_DEFINE(igViewList)
};
}
}

#endif
