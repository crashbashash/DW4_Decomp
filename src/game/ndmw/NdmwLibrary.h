#ifndef DW4_NDMW_LIBRARY_H
#define DW4_NDMW_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/game/ndmw/beLoadIntf2ComMdlData.h"
#include "dw4/game/ndmw/beNDMWDegiData.h"
#include "dw4/game/ndmw/beNDMWGameRam.h"
#include "dw4/game/ndmw/beNDMWGameRamInfo.h"
#include "dw4/game/ndmw/beNDMWGameRamInfoRam.h"
#include "dw4/game/ndmw/beNDMWItemAbilityChip.h"
#include "dw4/game/ndmw/beNDMWItemBaseList.h"
#include "dw4/game/ndmw/beNDMWItemBlueArmor.h"
#include "dw4/game/ndmw/beNDMWItemDisk.h"
#include "dw4/game/ndmw/beNDMWItemImportant.h"
#include "dw4/game/ndmw/beNDMWItemInstant.h"
#include "dw4/game/ndmw/beNDMWItemWaza.h"
#include "dw4/game/ndmw/beNDMWItemWeapon.h"
#include "dw4/game/ndmw/beNDMWItemYellowArmor.h"
#include "dw4/game/ndmw/beNDMWListCtrl.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2CommonIntf.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2CtrlData.h"
#include "dw4/game/ndmw/beNDMWLoadCtrl2Info.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2ComMdlCtrl.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2CtrlData.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2DataSelIntf.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2DegiState.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2DegiStateCtrl.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2Diffselect.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2Info.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2MakeChr.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2MesWin.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2NameSel.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2SelSlot.h"
#include "dw4/game/ndmw/beNDMWLoadIntf2TextOrder.h"
#include "dw4/game/ndmw/beNDMWLoadSavePlWork.h"
#include "dw4/game/ndmw/beNDMWLoadSlotPlayer.h"
#include "dw4/game/ndmw/beNDMWLogo.h"
#include "dw4/game/ndmw/beNDMWLogoCtrlData.h"
#include "dw4/game/ndmw/beNDMWLogoInfo.h"
#include "dw4/game/ndmw/beNDMWMcUtilCtrl.h"
#include "dw4/game/ndmw/beNDMWMdlEBullet.h"
#include "dw4/game/ndmw/beNDMWMdlEffect.h"
#include "dw4/game/ndmw/beNDMWMdlEnemy.h"
#include "dw4/game/ndmw/beNDMWMdlEnemyInfoWork.h"
#include "dw4/game/ndmw/beNDMWMdlItem.h"
#include "dw4/game/ndmw/beNDMWMdlItemInfoWork.h"
#include "dw4/game/ndmw/beNDMWMdlMapBase.h"
#include "dw4/game/ndmw/beNDMWMdlMapCursor.h"
#include "dw4/game/ndmw/beNDMWMdlObject.h"
#include "dw4/game/ndmw/beNDMWMdlPBullet.h"
#include "dw4/game/ndmw/beNDMWMdlPEBase.h"
#include "dw4/game/ndmw/beNDMWMdlPEBaseInfoWork.h"
#include "dw4/game/ndmw/beNDMWMdlPlayer.h"
#include "dw4/game/ndmw/beNDMWMdlPlayer2.h"
#include "dw4/game/ndmw/beNDMWMdlPlayer2InfoWork.h"
#include "dw4/game/ndmw/beNDMWMdlPlayerInfoWork.h"
#include "dw4/game/ndmw/beNDMWPanelObject.h"
#include "dw4/game/ndmw/beNDMWPanelObjectItem.h"
#include "dw4/game/ndmw/beNDMWPanelObjectStat.h"
#include "dw4/game/ndmw/beNDMWPanelObjectWaza.h"
#include "dw4/game/ndmw/beNDMWPanelWaza.h"
#include "dw4/game/ndmw/beNDMWPanelWazaInfo.h"
#include "dw4/game/ndmw/beNDMWPanelWazaInfoWork.h"
#include "dw4/game/ndmw/beNDMWSaveCtrl.h"
#include "dw4/game/ndmw/beNDMWSaveCtrlCtrlData.h"
#include "dw4/game/ndmw/beNDMWSaveCtrlInfo.h"
#include "dw4/game/ndmw/beNDMWSaveIntf.h"
#include "dw4/game/ndmw/beNDMWSaveIntfCtrlData.h"
#include "dw4/game/ndmw/beNDMWSaveIntfInfo.h"
#include "dw4/game/ndmw/beNDMWShinkaObject.h"
#include "dw4/game/ndmw/beNDMWShopCtrl00.h"
#include "dw4/game/ndmw/beNDMWShopCtrl10.h"
#include "dw4/game/ndmw/beNDMWShopCtrl30.h"
#include "dw4/game/ndmw/beNDMWShopCtrl40.h"
#include "dw4/game/ndmw/beNDMWShopCtrl50.h"
#include "dw4/game/ndmw/beNDMWShopCtrlA0.h"
#include "dw4/game/ndmw/beNDMWShopCtrlA1.h"
#include "dw4/game/ndmw/beNDMWShopCtrlA2.h"
#include "dw4/game/ndmw/beNDMWShopCtrlDeviceSell.h"
#include "dw4/game/ndmw/beNDMWShopCtrlDigilabo.h"
#include "dw4/game/ndmw/beNDMWShopCtrlDiskSell.h"
#include "dw4/game/ndmw/beNDMWShopCtrlEditBit.h"
#include "dw4/game/ndmw/beNDMWShopCtrlEvolve.h"
#include "dw4/game/ndmw/beNDMWShopCtrlSales.h"
#include "dw4/game/ndmw/beNDMWShopCtrlSell.h"
#include "dw4/game/ndmw/beNDMWShopCtrlXdataChip.h"
#include "dw4/game/ndmw/beNDMWShopDevice.h"
#include "dw4/game/ndmw/beNDMWShopJunk.h"
#include "dw4/game/ndmw/beNDMWShopSelect00.h"
#include "dw4/game/ndmw/beNDMWShopSelect01.h"
#include "dw4/game/ndmw/beNDMWShopSelect02.h"
#include "dw4/game/ndmw/beNDMWShopSelect03.h"
#include "dw4/game/ndmw/beNDMWShopSelect11.h"
#include "dw4/game/ndmw/beNDMWShopSelect34.h"
#include "dw4/game/ndmw/beNDMWShopSelect52.h"
#include "dw4/game/ndmw/beNDMWShopSelectA0.h"
#include "dw4/game/ndmw/beNDMWShopSelectB0.h"
#include "dw4/game/ndmw/beNDMWShopTitle00.h"
#include "dw4/game/ndmw/beNDMWShopTitle01.h"
#include "dw4/game/ndmw/beNDMWShopTitle03.h"
#include "dw4/game/ndmw/beNDMWStageCtl.h"
#include "dw4/game/ndmw/beNDMWStageCtlInfo.h"
#include "dw4/game/ndmw/beNDMWStatus.h"
#include "dw4/game/ndmw/beNDMWStatusCtrl00.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlBaseEquip.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlBit.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlD0.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlDisk.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlEquip.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlFlag.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlFolder.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlSendBit.h"
#include "dw4/game/ndmw/beNDMWStatusCtrlSkill.h"
#include "dw4/game/ndmw/beNDMWStatusInfo.h"
#include "dw4/game/ndmw/beNDMWStatusInfoWork.h"
#include "dw4/game/ndmw/beNDMWStatusMainSlot.h"
#include "dw4/game/ndmw/beNDMWStatusPowerSocket.h"
#include "dw4/game/ndmw/beNDMWStatusSelect00.h"
#include "dw4/game/ndmw/beNDMWStatusSelect01.h"
#include "dw4/game/ndmw/beNDMWStatusSelectE0.h"
#include "dw4/game/ndmw/beNDMWStatusSelectE1.h"
#include "dw4/game/ndmw/beNDMWStatusSubMenu.h"
#include "dw4/game/ndmw/beNDMWStatusSubSlot.h"
#include "dw4/game/ndmw/beNDMWStatusTitle00.h"
#include "dw4/game/ndmw/beNDMWStatusTitle01.h"
#include "dw4/game/ndmw/beNDMWStatusTitle02.h"
#include "dw4/game/ndmw/beNDMWStatusTitle03.h"
#include "dw4/game/ndmw/beNDMWStatusTitle04.h"
#include "dw4/game/ndmw/beNDMWTitle2.h"
#include "dw4/game/ndmw/beNDMWTitle2CtrlData.h"
#include "dw4/game/ndmw/beNDMWTitle2Info.h"
#include "dw4/game/ndmw/beNDMWTitle2Option.h"
#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/game/ndmw/beNDMWWindowList.h"
#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/game/ndmw/beNDMWWindowTitle.h"
#include "dw4/core/StringPool.h"
#include "dw4/game/beBaseInfo.h"
#include "dw4/game/beBaseInfoData.h"
#include "dw4/game/beBaseInfoManager.h"
#include "dw4/game/beBaseInfoRam.h"
#include "dw4/game/beDBManager.h"
#include "dw4/game/beDataBase.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beDataObjListList.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beModelCtrl.h"
#include "dw4/game/beModelCtrlInfoWork.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/beSystem.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igInfo.h"
#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igObjectDispatchView.h"
#include "dw4/core/igTDataList.h"
/* kept local: the metafield types' Create functions have no include/dw4 home; typed as FieldFactory. */
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igCharArrayMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igUnsignedShortArrayMetaField.h"
#include "dw4/core/igCharMetaField.h"

