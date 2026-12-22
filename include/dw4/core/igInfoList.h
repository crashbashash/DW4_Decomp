#ifndef DW4_CORE_IGINFOLIST_H
#define DW4_CORE_IGINFOLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igInfo.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igInfoList : public Core::igTObjectList<igInfo> {
public:
    IG_OBJECT_DEFINE(igInfoList)
};
}
}

#endif
