#ifndef DW4_DATAPUMP_IGMATRIXOBJECTLIST_H
#define DW4_DATAPUMP_IGMATRIXOBJECTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/datapump/igMatrixObject.h"

namespace Gap {
namespace Utils {
/* 20 bytes */
class igMatrixObjectList : public Core::igTObjectList<igMatrixObject> {
public:
    IG_OBJECT_DEFINE(igMatrixObjectList)
};
}
}

#endif
