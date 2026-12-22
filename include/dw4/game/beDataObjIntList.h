#ifndef DW4_GAME_BEDATAOBJINTLIST_H
#define DW4_GAME_BEDATAOBJINTLIST_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* A named row of whole numbers, such as the values of each Digimon a player has been. 16 bytes. */
class beDataObjIntList : public igNamedObject {
public:
    igSmartPointer<igIntList> _data;               /* +12 */
    IG_OBJECT_DEFINE(beDataObjIntList)
private:
    static igMetaField *k_data;
public:
    igIntList *getData() const { return _data; }
    void setData(igIntList *data) { _data = data; }
};
}
}

#endif
