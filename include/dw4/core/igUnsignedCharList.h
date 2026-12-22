#ifndef DW4_CORE_IGUNSIGNEDCHARLIST_H
#define DW4_CORE_IGUNSIGNEDCHARLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igUnsignedCharList : public Core::igTDataList<unsigned char> {
public:
    IG_OBJECT_DEFINE(igUnsignedCharList)
private:
    static igMetaField *k_data;
};
}
}

#endif
