#ifndef DW4_CORE_IGLONGLIST_H
#define DW4_CORE_IGLONGLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igLongList : public Core::igTDataList<long long> {
public:
    IG_OBJECT_DEFINE(igLongList)
private:
    static igMetaField *k_data;
};
}
}

#endif
