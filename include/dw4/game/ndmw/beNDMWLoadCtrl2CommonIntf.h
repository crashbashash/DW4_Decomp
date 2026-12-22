#ifndef DW4_GAME_NDMW_BENDMWLOADCTRL2COMMONINTF_H
#define DW4_GAME_NDMW_BENDMWLOADCTRL2COMMONINTF_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWDegiDataList.h"
#include "dw4/game/ndmw/beNDMWLoadSavePlWorkList.h"
#include "dw4/game/ndmw/beNDMWLoadSlotPlayerList.h"
#include "dw4/game/ndmw/beNDMWMcUtilCtrl.h"

namespace Gap {
namespace Bec {
/* What the players share on the load screens: whose turn it is on the memory card, what was read from it, and the
 * kind of console. 72 bytes. */
class beNDMWLoadCtrl2CommonIntf : public beBaseInfoData {
public:
    beMessenger *_messenger;                       /* +16 */
    beSystem *_system;                             /* +20 */
    beBaseInfoRam *_inforam;                       /* +24 */
    igInsightCore *_insight;                       /* +28 */
    igSmartPointer<beNDMWLoadSlotPlayerList> _slotSaveData; /* +32 */
    igSmartPointer<beNDMWDegiDataList> _gameUseData; /* +36 */
    igSmartPointer<beNDMWLoadSavePlWorkList> _flagWork; /* +40 */
    int _nextStat;                                 /* +44 */
    int _intfStat;                                 /* +48 */
    igSmartPointer<beNDMWMcUtilCtrl> _mcUtilCtrl;  /* +52 */
    int _kindHard;                                 /* +56 */
    int _difficultMode;                            /* +60 */
    bool _isTitle;                                 /* +64 */
    char _pad65[3];
    int _utilUsePlNo;                              /* +68 */
    IG_OBJECT_DEFINE(beNDMWLoadCtrl2CommonIntf)
    inline beNDMWLoadSlotPlayerList *getSlotSaveData() const { return _slotSaveData; }
    inline beNDMWDegiDataList *getGameUseData() const { return _gameUseData; }
    inline beNDMWLoadSavePlWorkList *getFlagWork() const { return _flagWork; }
    inline beNDMWMcUtilCtrl *getMcUtilCtrl() const { return _mcUtilCtrl; }
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_messenger;
    static igMetaField *k_system;
    static igMetaField *k_inforam;
    static igMetaField *k_insight;
    static igMetaField *k_slotSaveData;
    static igMetaField *k_gameUseData;
    static igMetaField *k_flagWork;
    static igMetaField *k_nextStat;
    static igMetaField *k_intfStat;
    static igMetaField *k_mcUtilCtrl;
    static igMetaField *k_kindHard;
    static igMetaField *k_difficultMode;
    static igMetaField *k_isTitle;
    static igMetaField *k_utilUsePlNo;
    inline virtual void userRelease() {
        if (_gameUseData->getCount() > 0) {
            _gameUseData->removeAll();
        }
        if (_flagWork->getCount() > 0) {
            _flagWork->removeAll();
        }
        igObject::userRelease();
    }
    void updateCutConnect();
    int stepNoticeQuestion(int player, beNDMWLoadIntf2MesWin *mesWin, int promptNo, int questionNo, int cursor, int depth);
    int stepCheckMemoryCard(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int depth);
    int stepCreateSaveFile(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int depth);
    int stepReadMedia(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int depth);
    int stepWriteSaveData(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int saveIndex, int depth);
    int stepFormatMemoryCard(int player, beNDMWLoadIntf2MesWin *mesWin, int slot, int depth);
    void giveCtrlTo(int player);
    void startUtilFor(int player, int state);
    void removeAccessPlayer(int player);
};
}
}

#endif
