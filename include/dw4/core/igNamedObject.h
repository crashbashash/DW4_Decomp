#ifndef DW4_CORE_IGNAMEDOBJECT_H
#define DW4_CORE_IGNAMEDOBJECT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* 12 bytes */
class igNamedObject : public igObject {
public:
    igStringRef _name;                             /* +8 */
    IG_OBJECT_DEFINE(igNamedObject)
    static igMetaField *k_name;
    void setName(const char *name);
    inline const char *getName() const { return _name.p ? (const char *)_name.p : ""; }
    inline const igStringRef &getNameRef() const { return _name; }
};
}
}

/* igNamedObject: an igObject with a name. Gap::Core::igNamedObject::k_name is its `_name` field, the key the property lookups search on. */

extern "C" {

extern int g_igNamedObject_vtable[4];

}

#endif
