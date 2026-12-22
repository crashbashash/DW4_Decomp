#ifndef DW4_CORE_IGPOINTERLISTLIST_H
#define DW4_CORE_IGPOINTERLISTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igPointerList.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igPointerListList : public Core::igTObjectList<igPointerList> {
public:
    IG_OBJECT_DEFINE(igPointerListList)
};
}
}

#endif
