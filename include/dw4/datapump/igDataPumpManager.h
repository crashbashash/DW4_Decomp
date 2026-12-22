#ifndef DW4_DATAPUMP_IGDATAPUMPMANAGER_H
#define DW4_DATAPUMP_IGDATAPUMPMANAGER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/datapump/igDataPumpList.h"

namespace Gap {
namespace Utils {
/* Updates data pumps. 12 bytes. */
class igDataPumpManager : public igObject {
public:
    igSmartPointer<igDataPumpList> _dataPumpList;  /* +8 */
    IG_OBJECT_DEFINE(igDataPumpManager)
private:
    static igMetaField *k_dataPumpList;
public:
    bool update(long long time);
    bool append(igDataPumpList *list);
    bool append(igDataPumpInfo *info);
};
}
}

#endif
