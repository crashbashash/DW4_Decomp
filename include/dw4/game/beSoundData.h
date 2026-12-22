#ifndef DW4_GAME_BESOUNDDATA_H
#define DW4_GAME_BESOUNDDATA_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* One sound, by name: its file, its kind, how loud it is and how important. 32 bytes. */
class beSoundData : public beBaseInfoData {
public:
    short _type;                                   /* +16 */
    short _fnameIdx;                               /* +18 */
    int _memoryIdx;                                /* +20 */
    short _channel;                                /* +24 */
    short _volume;                                 /* +26 */
    short _priority;                               /* +28 */
    char _pad30[2];
    IG_OBJECT_DEFINE(beSoundData)
private:
    static igMetaField *k_type;
public:
    static igMetaField *k_fnameIdx;
    static igMetaField *k_memoryIdx;
    static igMetaField *k_channel;
    static igMetaField *k_volume;
    static igMetaField *k_priority;
};
}
}

#endif
