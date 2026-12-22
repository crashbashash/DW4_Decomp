#ifndef DW4_GAME_BESVSLOTXBOX_H
#define DW4_GAME_BESVSLOTXBOX_H

#include "dw4/game/beSvSlotData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* 56 bytes */
class beSvSlotXbox : public beSvSlotData {
public:
    igStringRef _name;                             /* +24 */
    char _pad28[4];
    unsigned long long _totalBytes;                /* +32 */
    unsigned long long _freeBytes;                 /* +40 */
    unsigned long long _useBytes;                  /* +48 */
    IG_OBJECT_DEFINE(beSvSlotXbox)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_totalBytes;
    static igMetaField *k_freeBytes;
    static igMetaField *k_useBytes;
};
}
}

#endif
