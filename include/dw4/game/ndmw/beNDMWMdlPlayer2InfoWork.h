#ifndef DW4_GAME_NDMW_BENDMWMDLPLAYER2INFOWORK_H
#define DW4_GAME_NDMW_BENDMWMDLPLAYER2INFOWORK_H

#include "dw4/game/beModelCtrlInfoWork.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* One backup chip: whether it is switched on, and the BIT and EXP it keeps for its player. 252 bytes. */
class beNDMWMdlPlayer2InfoWork : public beModelCtrlInfoWork {
public:
    bool _isPowerOn;                               /* +236 */
    char _pad237[3];
    int _timerCount;                               /* +240 */
    int _bit;                                      /* +244 */
    int _exp;                                      /* +248 */
    IG_OBJECT_DEFINE(beNDMWMdlPlayer2InfoWork)
    static igMetaField *k_isPowerOn;
    static igMetaField *k_timerCount;
    static igMetaField *k_bit;
    static igMetaField *k_exp;
};
}
}

#endif
