#ifndef DW4_CORE_IGREGISTRYVALUE_H
#define DW4_CORE_IGREGISTRYVALUE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringObj.h"

namespace Gap {
namespace Core {
/* One setting: its section, its name and its text. 20 bytes. */
class igRegistryValue : public igObject {
public:
    int _section;                                  /* +8 */
    igStringObjRef _value;                         /* +12 */
    igStringObjRef _valueName;                     /* +16 */
    IG_OBJECT_DEFINE(igRegistryValue)
    static igMetaField *k_section;
    static igMetaField *k_value;
    static igMetaField *k_valueName;
};
}
}

#endif
