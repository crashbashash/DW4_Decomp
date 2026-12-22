#ifndef DW4_GAME_NDMW_BENDMWTITLE2CTRLDATA_H
#define DW4_GAME_NDMW_BENDMWTITLE2CTRLDATA_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* 48 bytes */
class beNDMWTitle2CtrlData : public beBaseInfoData {
public:
    bool _isRun;                                   /* +16 */
    char _pad17[3];
    int _logoCount;                                /* +20 */
    int _gameMenuCnt;                              /* +24 */
    int _gameMenuNext;                             /* +28 */
    int _st0;                                      /* +32 */
    int _st1;                                      /* +36 */
    int _st2;                                      /* +40 */
    int _st3;                                      /* +44 */
    IG_OBJECT_DEFINE(beNDMWTitle2CtrlData)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_isRun;
    static igMetaField *k_logoCount;
    static igMetaField *k_gameMenuCnt;
    static igMetaField *k_gameMenuNext;
    static igMetaField *k_st0;
    static igMetaField *k_st1;
    static igMetaField *k_st2;
    static igMetaField *k_st3;
    int getSt1() const { return _st1; }
    int getSt2() const { return _st2; }
};
}
}

#endif
