#ifndef DW4_CORE_IGCONTEXTEXTINFO_H
#define DW4_CORE_IGCONTEXTEXTINFO_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* What a context knows of an extension before it is made: its class, its name and its vendor. 20 bytes. */
class igContextExtInfo : public igObject {
public:
    igSmartPointer< ::igMetaObject> _pMeta;        /* +8 */
    igStringRef _pName;                            /* +12 */
    char *_pVendorName;                            /* +16 */
    IG_OBJECT_DEFINE(igContextExtInfo)
    static igMetaField *k_pMeta;
    static igMetaField *k_pName;
    static igMetaField *k_pVendorName;
};
}
}

#endif
