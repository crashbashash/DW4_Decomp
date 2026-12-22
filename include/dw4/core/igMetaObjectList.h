#ifndef DW4_CORE_IGMETAOBJECTLIST_H
#define DW4_CORE_IGMETAOBJECTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igMetaObjectList : public Core::igTObjectList<igMetaObject> {
public:
    IG_OBJECT_DEFINE(igMetaObjectList)
};
}
}

#endif
