#ifndef DW4_GAME_BEDATAOBJFLOATLIST_H
#define DW4_GAME_BEDATAOBJFLOATLIST_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* A named row of numbers of a data list. 16 bytes. */
class beDataObjFloatList : public igNamedObject {
public:
    igSmartPointer<igFloatList> _data;             /* +12 */
    IG_OBJECT_DEFINE(beDataObjFloatList)
private:
    static igMetaField *k_data;
};
}
}

#endif
