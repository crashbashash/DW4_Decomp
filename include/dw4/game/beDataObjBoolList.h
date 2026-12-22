#ifndef DW4_GAME_BEDATAOBJBOOLLIST_H
#define DW4_GAME_BEDATAOBJBOOLLIST_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* A named row of truth values, such as the story's flags. 16 bytes. */
class beDataObjBoolList : public igNamedObject {
public:
    igSmartPointer<igBoolList> _data;              /* +12 */
    IG_OBJECT_DEFINE(beDataObjBoolList)
private:
    static igMetaField *k_data;
public:
    igBoolList *getData() const { return _data; }
    void setData(igBoolList *data) { _data = data; }
};
}
}

#endif
