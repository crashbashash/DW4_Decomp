#ifndef DW4_GAME_BEMODELCTRLDATA_H
#define DW4_GAME_BEMODELCTRLDATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* One sequence of a model, by name: its commands in order. 16 bytes. */
class beModelCtrlData : public igNamedObject {
public:
    igSmartPointer<igNamedObjectList> _comList;    /* +12 */
    IG_OBJECT_DEFINE(beModelCtrlData)
private:
    static igMetaField *k_comList;
};
}
}

#endif
