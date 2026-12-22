#ifndef DW4_GAME_BESVSLOTDATA_H
#define DW4_GAME_BESVSLOTDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* One card slot: whether a card is in it and is formatted, and how much of it is free and used. 24 bytes. */
class beSvSlotData : public igObject {
public:
    bool _isConnect;                               /* +8 */
    bool _isFormat;                                /* +9 */
    char _pad10[2];
    int _freeSize;                                 /* +12 */
    int _useSize;                                  /* +16 */
    int _totalSize;                                /* +20 */
    IG_OBJECT_DEFINE(beSvSlotData)
private:
    static igMetaField *k_isConnect;
public:
    static igMetaField *k_isFormat;
    static igMetaField *k_freeSize;
    static igMetaField *k_useSize;
    static igMetaField *k_totalSize;
};
}
}

#endif
