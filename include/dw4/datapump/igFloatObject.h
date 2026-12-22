#ifndef DW4_DATAPUMP_IGFLOATOBJECT_H
#define DW4_DATAPUMP_IGFLOATOBJECT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Utils {
/* 12 bytes */
class igFloatObject : public igObject {
public:
    float _value;                                  /* +8 */
    IG_OBJECT_DEFINE(igFloatObject)
private:
    static igMetaField *k_value;
};
}
}

#endif
