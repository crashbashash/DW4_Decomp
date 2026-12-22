#ifndef DW4_GAME_BEDATAOBJINT_H
#define DW4_GAME_BEDATAOBJINT_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A named whole number of a data list, such as a player's HP. 16 bytes. */
class beDataObjInt : public igNamedObject {
public:
    int _data;                                     /* +12 */
    IG_OBJECT_DEFINE(beDataObjInt)
private:
    static igMetaField *k_data;
public:
    int getData() const { return _data; }
    void setData(int data) { _data = data; }
};
}
}

#endif
