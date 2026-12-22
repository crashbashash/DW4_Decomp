#ifndef DW4_BEC_LIBRARY_H
#define DW4_BEC_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igObjectDispatchView.h"
#include "dw4/scenegraph/igTransformDispatchView.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/game/beSystem.h"
#include "dw4/game/be.h"
#include "dw4/game/beAction2.h"
#include "dw4/game/beAction2FADESET.h"
#include "dw4/game/beAction2FLASHSET.h"
#include "dw4/game/beAction2Info.h"
#include "dw4/game/beAction2InfoWork.h"
#include "dw4/game/beAction2JOINTSET.h"
#include "dw4/game/beAction2MOTIONSET.h"
#include "dw4/game/beAction2WAITCHECK.h"
#include "dw4/game/beActionStarter.h"
#include "dw4/game/beActionStarterData2.h"
#include "dw4/game/beActionStarterInfo.h"
#include "dw4/game/beBaseInfo.h"
#include "dw4/game/beBaseInfoData.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/beBaseInfoManager.h"
#include "dw4/game/beBaseInfoRam.h"
#include "dw4/game/beBaseInfoRamTimer.h"
#include "dw4/game/beBkColor.h"
#include "dw4/game/beBkColorInfo.h"
#include "dw4/game/beCameraBoxData.h"
#include "dw4/game/beCameraCtrlInfo.h"
#include "dw4/game/beCameraCtrlInfoRamShake.h"
#include "dw4/game/beCameraDemoData.h"
#include "dw4/game/beChangePosTransform.h"
#include "dw4/game/beChangePosTransformInfo.h"
#include "dw4/game/beCopyModelCtrl2.h"
#include "dw4/game/beCopyTransform.h"
#include "dw4/game/beCri.h"
#include "dw4/game/beCriAcxData.h"
#include "dw4/game/beCriFxInfo.h"
#include "dw4/game/beCriHandle.h"
#include "dw4/game/beCriSfpData.h"
#include "dw4/game/beCriSndf.h"
#include "dw4/game/beDataBase.h"
#include "dw4/game/beDataObjBool.h"
#include "dw4/game/beDataObjBoolList.h"
#include "dw4/game/beDataObjFloatList.h"
#include "dw4/game/beDataObjInt.h"
#include "dw4/game/beDataObjIntList.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beDataObjListList.h"
#include "dw4/game/beDataObjObjectList.h"
#include "dw4/game/beDataObjString.h"
#include "dw4/game/beDataObjStringList.h"
#include "dw4/game/beDBManager.h"
#include "dw4/game/beDBManagerInfo.h"
#include "dw4/game/beDemoKeepMes.h"
#include "dw4/game/beDemoManager.h"
#include "dw4/game/beDemoManagerWork.h"
#include "dw4/game/beFileChkObj.h"
#include "dw4/game/beFileListInfo.h"
#include "dw4/game/beFileListInfoManager.h"
#include "dw4/game/beFont.h"
#include "dw4/game/beFontGeomAttrPair.h"
#include "dw4/game/beFontInfo.h"
#include "dw4/game/beGenerater.h"
#include "dw4/game/beGeneraterInfo.h"
#include "dw4/game/beGeneraterInfoWork.h"
#include "dw4/game/beHitLandDeliv.h"
#include "dw4/game/beHitLandDelivInfo.h"
#include "dw4/game/beHitLandModel.h"
#include "dw4/game/beHitLandModelInfo.h"
#include "dw4/game/beHitLandResultData.h"
#include "dw4/game/beLayerCtl.h"
#include "dw4/game/beLayerInfo.h"
#include "dw4/game/beLightCtrl.h"
#include "dw4/game/beLightCtrlInfo.h"
#include "dw4/game/beLOA.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beLuaInfo.h"
#include "dw4/game/beLuaState.h"
#include "dw4/game/beMatCtrl.h"
#include "dw4/game/beMatCtrlInfo.h"
#include "dw4/game/beMatCtrlInfoWork.h"
#include "dw4/game/beMemory.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beMessengerArgData.h"
#include "dw4/game/beMessengerDelay.h"
#include "dw4/game/beMessengerGroup.h"
#include "dw4/game/beMessengerWork.h"
#include "dw4/game/beMeterCtrl.h"
#include "dw4/game/beMeterCtrlInfo.h"
#include "dw4/game/beMeterCtrlNode.h"
#include "dw4/game/beModelCtrl.h"
#include "dw4/game/beModelCtrlACTION.h"
#include "dw4/game/beModelCtrlAIMAP.h"
#include "dw4/game/beModelCtrlCTRL.h"
#include "dw4/game/beModelCtrlHITBOX.h"
#include "dw4/game/beModelCtrlInfo.h"
#include "dw4/game/beModelCtrlInfoAI.h"
#include "dw4/game/beModelCtrlInfoHitBody.h"
#include "dw4/game/beModelCtrlInfoRideOn.h"
#include "dw4/game/beModelCtrlInfoRideOn2.h"
#include "dw4/game/beModelCtrlInfoRideOn3.h"
#include "dw4/game/beModelCtrlInfoRideOn4.h"
#include "dw4/game/beModelCtrlInfoWork.h"
#include "dw4/game/beModelCtrlJUMP.h"
#include "dw4/game/beModelCtrlLABEL.h"
#include "dw4/game/beModelCtrlLABELCTRL.h"
#include "dw4/game/beModelCtrlLUACALL.h"
#include "dw4/game/beModelCtrlMOVE.h"
#include "dw4/game/beModelCtrlMOVEEX.h"
#include "dw4/game/beModelCtrlMoveObject.h"
#include "dw4/game/beModelCtrlMOVERL.h"
#include "dw4/game/beModelCtrlMSGBOX.h"
#include "dw4/game/beModelCtrlMUTEKI.h"
#include "dw4/game/beModelCtrlNode2.h"
#include "dw4/game/beModelCtrlPDMOVE.h"
#include "dw4/game/beModelCtrlSCEffect.h"
#include "dw4/game/beModelCtrlSCHitBox.h"
#include "dw4/game/beModelCtrlSCSound.h"
#include "dw4/game/beModelCtrlWCHECK.h"
#include "dw4/game/beMovie.h"
#include "dw4/game/beMovieInfo.h"
#include "dw4/game/beMovieInfoData.h"
#include "dw4/game/beNumberCtrl.h"
#include "dw4/game/beNumberCtrlInfo.h"
#include "dw4/game/beNumberCtrlInfoWork.h"
#include "dw4/game/bePadData.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/beParticleCtrl2.h"
#include "dw4/game/beParticleCtrl2Info.h"
#include "dw4/game/beParticleCtrl2InfoWork.h"
#include "dw4/game/bePlaySE.h"
#include "dw4/game/bePoint01.h"
#include "dw4/game/bePoint01Info.h"
#include "dw4/game/beResetNode.h"
#include "dw4/game/beSaveUtil.h"
#include "dw4/game/beSaveUtilInfo.h"
#include "dw4/game/beSeCtl.h"
#include "dw4/game/beSeInfo.h"
#include "dw4/game/beSelectCtrl.h"
#include "dw4/game/beSelectCtrlInfo.h"
#include "dw4/game/beSelectCtrlInfoWork.h"
#include "dw4/game/beShadow01.h"
#include "dw4/game/beShadow01Info.h"
#include "dw4/game/beSound.h"
#include "dw4/game/beSoundInfo.h"
#include "dw4/game/beStaticInfo.h"
#include "dw4/game/beStaticInfoCtl.h"
#include "dw4/game/beSwitchCtrl.h"
#include "dw4/game/beSwitchCtrlInfo.h"
#include "dw4/game/beTargetObj.h"
#include "dw4/game/beTextureCtrl.h"
#include "dw4/game/beTextureCtrlInfo.h"
#include "dw4/game/beTextureCtrlWork.h"
#include "dw4/game/beTimer.h"
#include "dw4/game/beUnicodeObj.h"
#include "dw4/game/beWaterPlain.h"
#include "dw4/game/beWaterPlainInfo.h"
#include "dw4/game/beWeapon.h"
#include "dw4/game/beWeaponAttachData.h"
#include "dw4/game/beWeaponAttachDataList.h"
#include "dw4/game/beWeaponInfo.h"
#include "dw4/game/beWeaponSeqData.h"
#include "dw4/core/StringPool.h"
#include "dw4/gui/igBitmapFont.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igInfo.h"
#include "dw4/insight/igInfoManager.h"

