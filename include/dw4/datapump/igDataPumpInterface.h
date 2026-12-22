#ifndef DW4_DATAPUMP_IGDATAPUMPINTERFACE_H
#define DW4_DATAPUMP_IGDATAPUMPINTERFACE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Utils {
/* Where a data pump takes its value from. 8 bytes. */
class igDataPumpInterface : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igDataPumpInterface)
    virtual igMetaField *getMetaField() = 0;
    virtual void update(long long time) = 0;
};
}
}

#endif
