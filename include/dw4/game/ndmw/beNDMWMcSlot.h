#ifndef DW4_GAME_NDMW_BENDMWMCSLOT_H
#define DW4_GAME_NDMW_BENDMWMCSLOT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A memory card slot as the screens see it: a card, a save on it, and room. 24 bytes. */
class beNDMWMcSlot : public igObject {
public:
    bool _isConnect;                               /* +8 */
    bool _isFile;                                  /* +9 */
    char _pad10[2];
    int _totalSize;                                /* +12 */
    int _freeSize;                                 /* +16 */
    bool _isFormat;                                /* +20 */
    char _pad21[3];
    IG_ABSTRACT_OBJECT_DEFINE(beNDMWMcSlot)
    static igMetaField *k_isConnect;
    static igMetaField *k_isFile;
    static igMetaField *k_totalSize;
    static igMetaField *k_freeSize;
    static igMetaField *k_isFormat;
};
}
}

#endif
