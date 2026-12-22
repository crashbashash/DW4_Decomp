#ifndef DW4_CORE_IGCONTEXTEXTLIST_H
#define DW4_CORE_IGCONTEXTEXTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igContextExtList : public Core::igTObjectList<igContextExt> {
public:
    IG_OBJECT_DEFINE(igContextExtList)
};
}
}

#endif
