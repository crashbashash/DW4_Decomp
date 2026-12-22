#ifndef DW4_GFX_IGCUSTOMSTATECOLLECTION_H
#define DW4_GFX_IGCUSTOMSTATECOLLECTION_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"
#include "dw4/gfx/igCustomState.h"

namespace Gap {
namespace Gfx {
/* Custom states that belong together, under one name. 28 bytes. */
class igCustomStateCollection : public Core::igTObjectList<igCustomState> {
public:
    igStringRef _name;                             /* +20 */
    unsigned int _flags;                           /* +24 */
    IG_OBJECT_DEFINE(igCustomStateCollection)
    void setName(const char *name) { _name = name; }
protected:
    static igMetaField *k_name;
    static igMetaField *k_flags;
};
}
}

#endif
