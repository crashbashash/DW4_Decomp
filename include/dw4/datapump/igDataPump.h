#ifndef DW4_IGDATAPUMP_H
#define DW4_IGDATAPUMP_H

#include "dw4/core/igSmartPointer.h"

/* igDataPumpInterface, the source end of a data pump: it describes the field of itself that holds its
 * output and brings that output up to a time. Abstract, so it registers no fields and reflected.h has no
 * struct for it. */
class igDataPumpInterface : public Gap::Core::igObject {
public:
    virtual Gap::Core::igMetaField *getOutputField() = 0;
    virtual void update(long long time) = 0;
};

/* igDataPump copies its interface's output into a field of a destination object (_destObj, _destMeta). */
extern "C" {
extern igMetaObject *g_igDataPumpInterface_metaObject;
igDataPump *igDataPump_Create(igMemoryPoolView *pool);
void igDataPump_SetDestByFieldName(igDataPump *self, const igSmartPointer<Gap::Core::igObject> &destObj, const char *destName);
void igDataPump_SetDataPumpInterface(igDataPump *self, const igSmartPointer<igDataPumpInterface> &dpi);
}

#endif
