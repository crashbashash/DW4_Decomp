#ifndef DW4_GAME_BEDATAOBJBOOL_H
#define DW4_GAME_BEDATAOBJBOOL_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A named truth value of a data list. 16 bytes. */
class beDataObjBool : public igNamedObject {
public:
    bool _data;                                    /* +12 */
    char _pad13[3];
    IG_OBJECT_DEFINE(beDataObjBool)
private:
    static igMetaField *k_data;
public:
    bool getData() const { return _data; }
    void setData(bool data) { _data = data; }
};
}
}

#endif
