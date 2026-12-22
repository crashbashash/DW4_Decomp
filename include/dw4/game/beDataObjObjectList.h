#ifndef DW4_GAME_BEDATAOBJOBJECTLIST_H
#define DW4_GAME_BEDATAOBJOBJECTLIST_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* A named folder of a data list, such as the devices a player carries. 16 bytes. */
class beDataObjObjectList : public igNamedObject {
public:
    igSmartPointer<igObjectList> _data;            /* +12 */
    IG_OBJECT_DEFINE(beDataObjObjectList)
private:
    static igMetaField *k_data;
public:
    igObjectList *getData() const { return _data; }
};
}
}

#endif