static inline int isValid(igMetaObject *m) { return (m->_validity & 4) != 0; }

extern "C" void NdmwLibrary_MarkRegistered(void);
/* igInsightPlugin, constructed out of line; its vtable pointer is where igObject keeps _vtable. */
struct InsightPluginView { virtual void firstSlot(); unsigned int refCount; InsightPluginView(); };
/* The object references of libNdmwRuntimePlugin, one class per referenced type. */
struct AfsSetupField { int *p; AfsSetupField() throw(); ~AfsSetupField(); };
struct StageCtlField { int *p; StageCtlField() throw(); ~StageCtlField(); };
struct PanelWazaField { int *p; PanelWazaField() throw(); ~PanelWazaField(); };
struct LogoField { int *p; LogoField() throw(); ~LogoField(); };
struct Title2Field { int *p; Title2Field() throw(); ~Title2Field(); };
struct LoadCtrl2Field { int *p; LoadCtrl2Field() throw(); ~LoadCtrl2Field(); };
struct LoadIntf2Field { int *p; LoadIntf2Field() throw(); ~LoadIntf2Field(); };
struct SaveCtrlField { int *p; SaveCtrlField() throw(); ~SaveCtrlField(); };
struct SaveIntfField { int *p; SaveIntfField() throw(); ~SaveIntfField(); };
struct GameRamField { int *p; GameRamField() throw(); ~GameRamField(); };
struct StatusField { int *p; StatusField() throw(); ~StatusField(); };
struct MdlPlayerField { int *p; MdlPlayerField() throw(); ~MdlPlayerField(); };
struct MdlPlayer2Field { int *p; MdlPlayer2Field() throw(); ~MdlPlayer2Field(); };
struct MdlPBulletField { int *p; MdlPBulletField() throw(); ~MdlPBulletField(); };
struct MdlEnemyField { int *p; MdlEnemyField() throw(); ~MdlEnemyField(); };
struct MdlEBulletField { int *p; MdlEBulletField() throw(); ~MdlEBulletField(); };
struct MdlObjectField { int *p; MdlObjectField() throw(); ~MdlObjectField(); };
struct MdlItemField { int *p; MdlItemField() throw(); ~MdlItemField(); };
struct MdlEffectField { int *p; MdlEffectField() throw(); ~MdlEffectField(); };
struct MdlMapBaseField { int *p; MdlMapBaseField() throw(); ~MdlMapBaseField(); };
struct MdlMapCursorField { int *p; MdlMapCursorField() throw(); ~MdlMapCursorField(); };
/* libNdmwRuntimePlugin with the constructors and destructors of its references called out of line. */
struct NdmwRuntimePluginView : InsightPluginView {
    AfsSetupField            afsSetup;           /* +8   _afsSetup */
    StageCtlField            stageCtl;           /* +12  _stageCtl */
    PanelWazaField           panelWaza;          /* +16  _panelWaza */
    LogoField                logo;               /* +20  _logo */
    Title2Field              title2;             /* +24  _title2 */
    LoadCtrl2Field           loadCtrl2;          /* +28  _loadCtrl2 */
    LoadIntf2Field           loadIntf2;          /* +32  _loadIntf2 */
    SaveCtrlField            saveCtrl;           /* +36  _saveCtrl */
    SaveIntfField            saveIntf;           /* +40  _saveIntf */
    GameRamField             gameRam;            /* +44  _gameRam */
    StatusField              status;             /* +48  _status */
    MdlPlayerField           mdlPlayer;          /* +52  _mdlPlayer */
    MdlPlayer2Field          mdlPlayer2;         /* +56  _mdlPlayer2 */
    MdlPBulletField          mdlPBullet;         /* +60  _mdlPBullet */
    MdlEnemyField            mdlEnemy;           /* +64  _mdlEnemy */
    MdlEBulletField          mdlEBullet;         /* +68  _mdlEBullet */
    MdlObjectField           mdlObject;          /* +72  _mdlObject */
    MdlItemField             mdlItem;            /* +76  _mdlItem */
    MdlEffectField           mdlEffect;          /* +80  _mdlEffect */
    MdlMapBaseField          mdlMapBase;         /* +84  _mdlMapBase */
    MdlMapCursorField        mdlMapCursor;       /* +88  _mdlMapCursor */
    virtual void firstSlot();
};
extern "C" igSmartPointer<igObject> *beNDMWStatusSubSlot_igSmartPointer_igObject_Destruct(igSmartPointer<igObject> *self,int delete_storage);
/* kept local: no include/dw4 home declares it. */
extern "C" igMetaObject *beNDMWPanelObjectStat_GetOrCreateMetaObject(void);
extern "C" int beNDMWPanelObjectStat_GetVTable(void);
extern "C" void beNDMWPanelObjectStat_EnsureRegistered(void);
extern "C" CallbackArray *beNDMWPanelObjectStat_Register(void);
extern "C" void beNDMWPanelObjectStat_GetMetaObject(void);
extern "C" igMetaObject *beNDMWPanelObject_GetPublishedMetaObject(void);
extern "C" void beNDMWPanelObjectStat_InitFields(void);
extern "C" igMetaObject *beNDMWPanelObjectItem_GetOrCreateMetaObject(void);
extern "C" int beNDMWPanelObjectItem_GetVTable(void);
extern "C" void beNDMWPanelObjectItem_EnsureRegistered(void);
extern "C" CallbackArray *beNDMWPanelObjectItem_Register(void);
extern "C" void beNDMWPanelObjectItem_GetMetaObject(void);
extern "C" void beNDMWPanelObjectItem_InitFields(void);
extern "C" igMetaObject *beNDMWPanelObjectWaza_GetOrCreateMetaObject(void);
extern "C" int beNDMWPanelObjectWaza_GetVTable(void);
extern "C" void beNDMWPanelObjectWaza_EnsureRegistered(void);
extern "C" CallbackArray *beNDMWPanelObjectWaza_Register(void);
extern "C" void beNDMWPanelObjectWaza_GetMetaObject(void);
extern "C" void beNDMWPanelObjectWaza_InitFields(void);
extern "C" void beNDMWPanelObject_EnsureRegistered(void);
extern "C" CallbackArray *beNDMWPanelObject_Register(void);
extern "C" void beNDMWPanelObject_GetMetaObject(void);
extern "C" void beNDMWPanelObject_InitFields(void);
extern "C" igSmartPointer<igObject> *igSmartPointer_igBoolList_Construct(igSmartPointer<igObject> *self);
extern "C" igSmartPointer<igObject> *igSmartPointer_beNDMWItemBase_Destruct(igSmartPointer<igObject> *self,int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beNDMWItemBase_Construct(igSmartPointer<igObject> *self);
extern "C" igMetaObject *beNDMWGameRam_GetOrCreateMetaObject(void);
extern "C" int beNDMWGameRam_GetVTable(void);
extern "C" igSmartPointer<igObject> *igSmartPointer_beDataObjListList_Destruct(igSmartPointer<igObject> *self,int delete_storage);
extern "C" void beNDMWGameRam_EnsureRegistered(void);
extern "C" CallbackArray *beNDMWGameRam_Register(void);
extern "C" void beNDMWGameRam_GetMetaObject(void);
extern "C" void beNDMWGameRam_InitFields(void);
extern "C" igMetaObject *beNDMWPanelObject_GetMeta(void);
extern "C" int *beNDMWPanelWazaInfoWork_igStringRef_ConstructFromText(int *ref, int text);
extern "C" igSmartPointer<igObject> *igSmartPointer_beNDMWStatusInfoWork_Destruct(igSmartPointer<igObject> *self,int delete_storage);
/* beNDMWShopCtrl00 factory and metadata forwards plus the published parent-class accessor. The
 * shop controller is created by the shared igMetaObject machinery: the metadata handle is
 * registered lazily and the instance comes from igMetaObject_CreateInstance, not a C++
 * constructor. */

typedef struct WazaInfoRamRefHeader { char pad4[4]; int f4; } WazaInfoRamRefHeader;
extern "C" igSmartPointer<igObject> *beNDMWPanelWazaInfoRam_igSmartPointer_igObject_Destruct(igSmartPointer<igObject> *self,int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beNDMWMdlPlayerInfoWork_Destruct(igSmartPointer<igObject> *self,int delete_storage);
extern "C" igMetaObject *beNDMWPanelObjectStat_ResolveMetaObject(void);
extern "C" int g_beNDMWPanelObjectStat_vtable[4];
extern "C" int g_beNDMWPanelObject_vtable[4];
extern "C" beNDMWPanelObject *beNDMWPanelObject_Destroy(beNDMWPanelObject *self, short flags);
extern "C" igMetaObject *g_beNDMWPanelObject_metaObject;
extern "C" igMetaObject *beNDMWPanelObjectItem_ResolveMetaObject(void);
extern "C" int g_beNDMWPanelObjectItem_vtable[4];
extern "C" igMetaObject *beNDMWPanelObjectWaza_ResolveMetaObject(void);
extern "C" int g_beNDMWPanelObjectWaza_vtable[4];
extern "C" igMetaObject *beNDMWPanelObject_ResolveMetaObject(void);
/* An igStringMetaField member. */
struct StringRef { int *p; StringRef() throw(); ~StringRef(); };
/* Stack object, vtable slot read through the object plus a runtime offset. */
/* Cached FightCom metadata enum: 22 command names built once and cached. */

extern "C" igMetaObject *beNDMWGameRam_ResolveMetaObject(void);
extern "C" int g_beNDMWGameRam_vtable[4];
/* kept local: no include/dw4 home; the definition still takes a placeholder view. */
/* Stack object, vtable slot read through the object plus a runtime offset. */
/* kept local: no include/dw4 home declares it. */
/* Owning stack reference to a pooled string token it is handed (reference count at p[-1], chunk header at
 * p[-2]); releases the token on scope exit, inline. */
/* Owning stack reference to a pooled string token (reference count at p[-1], chunk header at
 * p[-2]). The constructor interns the text and the destructor releases the token on scope exit;
 * both are out of line. */
class InternedStringRef {
public:
    char *p;
    InternedStringRef(const char *text);
    ~InternedStringRef();
};
extern "C" void beNDMWPanelObjectStat_TrimCapacity(beNDMWPanelObjectStat *self);
extern "C" void beNDMWPanelObjectItem_TrimCapacity(beNDMWPanelObjectItem *self);
extern "C" void beNDMWPanelObjectWaza_TrimCapacity(beNDMWPanelObjectWaza *self);
extern "C" int GAMERAM_3[4];
extern "C" int GETCOMMON_2[4];
extern "C" int CAMERAMODE_2[4];
extern "C" int LIGHTMODE_2[4];

#endif
