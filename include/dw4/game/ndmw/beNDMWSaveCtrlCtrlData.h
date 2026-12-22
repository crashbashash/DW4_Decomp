#ifndef DW4_GAME_NDMW_BENDMWSAVECTRLCTRLDATA_H
#define DW4_GAME_NDMW_BENDMWSAVECTRLCTRLDATA_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* 44 bytes */
class beNDMWSaveCtrlCtrlData : public beBaseInfoData {
public:
    int _order;                                    /* +16 */
    int _tgPlayer;                                 /* +20 */
    bool _isSelect;                                /* +24 */
    char _pad25[3];
    int _st0;                                      /* +28 */
    int _st1;                                      /* +32 */
    int _st2;                                      /* +36 */
    int _st3;                                      /* +40 */
    IG_OBJECT_DEFINE(beNDMWSaveCtrlCtrlData)
    inline int getSt1() const { return _st1; }
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_order;
    static igMetaField *k_tgPlayer;
    static igMetaField *k_isSelect;
    static igMetaField *k_st0;
    static igMetaField *k_st1;
    static igMetaField *k_st2;
    static igMetaField *k_st3;
};
}
}

#endif
