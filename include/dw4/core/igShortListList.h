#ifndef DW4_CORE_IGSHORTLISTLIST_H
#define DW4_CORE_IGSHORTLISTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igShortList.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igShortListList : public Core::igTObjectList<igShortList> {
public:
    IG_OBJECT_DEFINE(igShortListList)
};
}
}

#endif
