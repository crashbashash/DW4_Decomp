#ifndef DW4_CORE_IGUNSIGNEDSHORTLIST_H
#define DW4_CORE_IGUNSIGNEDSHORTLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igUnsignedShortList : public Core::igTDataList<unsigned short> {
public:
    IG_OBJECT_DEFINE(igUnsignedShortList)
private:
    static igMetaField *k_data;
};
}
}

#endif
