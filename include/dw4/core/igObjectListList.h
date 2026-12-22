#ifndef DW4_CORE_IGOBJECTLISTLIST_H
#define DW4_CORE_IGOBJECTLISTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igObjectListList : public Core::igTObjectList<igObjectList> {
public:
    IG_OBJECT_DEFINE(igObjectListList)
};
}
}

#endif
