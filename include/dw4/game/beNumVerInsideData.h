#ifndef DW4_GAME_BENUMVERINSIDEDATA_H
#define DW4_GAME_BENUMVERINSIDEDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* 16 bytes */
class beNumVerInsideData : public igObject {
public:
    int _index;                                    /* +8 */
    int _kind;                                     /* +12 */
    IG_OBJECT_DEFINE(beNumVerInsideData)
private:
    static igMetaField *k_index;
public:
    static igMetaField *k_kind;
};
}
}

#endif
