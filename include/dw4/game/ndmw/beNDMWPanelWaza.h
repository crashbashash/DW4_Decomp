#ifndef DW4_GAME_NDMW_BENDMWPANELWAZA_H
#define DW4_GAME_NDMW_BENDMWPANELWAZA_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Runs the players' quick lists: techniques, disks and state. 36 bytes. */
class beNDMWPanelWaza : public beBaseInfoManager {
public:
    enum Message { GENERATEITEM, GENERATEWAZA, GENERATESTAT, GENEEMGHEAL, ISCHECK, REMOVE, NOGATEDISK, NOHEALING, NOPARAUP, NOCURELING, ISRUN };
    bePadManager *_padManager;                     /* +32 */
    IG_OBJECT_DEFINE(beNDMWPanelWaza)
    static igMetaField *k_padManager;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
private:
    bool findEmergencyHealDisk(beNDMWPanelWazaInfoRam *ram);
public:
    bool findEmergencyHealWaza(beNDMWPanelWazaInfoRam *ram);
    void openPanel(beNDMWPanelWazaInfoRam *ram, int page, igObject *player);
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
};
}
}

#endif
