#ifndef DW4_CORE_IGFLOATLISTLIST_H
#define DW4_CORE_IGFLOATLISTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igFloatListList : public Core::igTObjectList<igFloatList> {
public:
    IG_OBJECT_DEFINE(igFloatListList)
};
}
}

#endif
