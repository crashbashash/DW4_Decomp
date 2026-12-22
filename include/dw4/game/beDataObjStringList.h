#ifndef DW4_GAME_BEDATAOBJSTRINGLIST_H
#define DW4_GAME_BEDATAOBJSTRINGLIST_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRefList.h"

namespace Gap {
namespace Bec {
/* A named row of texts of a data list. 16 bytes. */
class beDataObjStringList : public igNamedObject {
public:
    igSmartPointer<igStringRefList> _data;         /* +12 */
    IG_OBJECT_DEFINE(beDataObjStringList)
private:
    static igMetaField *k_data;
public:
    igStringRefList *getData() const { return _data; }
};
}
}

#endif
