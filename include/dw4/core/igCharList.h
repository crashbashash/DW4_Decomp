#ifndef DW4_CORE_IGCHARLIST_H
#define DW4_CORE_IGCHARLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igCharList : public Core::igTDataList<char> {
public:
    IG_OBJECT_DEFINE(igCharList)
private:
    static igMetaField *k_data;
};
}
}

#endif
