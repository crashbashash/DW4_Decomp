#ifndef DW4_MATHS_IGVEC2FLIST_H
#define DW4_MATHS_IGVEC2FLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec2f.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igVec2fList : public Core::igTDataList<igVec2f> {
public:
    IG_OBJECT_DEFINE(igVec2fList)
private:
    static igMetaField *k_data;
};
}
}

#endif
