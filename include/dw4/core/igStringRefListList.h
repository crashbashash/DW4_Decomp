#ifndef DW4_CORE_IGSTRINGREFLISTLIST_H
#define DW4_CORE_IGSTRINGREFLISTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRefList.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igStringRefListList : public Core::igTObjectList<igStringRefList> {
public:
    IG_OBJECT_DEFINE(igStringRefListList)
};
}
}

#endif
