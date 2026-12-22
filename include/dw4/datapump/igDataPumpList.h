#ifndef DW4_DATAPUMP_IGDATAPUMPLIST_H
#define DW4_DATAPUMP_IGDATAPUMPLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/datapump/igDataPump.h"

namespace Gap {
namespace Utils {
/* 20 bytes */
class igDataPumpList : public Core::igTObjectList<igDataPump> {
public:
    IG_OBJECT_DEFINE(igDataPumpList)
};
}
}

#endif
