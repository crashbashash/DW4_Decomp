#ifndef DW4_GAME_NDMW_BENDMWSTATUSMAINSLOT_H
#define DW4_GAME_NDMW_BENDMWSTATUSMAINSLOT_H

#include "dw4/game/ndmw/beNDMWStatusCtrlBaseEquip.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Equipment panel for the blue armour and the ability chips in it. 124 bytes. */
class beNDMWStatusMainSlot : public beNDMWStatusCtrlBaseEquip {
public:
    IG_OBJECT_DEFINE(beNDMWStatusMainSlot)
    virtual void refreshPocket();
    virtual void presentPanel(int open);
    virtual void refreshSlotList();
    virtual void onSlotDecided();
    virtual void showSlotDescription();
    virtual void openSlotMenu();
    virtual void onSlotMenuDecided();
    virtual void openDeviceFolder();
    virtual bool canEquip(int index);
    virtual void equipSelected();
    virtual void previewSlotDevice(int index);
    virtual void openPocketList();
    virtual void showPocketDescription();
    virtual void openPocketMenu();
    virtual void openPocketFolder();
    virtual void equipPocket();
    virtual void clearPocket();
    virtual void previewPocketDevice(int index);
};
}
}

#endif
