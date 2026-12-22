#ifndef DW4_CORE_IGUNSIGNEDINTLIST_H
#define DW4_CORE_IGUNSIGNEDINTLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igUnsignedIntList : public Core::igTDataList<unsigned int> {
public:
    IG_OBJECT_DEFINE(igUnsignedIntList)
private:
    static igMetaField *k_data;
};
}
}

#endif
