#ifndef DW4_GAME_BEMATCTRL_H
#define DW4_GAME_BEMATCTRL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

class igVec3f;

namespace Gap {
namespace Bec {
/* Watches the areas of a stage and runs an area's script when a player steps in or out. Gates, switches and exits
 * are made this way. 68 bytes. */
class beMatCtrl : public beBaseInfoManager {
public:
    enum Message { SHOWMAT, HIDEMAT, SHOW_LUACALL, HIDE_LUACALL, PAUSE, RESTART };
    bool _wkPlExist[4];                            /* +32 */
    beLua *_lua;                                   /* +36 */
    int _wkChkMat;                                 /* +40 */
    int _wkChkPl;                                  /* +44 */
    int _wkChgFlagNO;                              /* +48 */
    bool _wkChgFlag;                               /* +52 */
    char _pad53[3];
    igSmartPointer<igIntList> _wkMatOnList;        /* +56 */
    igSmartPointer<igIntList> _wkMatOldOnList;     /* +60 */
    bool _isLuaCallDisp;                           /* +64 */
    char _pad65[3];
    IG_OBJECT_DEFINE(beMatCtrl)
    static igMetaField *k_wkChkMat;
    static igMetaField *k_wkChkPl;
    static igMetaField *k_wkChgFlagNO;
    static igMetaField *k_wkChgFlag;
    static igMetaField *k_wkPlExist;
    static igMetaField *k_wkMatOnList;
    static igMetaField *k_wkMatOldOnList;
    static igMetaField *k_isLuaCallDisp;
    static igMetaField *k_lua;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
    bool isAllPlayer();
    bool isPlayer();
    bool isRideOffPlayer(int player);
    bool isRidePlayer(int player);
    int getPlayerMatStat(int player);
    int getPlayerNo();
    void markContacts(igIntList *masks, beMatCtrlSearchList *nodes, int player, const igVec3f &point, beMatCtrlDataList *materials);
    void setRun(bool run);
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
};
}
}

#endif
