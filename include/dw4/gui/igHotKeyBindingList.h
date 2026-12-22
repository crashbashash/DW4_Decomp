#ifndef DW4_GUI_IGHOTKEYBINDINGLIST_H
#define DW4_GUI_IGHOTKEYBINDINGLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gui/igHotKeyBinding.h"

namespace Gap {
namespace Gui {
/* 20 bytes */
class igHotKeyBindingList : public Core::igTObjectList<igHotKeyBinding> {
public:
    IG_OBJECT_DEFINE(igHotKeyBindingList)
};
}
}

#endif
