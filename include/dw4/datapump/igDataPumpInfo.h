#ifndef DW4_DATAPUMP_IGDATAPUMPINFO_H
#define DW4_DATAPUMP_IGDATAPUMPINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/datapump/igDataPumpList.h"

namespace Gap {
namespace Utils {
/* The data pumps of a file. 24 bytes. */
class igDataPumpInfo : public igInfo {
public:
    igSmartPointer<igDataPumpList> _dataPumpList;  /* +20 */
    IG_OBJECT_DEFINE(igDataPumpInfo)
private:
    static igMetaField *k_dataPumpList;
public:
    igDataPumpList *getList();
    int append(igDataPump *pump);
};
}
}

#endif
