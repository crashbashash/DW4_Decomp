#ifndef DW4_CORE_IGMETAOBJECTLISTLIST_H
#define DW4_CORE_IGMETAOBJECTLISTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igMetaObjectListList : public Core::igTObjectList<igMetaObjectList> {
public:
    IG_OBJECT_DEFINE(igMetaObjectListList)
};
}
}

#endif