#include "dw4/scenegraph/igIntersectTraversal.h"
#include "dw4/lua/igLuaGlue.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/gfx/igParticleArray.h"
#include "dw4/core/igStringObj.h"
#include "dw4/gfx/igVertexArray.h"
#include <string.h>
static inline int isValid(igMetaObject *m) { return (m->_validity & 4) != 0; }
#define RELEASE_OBJ(o) { \
    if (o) { \
        --(o)->_refCount; \
        if (((unsigned long long)(long long)(o)->_refCount & 0x7fffffULL) == 0) \
            igObject_Destroy(o); \
    } }
#define BEDATABASE_NO_INDEX (-1)
#include "dw4/core/igTDataList.h"
#include "dw4/core/igBoolArrayMetaField.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igCharArrayMetaField.h"
#include "dw4/core/igCharMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatArrayMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntArrayMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igShortArrayMetaField.h"
#include "dw4/core/igShortMetaField.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igUnsignedIntMetaField.h"
#include "dw4/core/igUnsignedLongMetaField.h"
#include "dw4/core/igUnsignedShortMetaField.h"
#include "dw4/support/emptyString.h"
#include "dw4/maths/igVec3fList.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igCharList.h"
#include "dw4/core/igShortList.h"
#include "dw4/core/igFloatList.h"

