#ifndef DW4_DATAPUMP_IGBOOLOBJECT_H
#define DW4_DATAPUMP_IGBOOLOBJECT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Utils {
/* 12 bytes */
class igBoolObject : public igObject {
public:
    bool _value;                                   /* +8 */
    char _pad9[3];
    IG_OBJECT_DEFINE(igBoolObject)
private:
    static igMetaField *k_value;
};
}
}

#endif
