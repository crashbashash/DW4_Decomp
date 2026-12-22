#ifndef DW4_GAME_NDMW_BENDMWSTATUSCTRLBASEEQUIP_H
#define DW4_GAME_NDMW_BENDMWSTATUSCTRLBASEEQUIP_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/ndmw/beNDMWItemBaseList.h"

namespace Gap {
namespace Bec {
/* The base of the three equipment panels: puts on, swaps and takes off devices and chips, and shows beforehand how
 * the values would change. 124 bytes. */
class beNDMWStatusCtrlBaseEquip : public beNDMWWindowCtrl {
public:
    int _kindListPos;                              /* +84 */
    int _kindListMax;                              /* +88 */
    int _pocketPos;                                /* +92 */
    igSmartPointer<beDataObjList> _playerList;     /* +96 */
    igSmartPointer<beNDMWItemBaseList> _powerSocket; /* +100 */
    igSmartPointer<beNDMWItemBaseList> _mainSlot;  /* +104 */
    igSmartPointer<beNDMWItemBaseList> _subSlot;   /* +108 */
    igSmartPointer<beNDMWItemBaseList> _wpuPocket; /* +112 */
    igSmartPointer<beNDMWItemBaseList> _apuPocket; /* +116 */
    igSmartPointer<beNDMWItemBaseList> _deviceFolder; /* +120 */
    IG_ABSTRACT_OBJECT_DEFINE(beNDMWStatusCtrlBaseEquip)
private:
    static igMetaField *k_kindListPos;
public:
    static igMetaField *k_kindListMax;
    static igMetaField *k_pocketPos;
    static igMetaField *k_playerList;
    static igMetaField *k_powerSocket;
    static igMetaField *k_mainSlot;
    static igMetaField *k_subSlot;
    static igMetaField *k_wpuPocket;
    static igMetaField *k_apuPocket;
    static igMetaField *k_deviceFolder;
    virtual void update();
    virtual void refreshPocket() = 0;
    virtual void presentPanel(int open) = 0;
    virtual void refreshSlotList() = 0;
    virtual void onSlotDecided() = 0;
    virtual void showSlotDescription() = 0;
    virtual void openSlotMenu() = 0;
    virtual void onSlotMenuDecided() = 0;
    virtual void openDeviceFolder() = 0;
    virtual bool canEquip(int index) = 0;
    virtual void equipSelected() = 0;
    virtual void previewSlotDevice(int index) = 0;
    virtual void openPocketList() = 0;
    virtual void showPocketDescription() = 0;
    virtual void openPocketMenu() = 0;
    virtual void openPocketFolder() = 0;
    virtual void equipPocket() = 0;
    virtual void clearPocket() = 0;
    virtual void previewPocketDevice(int index) = 0;
    void previewSocketSwap();
    void showKindCursor(int kind);
    void queuePanelText();
    void assignEquipment(beNDMWItemBaseList *slotList, int slot, int equipIdx);
    void previewEquipment(beNDMWItemBaseList *slotList, int slot, int index);
};
}
}

#endif
