#ifndef DW4_CORE_IGPOINTERLIST_H
#define DW4_CORE_IGPOINTERLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igPointerList : public Core::igTDataList<void *> {
public:
    IG_OBJECT_DEFINE(igPointerList)
private:
    static igMetaField *k_data;
};
}
}

#endif
