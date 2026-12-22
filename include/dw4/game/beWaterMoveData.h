#ifndef DW4_GAME_BEWATERMOVEDATA_H
#define DW4_GAME_BEWATERMOVEDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3fList.h"

namespace Gap {
namespace Bec {
/* One splash on the water: when, how strong and where. 24 bytes. */
class beWaterMoveData : public igObject {
public:
    long long _time;                               /* +8 */
    float _power;                                  /* +16 */
    igSmartPointer<igVec3fList> _posList;          /* +20 */
    IG_OBJECT_DEFINE(beWaterMoveData)
private:
    static igMetaField *k_time;
public:
    static igMetaField *k_power;
    static igMetaField *k_posList;
};
}
}

#endif
