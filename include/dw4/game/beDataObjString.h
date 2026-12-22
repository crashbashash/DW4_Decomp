#ifndef DW4_GAME_BEDATAOBJSTRING_H
#define DW4_GAME_BEDATAOBJSTRING_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* A named text of a data list. 16 bytes. */
class beDataObjString : public igNamedObject {
public:
    igStringRef _data;                             /* +12 */
    IG_OBJECT_DEFINE(beDataObjString)
private:
    static igMetaField *k_data;
public:
    const char *getData() const { return _data; }
    void setData(const char *data) { _data = data; }
};
}
}

#endif
