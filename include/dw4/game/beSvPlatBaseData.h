#ifndef DW4_GAME_BESVPLATBASEDATA_H
#define DW4_GAME_BESVPLATBASEDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beSvSlotDataList.h"

namespace Gap {
namespace Bec {
/* What a save needs on one kind of console: its size and its card slots. 24 bytes. */
class beSvPlatBaseData : public igObject {
public:
    int _connectMax;                               /* +8 */
    igSmartPointer<beSvSlotDataList> _slotList;    /* +12 */
    unsigned int _dataSize;                        /* +16 */
    unsigned int _memNeed;                         /* +20 */
    IG_OBJECT_DEFINE(beSvPlatBaseData)
private:
    static igMetaField *k_connectMax;
public:
    static igMetaField *k_slotList;
    static igMetaField *k_dataSize;
    static igMetaField *k_memNeed;
};
}
}

#endif
