#ifndef DW4_GUI_IGONOFFVALUEOBSERVERLIST_H
#define DW4_GUI_IGONOFFVALUEOBSERVERLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gui/igOnOffValueObserver.h"

namespace Gap {
namespace Gui {
/* 20 bytes */
class igOnOffValueObserverList : public Core::igTObjectList<igOnOffValueObserver> {
public:
    IG_OBJECT_DEFINE(igOnOffValueObserverList)
};
}
}

#endif
