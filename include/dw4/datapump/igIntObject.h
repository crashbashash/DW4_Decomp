#ifndef DW4_DATAPUMP_IGINTOBJECT_H
#define DW4_DATAPUMP_IGINTOBJECT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Utils {
/* 12 bytes */
class igIntObject : public igObject {
public:
    int _value;                                    /* +8 */
    IG_OBJECT_DEFINE(igIntObject)
private:
    static igMetaField *k_value;
};
}
}

#endif
