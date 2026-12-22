#ifndef DW4_CORE_IGSHORTLIST_H
#define DW4_CORE_IGSHORTLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igShortList : public Core::igTDataList<short> {
public:
    IG_OBJECT_DEFINE(igShortList)
private:
    static igMetaField *k_data;
};
}
}

#endif
