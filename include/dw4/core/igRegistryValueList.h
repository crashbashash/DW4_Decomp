#ifndef DW4_CORE_IGREGISTRYVALUELIST_H
#define DW4_CORE_IGREGISTRYVALUELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igRegistryValue.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igRegistryValueList : public Core::igTObjectList<igRegistryValue> {
public:
    IG_OBJECT_DEFINE(igRegistryValueList)
};
}
}

#endif
