#ifndef DW4_GUI_IGEVENTRECEIVERORDEREDLIST_H
#define DW4_GUI_IGEVENTRECEIVERORDEREDLIST_H

#include "dw4/core/igTDependencyOrderedList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gui/igEventReceiver.h"

namespace Gap {
namespace Gui {
/* 28 bytes */
class igEventReceiverOrderedList : public Core::igTDependencyOrderedList<igEventReceiver> {
public:
    IG_OBJECT_DEFINE(igEventReceiverOrderedList)
};
}
}

#endif
