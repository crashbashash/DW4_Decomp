#ifndef DW4_MATHS_IGAABOXLIST_H
#define DW4_MATHS_IGAABOXLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igAABox.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igAABoxList : public Core::igTObjectList<igAABox> {
public:
    IG_OBJECT_DEFINE(igAABoxList)
};
}
}

#endif
