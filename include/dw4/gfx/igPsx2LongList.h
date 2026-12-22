#ifndef DW4_GFX_IGPSX2LONGLIST_H
#define DW4_GFX_IGPSX2LONGLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* 20 bytes */
class igPsx2LongList : public Core::igTDataList<long long> {
public:
    IG_OBJECT_DEFINE(igPsx2LongList)
protected:
    static igMetaField *k_data;
};
}
}

#endif
