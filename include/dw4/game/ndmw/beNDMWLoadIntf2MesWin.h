#ifndef DW4_GAME_NDMW_BENDMWLOADINTF2MESWIN_H
#define DW4_GAME_NDMW_BENDMWLOADINTF2MESWIN_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The message window of a player's load screens. 64 bytes. */
class beNDMWLoadIntf2MesWin : public beBaseInfoData {
public:
    beMessenger *_messenger;                       /* +16 */
    bePadManager *_padManager;                     /* +20 */
    beNDMWLoadIntf2TextOrder *_textOrder;          /* +24 */
    bool _isWinOpen;                               /* +28 */
    bool _isWinClose;                              /* +29 */
    bool _isSelect;                                /* +30 */
    bool _isSystemMes;                             /* +31 */
    bool _isMesErase;                              /* +32 */
    bool _isMesCom;                                /* +33 */
    bool _isCtrl;                                  /* +34 */
    bool _isDisp;                                  /* +35 */
    int _kindCtrl;                                 /* +36 */
    int _statCtrl;                                 /* +40 */
    int _ramNo;                                    /* +44 */
    int _curPoint;                                 /* +48 */
    int _mesNo;                                    /* +52 */
    int _sysMesNo;                                 /* +56 */
    int _sysStat;                                  /* +60 */
    IG_OBJECT_DEFINE(beNDMWLoadIntf2MesWin)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_messenger;
    static igMetaField *k_padManager;
    static igMetaField *k_textOrder;
    static igMetaField *k_isWinOpen;
    static igMetaField *k_isWinClose;
    static igMetaField *k_isSelect;
    static igMetaField *k_isSystemMes;
    static igMetaField *k_isMesErase;
    static igMetaField *k_isMesCom;
    static igMetaField *k_isCtrl;
    static igMetaField *k_isDisp;
    static igMetaField *k_kindCtrl;
    static igMetaField *k_statCtrl;
    static igMetaField *k_ramNo;
    static igMetaField *k_curPoint;
    static igMetaField *k_mesNo;
    static igMetaField *k_sysMesNo;
    static igMetaField *k_sysStat;
    void update();
    bool isSequencePlaying(int player, const char *target, const char *sequence);
    void requestOpen();
    void requestClose();
    void requestMessage(int messageNo);
    void requestQuestion(int messageNo, int cursor);
    void requestPrompt(int messageNo);
    void cancel();
    bool getIsCtrl();
    int getCurPoint();
    void requestMesErase();
    void requestSystemMessage(int messageNo);
    void endSystemMessage();
};
}
}

#endif
