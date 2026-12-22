#ifndef DW4_GAME_NDMW_BENDMWLOADINTF2_H
#define DW4_GAME_NDMW_BENDMWLOADINTF2_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/bePadManager.h"

namespace Gap {
namespace Bec {
/* The load screens of all players: builds a set for each player and runs it. 48 bytes. */
class beNDMWLoadIntf2 : public beBaseInfoManager {
public:
    enum Message { GENERATE, LINKCOMMON, ISENTRY, ISRDY, ONCTRL, OFFCTRL, SETSELECT_DATA, SETDIFFICULTMAX };
    beSystem *_system_;                            /* +32 */
    igSmartPointer<bePadManager> _padManager;      /* +36 */
    int _kindHard;                                 /* +40 */
    int _difficultMax;                             /* +44 */
    IG_OBJECT_DEFINE(beNDMWLoadIntf2)
    static igMetaField *k_padManager;
    static igMetaField *k_system;
    static igMetaField *k_kindHard;
    static igMetaField *k_difficultMax;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
};
}
}

struct ObjectRefTarget;

extern "C" {
int beNDMWLoadIntf2_igObjectList_Get(igDataList *list, int index);
void beNDMWLoadIntf2_igObject_Release(igObject *object);
void beNDMWLoadIntf2_igObject_Retain(ObjectRefTarget *object);
}

#endif
