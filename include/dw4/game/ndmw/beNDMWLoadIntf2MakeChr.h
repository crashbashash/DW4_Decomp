#ifndef DW4_GAME_NDMW_BENDMWLOADINTF2MAKECHR_H
#define DW4_GAME_NDMW_BENDMWLOADINTF2MAKECHR_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Screen: choose the Digimon to begin with. The fields for a name are not used. 60 bytes. */
class beNDMWLoadIntf2MakeChr : public beBaseInfoData {
public:
    char _degiName[32];                            /* +16 */
    int _chaSelDegi;                               /* +48 */
    int _nameCur;                                  /* +52 */
    int _mojiSelPoint;                             /* +56 */
    IG_OBJECT_DEFINE(beNDMWLoadIntf2MakeChr)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_chaSelDegi;
    static igMetaField *k_degiName;
    static igMetaField *k_nameCur;
    static igMetaField *k_mojiSelPoint;
};
}
}

#endif
