#ifndef DW4_CORE_IGCONTEXTLIST_H
#define DW4_CORE_IGCONTEXTLIST_H

#include "dw4/core/igTNonRefCountedObjectList.h"
#include "dw4/core/igContext.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igContextList : public Core::igTNonRefCountedObjectList<igContext> {
public:
    IG_OBJECT_DEFINE(igContextList)
};
}
}

#endif
