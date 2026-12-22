#ifndef DW4_GAME_NDMW_BENDMWLOGOCTRLDATA_H
#define DW4_GAME_NDMW_BENDMWLOGOCTRLDATA_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* 32 bytes */
class beNDMWLogoCtrlData : public beBaseInfoData {
public:
    int _st0;                                      /* +16 */
    int _st1;                                      /* +20 */
    int _st2;                                      /* +24 */
    int _st3;                                      /* +28 */
    IG_OBJECT_DEFINE(beNDMWLogoCtrlData)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_st0;
    static igMetaField *k_st1;
    static igMetaField *k_st2;
    static igMetaField *k_st3;
};
}
}

#endif
