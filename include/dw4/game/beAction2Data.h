#ifndef DW4_GAME_BEACTION2DATA_H
#define DW4_GAME_BEACTION2DATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* One action of a model, by name: the steps to play in order. 16 bytes. */
class beAction2Data : public igNamedObject {
public:
    igSmartPointer<igNamedObjectList> _comList;    /* +12 */
    IG_OBJECT_DEFINE(beAction2Data)
private:
    static igMetaField *k_comList;
public:
    inline igNamedObjectList *getComList() const { return _comList; }
};
}
}

#endif
