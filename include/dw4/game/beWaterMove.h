#ifndef DW4_GAME_BEWATERMOVE_H
#define DW4_GAME_BEWATERMOVE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beWaterMoveDataList.h"

namespace Gap {
namespace Bec {
/* Splashes that come by themselves, at set times over and over. 40 bytes. */
class beWaterMove : public igObject {
public:
    long long _baseTime;                           /* +8 */
    long long _elapseTime;                         /* +16 */
    long long _maxTime;                            /* +24 */
    int _targetData;                               /* +32 */
    igSmartPointer<beWaterMoveDataList> _dataList; /* +36 */
    IG_OBJECT_DEFINE(beWaterMove)
private:
    static igMetaField *k_baseTime;
public:
    static igMetaField *k_elapseTime;
    static igMetaField *k_maxTime;
    static igMetaField *k_targetData;
    static igMetaField *k_dataList;
};
}
}

#endif
