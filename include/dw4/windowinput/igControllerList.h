#ifndef DW4_WINDOWINPUT_IGCONTROLLERLIST_H
#define DW4_WINDOWINPUT_IGCONTROLLERLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/windowinput/igController.h"

namespace Gap {
namespace Display {
/* 20 bytes */
class igControllerList : public Core::igTObjectList<igController> {
public:
    IG_OBJECT_DEFINE(igControllerList)
};
}
}

#endif
