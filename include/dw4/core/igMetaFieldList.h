#ifndef DW4_CORE_IGMETAFIELDLIST_H
#define DW4_CORE_IGMETAFIELDLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igMetaFieldList : public Core::igTObjectList<igMetaField> {
public:
    IG_OBJECT_DEFINE(igMetaFieldList)
};
}
}

#endif
