#ifndef DW4_MATHS_IGMATRIX44FLIST_H
#define DW4_MATHS_IGMATRIX44FLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igMatrix44fList : public Core::igTDataList<igMatrix44f> {
public:
    IG_OBJECT_DEFINE(igMatrix44fList)
private:
    static igMetaField *k_data;
};
}
}

#endif
