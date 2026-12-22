#ifndef DW4_CORE_IGCONTEXTEXTINFOLIST_H
#define DW4_CORE_IGCONTEXTEXTINFOLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igContextExtInfo.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igContextExtInfoList : public Core::igTObjectList<igContextExtInfo> {
public:
    IG_OBJECT_DEFINE(igContextExtInfoList)
};
}
}

#endif
