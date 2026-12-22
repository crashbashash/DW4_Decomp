#ifndef DW4_DATAPUMP_IGNONREFCOUNTEDMATRIXOBJECTLIST_H
#define DW4_DATAPUMP_IGNONREFCOUNTEDMATRIXOBJECTLIST_H

#include "dw4/core/igTNonRefCountedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/datapump/igMatrixObject.h"

namespace Gap {
namespace Utils {
/* 20 bytes */
class igNonRefCountedMatrixObjectList : public Core::igTNonRefCountedObjectList<igMatrixObject> {
public:
    IG_OBJECT_DEFINE(igNonRefCountedMatrixObjectList)
};
}
}

#endif
