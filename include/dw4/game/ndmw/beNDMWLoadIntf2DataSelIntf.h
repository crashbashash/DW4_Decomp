#ifndef DW4_GAME_NDMW_BENDMWLOADINTF2DATASELINTF_H
#define DW4_GAME_NDMW_BENDMWLOADINTF2DATASELINTF_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Screen: choose one of the four save areas of a card. 92 bytes. */
class beNDMWLoadIntf2DataSelIntf : public beBaseInfoData {
public:
    int _mcSelPoint;                               /* +16 */
    int _svDataSelPoint;                           /* +20 */
    bePadManager *_padManager;                     /* +24 */
    beNDMWLoadIntf2ComMdlCtrl *_comMdlCtrl;        /* +28 */
    beNDMWLoadIntf2TextOrder *_textOrder;          /* +32 */
    beNDMWLoadCtrl2CommonIntf *_commonIntf;        /* +36 */
    beNDMWLoadIntf2MesWin *_mesWin;                /* +40 */
    beNDMWLoadIntf2DegiStateCtrl *_statDisp;       /* +44 */
    bool _isSaveArea;                              /* +48 */
    bool _isUpStatWin;                             /* +49 */
    bool _isDownStatWin;                           /* +50 */
    bool _isSlotWin;                               /* +51 */
    bool _isSelCur;                                /* +52 */
    char _pad53[3];
    int _kind;                                     /* +56 */
    int _plNo;                                     /* +60 */
    int _mesKind;                                  /* +64 */
    int _result;                                   /* +68 */
    bool _isEnd;                                   /* +72 */
    bool _isCancel;                                /* +73 */
    char _pad74[2];
    int _st0;                                      /* +76 */
    int _st1;                                      /* +80 */
    int _st2;                                      /* +84 */
    int _st3;                                      /* +88 */
    IG_OBJECT_DEFINE(beNDMWLoadIntf2DataSelIntf)
    inline int getSvDataSelPoint() const { return _svDataSelPoint; }
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_mcSelPoint;
    static igMetaField *k_svDataSelPoint;
    static igMetaField *k_padManager;
    static igMetaField *k_comMdlCtrl;
    static igMetaField *k_textOrder;
    static igMetaField *k_commonIntf;
    static igMetaField *k_mesWin;
    static igMetaField *k_statDisp;
    static igMetaField *k_isSaveArea;
    static igMetaField *k_isUpStatWin;
    static igMetaField *k_isDownStatWin;
    static igMetaField *k_isSlotWin;
    static igMetaField *k_isSelCur;
    static igMetaField *k_kind;
    static igMetaField *k_plNo;
    static igMetaField *k_mesKind;
    static igMetaField *k_result;
    static igMetaField *k_isEnd;
    static igMetaField *k_isCancel;
    static igMetaField *k_st0;
    static igMetaField *k_st1;
    static igMetaField *k_st2;
    static igMetaField *k_st3;
    void init(int player, int kind);
    void clearStatesFrom(int level);
    bool openSaveArea(int level);
    bool updateSelection(int level);
    bool closeAll(int level);
    bool showSelectedStatus(int level);
    bool restoreSaveArea(int level);
    bool closeStatusWindows(int level);
    bool openSlotSaveArea(int level);
    bool openAreaCursor(int level);
    bool closeSaveArea(int level);
    bool showAccessPlayers(int level);
};
}
}

#endif
