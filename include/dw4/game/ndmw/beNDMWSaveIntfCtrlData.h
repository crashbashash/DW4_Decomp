#ifndef DW4_GAME_NDMW_BENDMWSAVEINTFCTRLDATA_H
#define DW4_GAME_NDMW_BENDMWSAVEINTFCTRLDATA_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Where a player stands in the save screens. 52 bytes. */
class beNDMWSaveIntfCtrlData : public beBaseInfoData {
public:
    bool _isRun;                                   /* +16 */
    bool _isRdy;                                   /* +17 */
    bool _isEntry;                                 /* +18 */
    bool _isCtrl;                                  /* +19 */
    bool _isCansel;                                /* +20 */
    bool _isMesWin;                                /* +21 */
    bool _isSystem;                                /* +22 */
    bool _isOneSave;                               /* +23 */
    int _newLoadSel;                               /* +24 */
    bool _isCharMake;                              /* +28 */
    char _pad29[3];
    int _oldPadData;                               /* +32 */
    int _st0;                                      /* +36 */
    int _st1;                                      /* +40 */
    int _st2;                                      /* +44 */
    int _st3;                                      /* +48 */
    IG_OBJECT_DEFINE(beNDMWSaveIntfCtrlData)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_isRun;
    static igMetaField *k_isRdy;
    static igMetaField *k_isEntry;
    static igMetaField *k_isCtrl;
    static igMetaField *k_isCansel;
    static igMetaField *k_isMesWin;
    static igMetaField *k_isSystem;
    static igMetaField *k_isOneSave;
    static igMetaField *k_newLoadSel;
    static igMetaField *k_isCharMake;
    static igMetaField *k_oldPadData;
    static igMetaField *k_st0;
    static igMetaField *k_st1;
    static igMetaField *k_st2;
    static igMetaField *k_st3;
};
}
}

#endif