extern "C" void BecLibrary_MarkRegistered(void);
extern "C" igSmartPointer<igObject> *igSmartPointer_beSystem_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beCri_Destruct(igSmartPointer<igObject> *self, short delete_storage);
/* The destructor inlined for an object reference field: releases what the field points at. */
static inline void igObjectRef_Release(igObject **slot) {
    if (slot) {
        igObject *object = *slot;
        if (object) {
            --object->_refCount;
            if (((unsigned long long)(long long)object->_refCount & 0x7fffffULL) == 0)
                igObject_Destroy(object);
        }
    }
}
/* The destructor inlined for a string field: drops the reference and frees the chunk with the last one. */
static inline void igStringRef_Release(char **slot) {
    if (slot) {
        char *text = *slot;
        if (text) {
            int *header = (int *)(text - 8);
            int refCount = *(int *)(text - 4) - 1;
            *(int *)(text - 4) = refCount;
            if (refCount == 0) {
                StringChunk_ReleaseHeader((StringChunk *)*header, (StringTokenHeader *)header);
            }
        }
    }
}
extern "C" igSmartPointer<igObject> *igSmartPointer_beBaseInfoList_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *beBaseInfoManager_igSmartPointer_igObject_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igMetaObject *beWeaponAttachDataList_GetOrCreateMetaObject(void);
extern "C" int beWeaponAttachDataList_GetVTable(void);
extern "C" void beWeaponAttachDataList_EnsureRegistered(void);
extern "C" CallbackArray *beWeaponAttachDataList_Register(void);
extern "C" void beWeaponAttachDataList_GetMetaObjectFunction(void);
extern "C" int beWeaponAttachData_GetVTable(void);
extern "C" void beWeaponAttachData_EnsureRegistered(void);
extern "C" CallbackArray *beWeaponAttachData_Register(void);
extern "C" void beWeaponAttachData_GetMetaObjectFunction(void);
extern "C" void beWeaponAttachData_InitFields(void);
extern "C" igMetaObject *igModelViewMatrixBoneSelectListBec_GetOrCreateMetaObject(void);
extern "C" int igModelViewMatrixBoneSelectListBec_GetVTable(void);
extern "C" void igModelViewMatrixBoneSelectListBec_EnsureRegistered(void);
extern "C" CallbackArray *igModelViewMatrixBoneSelectListBec_Register(void);
extern "C" void igModelViewMatrixBoneSelectListBec_GetMetaObjectFunction(void);
extern "C" igSmartPointer<igObject> *igSmartPointer_beWaterMove_Destruct(igSmartPointer<igObject> *self, long long delete_storage);
extern "C" igMetaObject *beWaterPlain_GetOrCreateMetaObject(void);
extern "C" void *beWaterPlain_GetMetaObject(void);
extern "C" int beWaterPlain_GetVTable(void);
extern "C" void beWaterPlain_EnsureRegistered(void);
extern "C" CallbackArray *beWaterPlain_Register(void);
extern "C" void beWaterPlain_GetMetaObjectFunction(void);
extern "C" igSmartPointer<igObject> *igSmartPointer_beTextureCtrlWork_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_igRandomNumber_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_bePlaySEList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" void beResetNode_StaticInitCallback(void);
extern "C" igSmartPointer<igObject> *igSmartPointer_ParticleTimer_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beNumVerDataList_Destruct(igSmartPointer<igObject> *self, long long delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beNumberCtrlInfoWork_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beModelCtrlSubCom_Construct(igSmartPointer<igObject> *self);
extern "C" igSmartPointer<igObject> *igSmartPointer_beModelCtrlInfoHitBody_Construct(igSmartPointer<igObject> *self);
extern "C" igSmartPointer<igObject> *igSmartPointer_igGroup_Construct(igSmartPointer<igObject> *self);
extern "C" igSmartPointer<igObject> *igSmartPointer_beModelCtrlInfoRideOn_Construct(igSmartPointer<igObject> *self);
extern "C" igSmartPointer<igObject> *igSmartPointer_beModelCtrlMoveObjectList_Construct(igSmartPointer<igObject> *self);
extern "C" igSmartPointer<igObject> *igSmartPointer_beModelCtrlInfoDataTrc_Construct(igSmartPointer<igObject> *self);
extern "C" igSmartPointer<igObject> *igSmartPointer_beModelCtrlNode2_Construct(igSmartPointer<igObject> *self);
extern "C" igSmartPointer<igObject> *igSmartPointer_beModelCtrlInfoAI_Construct(igSmartPointer<igObject> *self);
extern "C" igSmartPointer<igObject> *igSmartPointer_beModelCtrlData_Construct(igSmartPointer<igObject> *self);
extern "C" igSmartPointer<igObject> *igSmartPointer_beDataObjInt_Construct(igSmartPointer<igObject> *self);
extern "C" void beMeterCtrlNode_StaticInitCallback(void);
extern "C" igSmartPointer<igObject> *igSmartPointer_beMeterCtrlNode_Destruct(igSmartPointer<igObject> *self, long long delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beMessengerGroupList_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beMessengerWorkList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beMessengerArgDataList_Destruct(igSmartPointer<igObject> *self, long long delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beMatCtrlDataList_Destruct(igSmartPointer<igObject> *self, long long delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beMatCtrlSearchList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igMetaObject *beLuaState_GetOrCreateMetaObject(void);
extern "C" void *beLuaState_GetMetaObject(void);
extern "C" int beLuaState_GetVTable(void);
extern "C" void beLuaState_EnsureRegistered(void);
extern "C" CallbackArray *beLuaState_Register(void);
extern "C" void beLuaState_GetMetaObjectFunction(void);
extern "C" void beLuaState_InitFields(void);
extern "C" void *beLua_GetMetaObject(void);
extern "C" int beLua_GetVTable(void);
extern "C" igSmartPointer<igObject> *igSmartPointer_beLuaState_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" CallbackArray *beLua_Register(void);
extern "C" void beLua_GetMetaObjectFunction(void);
extern "C" void beLua_InitFields(void);
extern "C" void beLOA_StaticInitCallback(void);
extern "C" igSmartPointer<igObject> *igSmartPointer_beHitLandModelOrder_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beHitLandModelTraversal_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beGeneraterDataList_Destruct(igSmartPointer<igObject> *self, long long delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beFontGeomAttrPairList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" void beCriSfpData_StaticInitCallback(void);
extern "C" igSmartPointer<igObject> *igSmartPointer_beCriFxXbData_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igMetaObject *beCriAudio_GetOrCreateMetaObject(void);
extern "C" void *beCriAudio_GetMetaObject(void);
extern "C" int beCriAudio_GetVTable(void);
extern "C" void beCriAudio_EnsureRegistered(void);
extern "C" CallbackArray *beCriAudio_Register(void);
extern "C" void beCriAudio_GetMetaObjectFunction(void);
extern "C" void beCriAudio_InitFields(void);
extern "C" igSmartPointer<igObject> *igSmartPointer_beCriHandle_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" void beCopyTransform_StaticInitCallback(void);
extern "C" void beCopyModelCtrl2_StaticInitCallback(void);
extern "C" igSmartPointer<igObject> *igSmartPointer_beCameraMode_Destruct(igSmartPointer<igObject> *self, long long delete_storage);
extern "C" int igSmartPointer_igTextureStateAttr_Destruct(char *, int);
extern "C" igSmartPointer<igObject> *igSmartPointer_beAction2Data_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beAction2InfoWork_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igMetaObject *beCriAudio_GetMeta(void);
extern "C" void **igSmartPointer_beNumVerInsideData_Destruct(void **arg0, short arg1);
extern "C" igMetaObject *igModelViewMatrixBoneSelectList_GetMeta(void);
extern "C" igMetaObject *beWeaponAttachData_GetMeta(void);
extern "C" igMetaObject *beWeaponAttachDataList_GetMeta(void);
extern "C" igMetaObject *beWeaponAttachDataList_GetElementMeta(void);
extern "C" igSmartPointer<igObject> *igSmartPointer_beMessengerArgData_Destruct(igSmartPointer<igObject> *self, int delete_storage);
/* Deleting destructor; the deletion flag is a signed short. */
struct R { int vt; unsigned int rc; };
extern "C" igSmartPointer<igObject> *beWeaponInfoRam_igSmartPointer_igObject_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beBaseInfoRamList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beWeaponSeqDataList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igMetaObject *g_beWeaponAttachDataList_metaObject;
extern "C" igMetaObject *beWeaponAttachDataList_GetMetaObject(void);
extern "C" int g_beWeaponAttachDataList_vtable[4];
extern "C" igMetaObject *g_beWeaponAttachData_metaObject;
extern "C" igMetaObject *beWeaponAttachData_GetMetaObject(void);
extern "C" int g_beWeaponAttachData_vtable[4];
/* Stack object, vtable slot read through the object plus a runtime offset. */
extern "C" igMetaObject *igModelViewMatrixBoneSelectListBec_GetMetaObject(void);
extern "C" int g_igModelViewMatrixBoneSelectListBec_vtable[4];
extern "C" igSmartPointer<igObject> *igSmartPointer_igFloatListList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" int g_beWaterPlain_vtable[4];
extern "C" int g_beTransformSync_vtable[4];
/* igObject, constructed by igObject_InitHeader. */
struct igObjectView { int *vtable; unsigned int refCount; igObjectView(); };
/* igInsightPlugin, constructed out of line; its vtable pointer is where igObject keeps _vtable. */
struct InsightPluginView { virtual void firstSlot(); unsigned int refCount; InsightPluginView(); };
/* The object references of libBecRuntimePlugin, one class per referenced type. */
struct ParticleCtrl2Field { int *p; ParticleCtrl2Field() throw(); ~ParticleCtrl2Field(); };
struct LuaManagerField { int *p; LuaManagerField() throw(); ~LuaManagerField(); };
struct MatCtrlField { int *p; MatCtrlField() throw(); ~MatCtrlField(); };
struct SelectCtrlField { int *p; SelectCtrlField() throw(); ~SelectCtrlField(); };
struct WaterPlainField { int *p; WaterPlainField() throw(); ~WaterPlainField(); };
struct Action2Field { int *p; Action2Field() throw(); ~Action2Field(); };
struct MeterCtrlField { int *p; MeterCtrlField() throw(); ~MeterCtrlField(); };
struct TargetObjField { int *p; TargetObjField() throw(); ~TargetObjField(); };
struct WeaponField { int *p; WeaponField() throw(); ~WeaponField(); };
struct CameraCtrlField { int *p; CameraCtrlField() throw(); ~CameraCtrlField(); };
struct Point01Field { int *p; Point01Field() throw(); ~Point01Field(); };
struct BkColorField { int *p; BkColorField() throw(); ~BkColorField(); };
struct CpTransformField { int *p; CpTransformField() throw(); ~CpTransformField(); };
struct Shadow01Field { int *p; Shadow01Field() throw(); ~Shadow01Field(); };
struct GeneraterField { int *p; GeneraterField() throw(); ~GeneraterField(); };
struct HitLandModelField { int *p; HitLandModelField() throw(); ~HitLandModelField(); };
struct HitLandDelivField { int *p; HitLandDelivField() throw(); ~HitLandDelivField(); };
struct SoundField { int *p; SoundField() throw(); ~SoundField(); };
struct SeCtlField { int *p; SeCtlField() throw(); ~SeCtlField(); };
struct ActionStarterField { int *p; ActionStarterField() throw(); ~ActionStarterField(); };
struct LayerCtlField { int *p; LayerCtlField() throw(); ~LayerCtlField(); };
struct FontField { int *p; FontField() throw(); ~FontField(); };
struct SwitchCtrlField { int *p; SwitchCtrlField() throw(); ~SwitchCtrlField(); };
struct LightCtrlField { int *p; LightCtrlField() throw(); ~LightCtrlField(); };
struct NumberCtrlField { int *p; NumberCtrlField() throw(); ~NumberCtrlField(); };
struct StaticInfoCtlField { int *p; StaticInfoCtlField() throw(); ~StaticInfoCtlField(); };
struct MovieField { int *p; MovieField() throw(); ~MovieField(); };
struct DbManagerField { int *p; DbManagerField() throw(); ~DbManagerField(); };
struct SaveUtilField { int *p; SaveUtilField() throw(); ~SaveUtilField(); };
struct TextureCtrlField { int *p; TextureCtrlField() throw(); ~TextureCtrlField(); };
struct SystemField { int *p; SystemField() throw(); ~SystemField(); };
struct MessengerField { int *p; MessengerField() throw(); ~MessengerField(); };
struct FileListField { int *p; FileListField() throw(); ~FileListField(); };
struct PadManagerField { int *p; PadManagerField() throw(); ~PadManagerField(); };
struct CriField { int *p; CriField() throw(); ~CriField(); };
struct LuaInterfaceField { int *p; LuaInterfaceField() throw(); ~LuaInterfaceField(); };
struct DemoManagerField { int *p; DemoManagerField() throw(); ~DemoManagerField(); };
struct TimerField { int *p; TimerField() throw(); ~TimerField(); };
struct MemoryField { int *p; MemoryField() throw(); ~MemoryField(); };
/* libBecRuntimePlugin with the constructors and destructors of its references called out of line. */
struct BecRuntimePluginView : InsightPluginView {
    ParticleCtrl2Field       particleCtrl2;    /* +8   _particleCtrl2 */
    LuaManagerField          luaManager;       /* +12  _luaManager */
    MatCtrlField             matCtrl;          /* +16  _matCtrl */
    SelectCtrlField          selectCtrl;       /* +20  _selectCtrl */
    WaterPlainField          waterPlain;       /* +24  _waterPlain */
    Action2Field             action2;          /* +28  _action2 */
    MeterCtrlField           meterCtrl;        /* +32  _meterCtrl */
    TargetObjField           targetObj;        /* +36  _targetObj */
    WeaponField              weapon;           /* +40  _weapon */
    CameraCtrlField          cameraCtrl;       /* +44  _cameraCtrl */
    Point01Field             point01;          /* +48  _point01 */
    BkColorField             bkColor;          /* +52  _bkColor */
    CpTransformField         cpTransform;      /* +56  _cpTransform */
    Shadow01Field            shadow01;         /* +60  _shadow01 */
    GeneraterField           generater;        /* +64  _generater */
    HitLandModelField        hitLandModel;     /* +68  _hitLandModel */
    HitLandDelivField        hitLandDeliv;     /* +72  _hitLandDeliv */
    SoundField               sound;            /* +76  _sound */
    SeCtlField               seCtl;            /* +80  _seCtl */
    ActionStarterField       actionStarter;    /* +84  _actionStarter */
    LayerCtlField            layerCtl;         /* +88  _layerCtl */
    FontField                font;             /* +92  _font */
    SwitchCtrlField          switchCtrl;       /* +96  _switchCtrl */
    LightCtrlField           lightCtrl;        /* +100 _lightCtrl */
    NumberCtrlField          numberCtrl;       /* +104 _numberCtrl */
    StaticInfoCtlField       staticInfoCtl;    /* +108 _staticInfoCtl */
    MovieField               movie;            /* +112 _movie */
    DbManagerField           dbManager;        /* +116 _dbManager */
    SaveUtilField            saveUtil;         /* +120 _saveUtil */
    TextureCtrlField         textureCtrl;      /* +124 _textureCtrl */
    SystemField              system;           /* +128 _system */
    MessengerField           messenger;        /* +132 _messenger */
    FileListField            fileList;         /* +136 _fileList */
    PadManagerField          padManager;       /* +140 _padManager */
    CriField                 cri;              /* +144 _cri */
    LuaInterfaceField        luaInterface;     /* +148 _luaInterface */
    DemoManagerField         demoManager;      /* +152 _demoManager */
    TimerField               timer;            /* +156 _timer */
    MemoryField              memory;           /* +160 _memory */
    virtual void firstSlot();
};
/* igMatrix44f, constructed by igMatrix44f_MakeIdentity. */
struct igMatrix44fView { float m[16]; igMatrix44fView(); };
/* _syncTransformList (igObjectRefMetaField). */
struct SyncTransformListField { int *p; SyncTransformListField() { p = 0; } ~SyncTransformListField(); };
/* Stores a derived vtable before the class's first member constructor runs. */
extern "C" int g_igTransform_vtable[4];
struct igTransformVtable { igTransformVtable(int **slot) { *slot = g_igTransform_vtable; } };
struct TransformSyncVtable { TransformSyncVtable(int **slot) { *slot = g_beTransformSync_vtable; } };
struct igNodeView : igObjectView {
    int name, bound, parentList, flags, handle, childList;
    igNodeView() { name = 0; bound = 0; parentList = 0; childList = 0; }
    ~igNodeView();
};
struct igTransformView : igNodeView, igTransformVtable {
    igMatrix44fView m;                      /* +32 _m */
    int target, mvm, transformInput;        /* +96 */
    igTransformView() : igTransformVtable(&vtable) { mvm = 0; transformInput = 0; }
    ~igTransformView();
};
struct TransformSyncView : igTransformView, TransformSyncVtable {
    SyncTransformListField syncTransformList;         /* +108 _syncTransformList */
    TransformSyncView() : TransformSyncVtable(&vtable) { }
    ~TransformSyncView() { vtable = g_beTransformSync_vtable; }
};
extern "C" igSmartPointer<igObject> *igSmartPointer_igTransformList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_igSwitch_Destruct(igSmartPointer<igObject> *self, int delete_storage);
/* Stack object, vtable slot read through the object plus a runtime offset. */
extern "C" igSmartPointer<igObject> *igSmartPointer_igProjectiveShadowShader_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beShadow01InfoList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beSelectCtrlInfoWork_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beGroupKeepList_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beParticleCtrl2InfoWork_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_bePadDataList_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beKeyboardReceiver_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beModelCtrlInfoWork_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beModelCtrlAIDataList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
/* The insight object's clock (+80, 64 bits). */
struct Insight {
    static long long Get(igInsightCore *i) { return i->_worldTime; }
};
struct RowOps {
    static void SetArg(beMessengerDelay *r, igObject *in) {
        igObject *old;
        if (in) ++in->_refCount;
        old = (igObject *)r->_argData;
        RELEASE_OBJ(old)
        r->_argData = (int)in;
    }
};
extern "C" igSmartPointer<igObject> *igSmartPointer_beMessengerDelayList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
/* Messenger class factories and their lazy-registration wrappers. Each factory makes sure the
 * class is registered, reloads the class handle and creates an instance from the caller's
 * allocator. */

/* Structural ABI view of the static-init callback list the registrars return; never defined here. */
struct StaticInitCallbacks;
extern "C" igSmartPointer<igObject> *igSmartPointer_beMatCtrlInfoWork_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" int g_beLuaState_vtable[4];
extern "C" int g_igLuaState_vtable[4];
extern "C" igSmartPointer<igObject> *igSmartPointer_beLuaDataList_Destruct(igSmartPointer<igObject> *self, int delete_storage);
/* Stack object, vtable slot read through the object plus a runtime offset. */
extern "C" int g_beLua_vtable[4];
extern "C" igSmartPointer<igObject> *igSmartPointer_igLuaGlue_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_igLightSetList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beLayerGroupList_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beGeneraterInfoWork_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beGeneraterPlayerDataList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beUnicodeObjList_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beFontImageList_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beDemoManagerWork_Destruct(igSmartPointer<igObject> *self, int delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beDemoManagerWorkList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
/* Stack object, vtable slot read through the object plus a runtime offset. */
extern "C" igMetaObject *g_beCriAudio_metaObject;
extern "C" int g_beCriAudio_vtable[4];
extern "C" igSmartPointer<igObject> *igSmartPointer_beCriHandleList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beAsTargetModelDataList_Destruct(igSmartPointer<igObject> *self, short delete_storage);
extern "C" igSmartPointer<igObject> *igSmartPointer_beAction2DataList_Destruct(igSmartPointer<igObject> *self, int delete_storage);
// clang-format off

#endif
