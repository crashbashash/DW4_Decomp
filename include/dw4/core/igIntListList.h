#ifndef DW4_CORE_IGINTLISTLIST_H
#define DW4_CORE_IGINTLISTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igIntListList : public Core::igTObjectList<igIntList> {
public:
    IG_OBJECT_DEFINE(igIntListList)
};
}
}

#endif
