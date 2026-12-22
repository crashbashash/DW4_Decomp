#ifndef DW4_MATHS_IGVEC3FLIST_H
#define DW4_MATHS_IGVEC3FLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igVec3fList : public Core::igTDataList<igVec3f> {
public:
    IG_OBJECT_DEFINE(igVec3fList)
private:
    static igMetaField *k_data;
};
}
}

extern "C" {
extern igMetaObject *g_igVec3fList_metaObject;
}

#endif
