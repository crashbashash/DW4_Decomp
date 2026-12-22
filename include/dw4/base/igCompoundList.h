#ifndef DW4_BASE_IGCOMPOUNDLIST_H
#define DW4_BASE_IGCOMPOUNDLIST_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* 20 bytes */
class igCompoundList : public igObject {
public:
    int _count;                                    /* +8 */
    int _capacity;                                 /* +12 */
    unsigned char *_data;                          /* +16 */
    IG_OBJECT_DEFINE(igCompoundList)
private:
    static igMetaField *k_count;
public:
    static igMetaField *k_capacity;
    static igMetaField *k_data;
};
}
}

#endif
