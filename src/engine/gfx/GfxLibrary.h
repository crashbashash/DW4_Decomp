#ifndef DW4_GFX_LIBRARY_H
#define DW4_GFX_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/support/typecast.h"
#include "dw4/core/igobject_release.h"
#include "dw4/core/igTDataList.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/gfx/igVisualContext.h"
#include "dw4/core/igDirEntry.h"
#include "dw4/gfx/png.h"
#include "dw4/gfx/igImage.h"
#include "dw4/gfx/igParticleArray.h"
#include "dw4/gfx/igPsx2BlendEquationExt.h"
#include "dw4/gfx/igPsx2VisualContext.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/gfx/GfxMetaEnums.h"
#include <string.h>
#include <stdio.h>
#include "dw4/support/softfloat.h"
#include "dw4/gfx/igComponentEditInfo2.h"
#include "dw4/p2/p2viewport.h"
#include "dw4/p2/p2texture.h"
#include "dw4/p2/p2swap.h"
#include "dw4/p2/p2pool.h"
#include "dw4/p2/p2multipass.h"
#include "dw4/p2/p2lighting.h"
#include "dw4/core/igMemoryPoolView.h"
#include "dw4/gfx/igDecalExtDispatchView.h"
#include "dw4/gfx/igPsx2StateTables.h"
#include "dw4/gfx/igPsx2Statistics.h"
#include "dw4/gfx/igPsx2HandlePool.h"
#include "dw4/gfx/igPsx2RenderDestination.h"
#include "dw4/gfx/igPsx2RenderList.h"
#include "dw4/gfx/igPsx2ClutRecord.h"
#include "dw4/gfx/igPsx2TextureRecord.h"
typedef igPsx2HandlePool<p2Light> igPsx2LightPool;
#include "dw4/p2/p2gs.h"
#include "dw4/p2/p2draw.h"
#include "dw4/p2/p2core.h"
#include "dw4/core/igTimer.h"
#include "dw4/core/igTimerDispatchView.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igRegistry.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igDataLists.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/cri/sndf.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/ParticleArray.h"
#include <math.h>
#include "dw4/maths/igVec4fMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igContext.h"
#include "dw4/core/igCompoundMetaField.h"
#include "dw4/maths/igVec3f.h"

typedef void (*igMetaObjectCallback)();
#include "dw4/core/igBoolArrayMetaField.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igCharMetaField.h"
#include "dw4/core/igEnumArrayMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntArrayMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igObjectRefArrayMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igStructMetaField.h"
#include "dw4/core/igUnsignedCharMetaField.h"
#include "dw4/core/igUnsignedIntArrayMetaField.h"
#include "dw4/core/igUnsignedIntMetaField.h"
#include "dw4/core/igUnsignedLongMetaField.h"
#include "dw4/support/emptyString.h"
#include "dw4/support/list-services.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/core/igCharList.h"
#include "dw4/core/igContextExt.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igResource.h"
#include "dw4/core/igShortList.h"
#include "dw4/core/igUnsignedCharList.h"
#include "dw4/core/igUnsignedIntList.h"
#include "dw4/core/igUnsignedShortList.h"
#include "dw4/maths/igVec2fList.h"
#include "dw4/maths/igVec3fList.h"
#include "dw4/maths/igVec4ucList.h"
#include "dw4/maths/igVec3ucList.h"
#include "dw4/maths/igVec4fList.h"
#include "dw4/maths/igVec3uc.h"
#include "dw4/maths/igVec4uc.h"
#include "dw4/gfx/igVertexData.h"
#include "dw4/gfx/igVertexArrayLock.h"
#include "dw4/gfx/igPointSpriteExt.h"
#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igPointerList.h"
#include "dw4/core/igReport.h"
#include "dw4/core/igContextList.h"
#include "dw4/core/igDriverDatabase.h"
#include "dw4/runtime/New.h"
#include "dw4/datapump/igMatrixStack.h"
#include "dw4/p2/p2textureCalls.h"
#include "dw4/gfx/igVisualContextCapabilityManager.h"
#include "dw4/gfx/igPrimLengthArray.h"
#include "dw4/support/eekernel.h"
#include "dw4/newlib/newlib_mallinfo.h"

extern "C" igMetaObject *g_igScissorExt_metaObject;
extern "C" igMetaObject *g_igDisableExt_metaObject;
extern "C" igMetaObject *g_igPsx2LongList_metaObject;

extern "C" int IG_GFX_INDEX_DATA_SIZE_GetMetaEnum(void);
extern "C" int IG_GFX_SCISSOR_TYPE_GetMetaEnum(void);
extern "C" int IG_GFX_STENCIL_OPERATION_GetMetaEnum(void);
extern "C" int IG_GFX_STENCIL_FUNCTION_GetMetaEnum(void);
extern "C" int IG_GFX_FOG_MODE_GetMetaEnum(void);
extern "C" int IG_GFX_RENDER_MODE_GetMetaEnum(void);
extern "C" int IG_GFX_CULL_FACE_MODE_GetMetaEnum(void);
extern "C" int IG_GFX_SHADING_MODE_GetMetaEnum(void);
extern "C" int IG_GFX_ALPHA_FUNCTION_GetMetaEnum(void);
extern "C" int IG_GFX_BLENDING_FUNCTION_GetMetaEnum(void);
extern "C" int IG_GFX_TEXTURE_COORD_SOURCE_GetMetaEnum(void);
extern "C" int IG_GFX_PIXEL_PIPELINE_MODE_GetMetaEnum(void);
extern "C" int IG_GFX_TEXTURE_MODE_GetMetaEnum(void);
extern "C" int IG_GFX_TEXTURE_SOURCE_GetMetaEnum(void);
extern "C" int IG_GFX_TEXTURE_WRAP_GetMetaEnum(void);
extern "C" int IG_GFX_LIGHT_TYPE_GetMetaEnum(void);
extern "C" int IG_GFX_DRAW_GetMetaEnum(void);
extern "C" int IG_GFX_RENDERDESTINATION_TYPE_GetMetaEnum(void);
extern "C" int IG_GFX_STATISTIC_GetMetaEnum(void);
extern "C" void GfxLibrary_MarkRegistered(void);

extern "C" igMetaObject *igVisualContextCapabilityManager_GetMetaObject(void);
struct T { int word0; int references; };
extern "C" int g_igVisualContextCapabilityManager_vtable[4];

struct Obj {
    int *vt; int w0[1]; T *ref; int w1[1]; 
    inline void release() {
        T **self = &ref;
        if (self) {
            T *object = *self;
            if (object) {
                --object->references;
                if (((unsigned long long)(long long)object->references & 0x7fffffULL) == 0)
                    igObject_Destroy((igObject *)object);
            }
        }
    }
};

extern "C" int igVisualContextCapabilityManager_GetVTable(void);
extern "C" void igVisualContextCapabilityManager_EnsureRegistered(void);

extern "C" CallbackArray *igVisualContextCapabilityManager_Register(void);
extern "C" void igVisualContextCapabilityManager_GetMetaObjectFunction(void);

extern "C" void igVisualContextCapabilityManager_InitFields(void);
extern "C" int igVisualContextList_Create(int arg0);
extern "C" igMetaObject *igVisualContextList_GetMetaObject(void);
typedef struct { int *vt; int pad[7]; } Obj_149f30;
extern "C" int g_igVisualContextList_vtable[4];
extern "C" int igVisualContextList_GetVTable(void);
extern "C" void igVisualContextList_EnsureRegistered(void);

extern "C" CallbackArray *igVisualContextList_Register(void);
extern "C" void igVisualContextList_GetMetaObjectFunction(void);

/* Deleting destructor; the deletion flag is a signed short. */
typedef struct ObjectRefTarget { int word0; int references; } ObjectRefTarget;
typedef struct ObjectRefWord { ObjectRefTarget *value; } ObjectRefWord;

typedef struct S_ref { char pad4[4]; int f4; } S_ref;
union U { int vt; char b[48]; };
extern "C" int igVertexDataList_Create(int arg0);
extern "C" igMetaObject *igVertexDataList_GetOrCreateMetaObject(void);
extern "C" igMetaObject *igVertexDataList_GetMetaObject(void);
extern "C" int g_igVertexDataList_vtable[4];
union U_14b260 { int vt; char b[32]; };
extern "C" int igVertexDataList_GetVTable(void);
extern "C" void igVertexDataList_EnsureRegistered(void);

extern "C" CallbackArray *igVertexDataList_Register(void);
extern "C" void igVertexDataList_GetMetaObjectFunction(void);
extern "C" int IG_VERTEX_COMPONENT_TYPE_GetMetaEnum(void);
extern "C" int igVertexData_Create(int arg0);
extern "C" igMetaObject *igVertexData_GetMetaObject(void);
extern "C" int g_igVertexData_vtable[4];
extern "C" int igVertexData_GetVTable(void);
extern "C" void igVertexData_EnsureRegistered(void);
extern "C" CallbackArray *igVertexData_Register(void);
extern "C" void igVertexData_GetMetaObjectFunction(void);
extern "C" void igVertexData_InitFields(void);

extern "C" igMetaObject *igUserUCodeExt_GetMetaObject(void);
extern "C" void igUserUCodeExt_EnsureRegistered(void);
extern "C" igMetaObject *igContextExt_GetPublishedMetaObject(void);
extern "C" CallbackArray *igUserUCodeExt_Register(void);
extern "C" void igUserUCodeExt_GetMetaObjectFunction(void);
extern "C" int FUN_0014bc40(void);
extern "C" void FUN_0014bc50(void);
extern "C" void igPsx2UserUCodeExt_GetMetaObjectFunction(void);
extern "C" igMetaObject *igScissorExt_GetOrCreateMetaObject(void);
extern "C" igMetaObject *igScissorExt_GetMetaObject(void);
extern "C" void igScissorExt_EnsureRegistered(void);
extern "C" void igScissorExt_InitFields_0014bdb0(void);
extern "C" CallbackArray *igScissorExt_Register(void);
extern "C" void igScissorExt_GetMetaObjectFunction(void);
extern "C" void FUN_0014bdb0(void);
extern "C" void igPsx2ScissorExt_GetMetaObjectFunction(void);
extern "C" int IG_GFX_SPRITE_TYPE_GetMetaEnum(void);
extern "C" int IG_GFX_SPRITE_SIZE_SPACE_GetMetaEnum(void);
extern "C" igMetaObject *igPointSpriteExt_GetOrCreateMetaObject(void);
extern "C" igMetaObject *igPointSpriteExt_GetMetaObject(void);
extern "C" int g_igPointSpriteExt_vtable[4];
struct PointSpriteExtInstance { int *vt; int f4; int f8; int f12; int f16; int f20; int f24; int f28; char t[368]; };
extern "C" int igPointSpriteExt_GetVTable(void);
extern "C" int DAT_00527020[4];
extern "C" int DAT_00530a10[4];
struct S1 { char pad4[4]; int f4; };
struct O { int *vt; char pad4[4]; S1 *m8; char pad12[4]; S1 *m16; char pad20[4]; S1 *m24; };
extern "C" O *FUN_0014c440(O *arg0, short arg1);
struct O_14c580 { int *vt; char pad4[4]; S1 *m8; char pad12[4]; S1 *m16; };
extern "C" O_14c580 *FUN_0014c580(O_14c580 *arg0, short arg1);
extern "C" void igPointSpriteExt_EnsureRegistered(void);
extern "C" CallbackArray *igPointSpriteExt_Register(void);
extern "C" void igPointSpriteExt_GetMetaObjectFunction(void);
extern "C" void igPointSpriteExt_InitFields(void);
extern "C" void igPsx2PointSpriteExt_GetMetaObjectFunction(void);
extern "C" int IG_GFX_PARTICLE_ARRAY_LIFE_CONTROL_GetMetaEnum(void);
extern "C" igMetaObject *igParticleArray_GetOrCreateMetaObject(void);
extern "C" igMetaObject *igParticleArray_GetMetaObject(void);
struct Obj_14ca20 { int *vt; int w1; int w2; int w3; int w4; int w5; int w6; int w7; int w8; int w9; int w10; int w11; int w12; int w13; int w14; int w15; int w16; int w17; int w18; int w19; int w20; int w21; int w22; int w23; };
extern "C" void** FUN_00137260(void**, short);
extern "C" int g_igParticleArray_vtable[4];
extern "C" int igParticleArray_GetVTable(void);
extern "C" void **FUN_0014cc90(void **arg0, short arg1);
extern "C" ObjectRefWord *FUN_0014cd10(ObjectRefWord *self,int delete_storage);
extern "C" void FUN_0014cd90(void);
extern "C" void igParticleArray_GetMetaObjectFunction(void);
extern "C" void igParticleArray_InitFields(void);
extern "C" void igPsx2ParticleArray_GetMetaObjectFunction(void);
extern "C" int IG_GFX_PARTICLE_COORD_GetMetaEnum(void);
extern "C" int igParticleFormat_Create(int arg0);
extern "C" igMetaObject *igParticleFormat_GetOrCreateMetaObject(void);
extern "C" igMetaObject *igParticleFormat_GetMetaObject(void);
extern "C" int g_igParticleFormat_vtable[4];
struct Obj_14d150 { int *vt; char pad[44]; };
extern "C" int igParticleFormat_GetVTable(void);
extern "C" CallbackArray *igParticleFormat_Register(void);
extern "C" void igParticleFormat_GetMetaObjectFunction(void);
extern "C" int X0_0014d010[4];
extern "C" int X1_0014d010[4];
extern "C" int X2_0014d010[4];
extern "C" int X3_0014d010[4];
extern "C" int X4_0014d010[4];
extern "C" int X5_0014d010[4];
extern "C" int X6_0014d010[4];
extern "C" void igParticleFormat_InitFields(void);
extern "C" int TEXTURE_ARGUMENT_GetMetaEnum(void);
extern "C" int TEXTURE_STAGE_TYPE_GetMetaEnum(void);
extern "C" int TEXTURE_FUNCTION_TYPE_GetMetaEnum(void);
extern "C" igMetaObject *igMultiTextureExt_GetMetaObject(void);
extern "C" void igMultiTextureExt_EnsureRegistered(void);
extern "C" void igMultiTextureExt_InitFields_0014d650(void);
extern "C" CallbackArray *igMultiTextureExt_Register(void);
extern "C" void igMultiTextureExt_GetMetaObjectFunction(void);
extern "C" void FUN_0014d650(void);
extern "C" void igPsx2MultiTextureExt_GetMetaObjectFunction(void);
extern "C" igMetaObject *igLineWidthExt_GetMetaObject(void);
extern "C" void igLineWidthExt_EnsureRegistered(void);
extern "C" void thunk_igLineWidthExt_GetMetaObject_0014d750(void);
extern "C" CallbackArray *igLineWidthExt_Register(void);
extern "C" void igLineWidthExt_GetMetaObjectFunction(void);
extern "C" void igLineWidthExt_InitFields(void);
extern "C" igSmartPointer<igObject> *igSmartPointer_igObjectStringMap_Destruct(igSmartPointer<igObject> *self, short deleteFlag);
extern "C" int CONTEXT_TRACKABLE_GetMetaEnum(void);
extern "C" igMetaObject *igTrackedElementMetaField_GetMetaObject(void);

extern "C" int g_igTrackedElementMetaField_vtable[4];

union U_14e350 { int vt; char b[64]; };
extern "C" int igTrackedElementMetaField_GetVTable(void);

extern "C" CallbackArray *igTrackedElementMetaField_Register(void);
extern "C" void igTrackedElementMetaField_GetMetaObjectFunction(void);
extern "C" int FUN_0014e530(void);
typedef struct Q { char pad4[4]; int f4; char pad12[10]; short f18; } Q;
typedef struct R_14e540 { char pad[12]; int f12; } R_14e540;

extern "C" void FUN_0014e540(void);
extern "C" int Gap__Gfx__igTrackedElementMetaField__vfunc_25(void);
extern "C" void igTrackedElementMetaField_InitDefaults(igTrackedElementMetaField *self);

extern "C" void FUN_0014e630(int arg0);
extern "C" int igCustomStateFieldList_Create(int arg0);
extern "C" igMetaObject *igCustomStateFieldList_GetOrCreateMetaObject(void);
extern "C" igMetaObject *igCustomStateFieldList_GetMetaObject(void);
struct Obj_14ea10 { int *vt; char pad[28]; };
extern "C" int g_igCustomStateFieldList_vtable[4];
extern "C" int igCustomStateFieldList_GetVTable(void);
extern "C" void igCustomStateFieldList_EnsureRegistered(void);
extern "C" CallbackArray *igCustomStateFieldList_Register(void);
extern "C" void igCustomStateFieldList_GetMetaObjectFunction(void);
extern "C" struct igCustomStateFieldView *igCustomStateField_Create(int arg0);
extern "C" igMetaObject *igCustomStateField_GetMetaObject(void);
extern "C" int g_igCustomStateField_vtable[4];
union U_14eb70 { int vt; char b[32]; };
extern "C" int igCustomStateField_GetVTable(void);
extern "C" void igCustomStateField_EnsureRegistered(void);
extern "C" CallbackArray *igCustomStateField_Register(void);
extern "C" void igCustomStateField_GetMetaObjectFunction(void);
extern "C" void igCustomStateField_InitFields(void);
extern "C" int igCustomStateCollectionList_Create(int arg0);
extern "C" igMetaObject *igCustomStateCollectionList_GetOrCreateMetaObject(void);
extern "C" igMetaObject *igCustomStateCollectionList_GetMetaObject(void);
struct Obj_14eee0 { int *vt; char pad[28]; };
extern "C" int g_igCustomStateCollectionList_vtable[4];
extern "C" int igCustomStateCollectionList_GetVTable(void);
extern "C" void igCustomStateCollectionList_EnsureRegistered(void);
extern "C" CallbackArray *igCustomStateCollectionList_Register(void);
extern "C" void igCustomStateCollectionList_GetMetaObjectFunction(void);
extern "C" struct igCustomStateCollectionView *igCustomStateCollection_Create(int arg0);
extern "C" igMetaObject *igCustomStateCollection_GetMetaObject(void);
struct W { int *vt; int f[7]; };
extern "C" int g_igCustomStateCollection_vtable[4];
extern "C" int igCustomStateCollection_GetVTable(void);
extern "C" void igCustomStateCollection_EnsureRegistered(void);
extern "C" CallbackArray *igCustomStateCollection_Register(void);
extern "C" void igCustomStateCollection_GetMetaObjectFunction(void);
extern "C" void igCustomStateCollection_InitFields(void);
extern "C" igMetaObject *igCustomState_GetMetaObject(void);
extern "C" void igCustomState_EnsureRegistered(void);
extern "C" CallbackArray *igCustomState_Register(void);
extern "C" void igCustomState_GetMetaObjectFunction(void);
extern "C" igMetaObject *igDisableExt_GetOrCreateMetaObject(void);
extern "C" igMetaObject *igDisableExt_GetMetaObject(void);
extern "C" void igDisableExt_EnsureRegistered(void);
extern "C" void igDisableExt_SetAbstractProxy_0014f8a0(void);
extern "C" CallbackArray *igDisableExt_Register(void);
extern "C" void igDisableExt_GetMetaObjectFunction(void);
extern "C" void FUN_0014f8a0(void);
extern "C" void igPsx2DisableExt_GetMetaObjectFunction(void);
extern "C" igMetaObject *igDecalExt_GetMetaObject(void);
extern "C" void igDecalExt_EnsureRegistered(void);
extern "C" CallbackArray *igDecalExt_Register(void);
extern "C" void igDecalExt_GetMetaObjectFunction(void);
extern "C" void igDecalExt_InitFields(void);
extern "C" void igPsx2DecalExt_GetMetaObjectFunction(void);
extern "C" igMetaObject *igBlendEquationExt_GetOrCreateMetaObject(void);
extern "C" igMetaObject *igBlendEquationExt_GetMetaObject(void);
extern "C" void igBlendEquationExt_EnsureRegistered(void);
extern "C" CallbackArray *igBlendEquationExt_Register(void);
extern "C" void igBlendEquationExt_GetMetaObjectFunction(void);
extern "C" void igBlendEquationExt_InitFields(void);
extern "C" void igPsx2BlendEquationExt_GetMetaObjectFunction(void);

extern "C" int IG_GFX_CLEARRENDERDESTINATION_TYPE_PSX2_GetMetaEnum(void);
extern "C" int IG_GFX_CLIPPING_TYPE_PSX2_GetMetaEnum(void);
extern "C" int igPsx2LongList_Create(int arg0);
extern "C" int igPsx2LongList_GetOrCreateMetaObject(void);
extern "C" igMetaObject *igPsx2LongList_GetMetaObject(void);
struct Obj_1528a0 { int *vt; char pad[28]; };
extern "C" int g_igPsx2LongList_vtable[4];
extern "C" int igPsx2LongList_GetVTable(void);
extern "C" void igPsx2LongList_EnsureRegistered(void);

extern "C" void igPsx2LongList_InitFields_00152970(void);
extern "C" CallbackArray *igPsx2LongList_Register(void);
extern "C" void igPsx2LongList_GetMetaObjectFunction(void);
class DW4VC_84_1_152970 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual int vX(int); };
extern "C" void FUN_00152970(void);
extern "C" igMetaObject *igPsx2UserUCodeExt_GetMetaObject(void);
struct Obj_152a80 { int *vt; int w1; int w2; int w3; int w4; int w5; int w6; int w7; int w8; int w9; int w10; int w11; };
extern "C" int g_igPsx2UserUCodeExt_vtable[4];
extern "C" int igPsx2UserUCodeExt_GetVTable(void);
extern "C" int DAT_00526b70[4];
struct S_152b10 {
    void *f0;
    char pad0[4];
    void *f8;
    void *fC;
    void *f10;
};
extern "C" void *FUN_00152b10(struct S_152b10 *arg0, short arg1);
extern "C" ObjectRefWord *FUN_00152c10(ObjectRefWord *self,int delete_storage);
extern "C" void **FUN_00152c90(void **arg0, short arg1);
extern "C" void igPsx2UserUCodeExt_EnsureRegistered(void);
extern "C" igMetaObject *igUserUCodeExt_GetPublishedMetaObject(void);
extern "C" CallbackArray *igPsx2UserUCodeExt_Register(void);
extern "C" igMetaObject *FUN_00152da0(void);
extern "C" void igPsx2UserUCodeExt_InitFields(void);
extern "C" igMetaObject *igPsx2ScissorExt_GetOrCreateMetaObject(void);
extern "C" igMetaObject *igPsx2ScissorExt_GetMetaObject(void);
extern "C" int g_igPsx2ScissorExt_vtable[4];
extern "C" int igPsx2ScissorExt_GetVTable(void);
extern "C" void igPsx2ScissorExt_EnsureRegistered(void);
extern "C" igMetaObject *igScissorExt_GetPublishedMetaObject(void);
extern "C" CallbackArray *igPsx2ScissorExt_Register(void);
extern "C" igMetaObject *igScissorExt_GetPublishedMetaObject(void);
extern "C" void igPsx2ScissorExt_InitFields(void);
extern "C" igMetaObject *igPsx2PointSpriteExt_GetMetaObject(void);
extern "C" int g_igPsx2PointSpriteExt_vtable[4];
struct O_1531c0 { int vt; int f4; int f8; int f12; int f16; int f20; int f24; int f28; char t[368]; };
extern "C" int igPsx2PointSpriteExt_GetVTable(void);
extern "C" void igPsx2PointSpriteExt_EnsureRegistered(void);
extern "C" igMetaObject *igPointSpriteExt_GetPublishedMetaObject(void);
extern "C" CallbackArray *igPsx2PointSpriteExt_Register(void);
extern "C" igMetaObject *igPointSpriteExt_GetPublishedMetaObject(void);
extern "C" void igPsx2PointSpriteExt_InitFields(void);
extern "C" igMetaObject *igPsx2ParticleArray_GetMetaObject(void);
extern "C" int g_igPsx2ParticleArray_vtable[4];
union U_1533f0 { int vt; char b[128]; };
extern "C" int igPsx2ParticleArray_GetVTable(void);
extern "C" void igPsx2ParticleArray_EnsureRegistered(void);
extern "C" CallbackArray *igPsx2ParticleArray_Register(void);
extern "C" igMetaObject *igParticleArray_GetPublishedMetaObject(void);
extern "C" void igPsx2ParticleArray_InitFields(void);
extern "C" int BLENDING_FUNCTION_ALPHA_PSX2_GetMetaEnum(void);
extern "C" int BLENDING_FUNCTION_COLOR_PSX2_GetMetaEnum(void);
extern "C" int TEXTURE_FUNCTION_PSX2_GetMetaEnum(void);
extern "C" igMetaObject *igPsx2MultiTextureExt_GetMetaObject(void);
extern "C" int g_igPsx2MultiTextureExt_vtable[4];
struct Obj_153740 {
    int *vt; int w0; T *r1; int w1; T *r2; int t[8];
    inline void rel(T **self) {
        if (self) {
            T *object = *self;
            if (object) {
                --object->references;
                if (((unsigned long long)(long long)object->references & 0x7fffffULL) == 0)
                    igObject_Destroy((igObject *)object);
            }
        }
    }
};
extern "C" int igPsx2MultiTextureExt_GetVTable(void);
extern "C" void igPsx2MultiTextureExt_EnsureRegistered(void);
extern "C" igMetaObject *igMultiTextureExt_GetPublishedMetaObject(void);
extern "C" CallbackArray *igPsx2MultiTextureExt_Register(void);
extern "C" int FUN_001538b0(void);
extern "C" void igPsx2MultiTextureExt_InitFields(void);
extern "C" igMetaObject *igPsx2DisableExt_GetMetaObject(void);
extern "C" int g_igPsx2DisableExt_vtable[4];
union U_153f60 { int vt; char b[32]; };
extern "C" int igPsx2DisableExt_GetVTable(void);
extern "C" void igPsx2DisableExt_EnsureRegistered(void);
extern "C" igMetaObject *igDisableExt_GetPublishedMetaObject(void);
extern "C" CallbackArray *igPsx2DisableExt_Register(void);
extern "C" igMetaObject *igDisableExt_GetPublishedMetaObject(void);
extern "C" void igPsx2DisableExt_InitFields(void);
extern "C" igMetaObject *igPsx2DecalExt_GetMetaObject(void);
extern "C" int g_igPsx2DecalExt_vtable[4];
union U_1541d0 { int vt; int w[5]; char b[20]; };
extern "C" int igPsx2DecalExt_GetVTable(void);
extern "C" void igPsx2DecalExt_EnsureRegistered(void);
extern "C" igMetaObject *igDecalExt_GetPublishedMetaObject(void);
extern "C" CallbackArray *igPsx2DecalExt_Register(void);
extern "C" int FUN_00154340(void);
extern "C" void igPsx2DecalExt_InitFields(void);
extern "C" igMetaObject *igPsx2BlendEquationExt_GetMetaObject(void);
extern "C" int g_igPsx2BlendEquationExt_vtable[4];
union U_154630 { int vt; int w[9]; char b[36]; };
extern "C" int igPsx2BlendEquationExt_GetVTable(void);
extern "C" void igPsx2BlendEquationExt_EnsureRegistered(void);
extern "C" igMetaObject *igBlendEquationExt_GetPublishedMetaObject(void);
extern "C" CallbackArray *igPsx2BlendEquationExt_Register(void);
extern "C" igMetaObject *igBlendEquationExt_GetPublishedMetaObject(void);
extern "C" void igPsx2BlendEquationExt_InitFields(void);

extern "C" int text_igImageDirectory[4];

extern "C" int igMetaField_GetMeta(void);

/* `name` in lower case without its underscores, as the custom states are looked up. */
extern "C" igStringRef igVisualContext_NormalizeStateName(const char *name);
extern "C" void *igObject_GetMetaObject_Virtual(void);
struct igCustomStateCollectionView : public Gap::Core::igObjectList {
    igStringRef _name;
    unsigned int _flags;
    void setName(const char *name) { _name = name; }
};
struct igCustomStateFieldView : public Gap::Core::igNamedObject {
    unsigned int _stateCollectionHandle;
    igSmartPointer<Gap::Core::igMetaField> _stateField;
};
typedef struct Obj_155c00 { int vt; int refs; int pad; int id; } Obj_155c00;
typedef struct List { int vt; int r; int count; int cap; Obj_155c00 **data; } List;
struct NamedValue { const char *name; int value; };
extern "C" int igImage_ScaleCoordinate(int arg0, int arg1, float fparg0);
static inline igMemoryPoolView *poolOf(igObject *object, const igMemoryPoolHandle &handle) {
    igMemoryPoolView *pool = ((Gap::Core::igObject *)object)->getMemoryPool();
    return (g_useOwnerAllocator != 0) ? pool : Memory_GetAllocatorBySelector(handle);
}
static inline igMemoryPoolView *poolOf(const Gap::Core::igObject *object, const igMemoryPoolHandle &handle) {
    igMemoryPoolView *pool = object->getMemoryPool();
    return (g_useOwnerAllocator != 0) ? pool : Memory_GetAllocatorBySelector(handle);
}

struct ImageBlock16 { long long low; long long high; };
/* Copies a compressed image's 16-byte blocks into tile order (2x2 groups of blocks, the lower row's halves
 * swapped), for igImage::makeTiledFormat. */
extern "C" void igImage_MakeTiledCompressedFormat(const Gap::Gfx::igImage *self, ImageBlock16 *out);

/* Clears `record`; the second corner's texture coordinates become (1, 1). */
extern "C" void igParticleRecord_Reset(igParticleRecord *record);
extern "C" int igParticleArray_AppendParticle(igParticleArrayDispatchView *self, const igParticleRecord *particle);
extern "C" void igParticleArray_SetParticle(igParticleArrayDispatchView *self, const igParticleRecord *particle, unsigned int index);
/* The vector assignments a particle copy calls. */
extern "C" igVec2f *FUN_0015b7d0(igVec2f *self, const igVec2f *vector);
extern "C" igVec4f *FUN_0015b7f0(igVec4f *self, const igVec4f *vector);
extern "C" igVec3f *FUN_0015b820(igVec3f *self, const igVec3f *vector);
extern "C" igParticleRecord *igParticleArray_GetParticle(igParticleArrayDispatchView *self, unsigned int index);
extern "C" void igParticleArray_CommitParticle(igParticleArrayDispatchView *self);
extern "C" bool igParticleArray_ComputeParticleTime(igParticleArrayDispatchView *self, const igVec2f &lifetime, float *time);

extern "C" void igParticleArray_SetPrimLengthArray(igParticleArrayDispatchView *self, Gap::Gfx::igPrimLengthArray *lengthArray, int num, int offset);

extern "C" igParticleFormat *igParticleArray_GetParticleFormat(igParticleArrayDispatchView *self);
extern "C" unsigned int igParticleArray_GetMaxNum(igParticleArrayDispatchView *self);
extern "C" void igParticleArray_SetTimeControlState(igParticleArrayDispatchView *self, int state);
extern "C" void igParticleArray_ReleaseDefaults(igParticleArrayDispatchView *self);
extern "C" void igParticleArray_UserPostLoad(igParticleArrayDispatchView *self);
extern "C" void igParticleArray_ReleaseContext(igParticleArrayDispatchView *self);
struct OO;
struct S4d0;
extern "C" int FUN_00190d80(void*,float*,int);
extern "C" int FUN_00191860(void*,float,float,float,float,float,float);
extern "C" int FUN_00192510(void*,float*,float*,float*,float*,float*,float*);

union Ref_15cb50 { int w; struct { unsigned cnt:23; unsigned f:9; } b; };
struct Rc_15cb50 { int vt; Ref_15cb50 u; };
struct V2 { int a; int b; };
struct Inner { char p0[60]; int f60; int f64; char p1[8]; int f76; };
class Obj2 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual int v96(int *, int, int, int); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual int v200(int, int, V2 *); Ref_15cb50 u; Inner *f8;};
class Al { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual void d49(); virtual void d50(); virtual void d51(); virtual int v216(int); };
struct A1 { int vt; Ref_15cb50 u; char p0[16]; Al *f24; };
class O_15cb50 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual int v168(int, int, V2 *); char p0[20]; Obj2 *f24;};
class DW4VC_244_0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual void d49(); virtual void d50(); virtual void d51(); virtual void d52(); virtual void d53(); virtual void d54(); virtual void d55(); virtual void d56(); virtual void d57(); virtual void d58(); virtual int vX(); };
class DW4VC_812_2 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual void d49(); virtual void d50(); virtual void d51(); virtual void d52(); virtual void d53(); virtual void d54(); virtual void d55(); virtual void d56(); virtual void d57(); virtual void d58(); virtual void d59(); virtual void d60(); virtual void d61(); virtual void d62(); virtual void d63(); virtual void d64(); virtual void d65(); virtual void d66(); virtual void d67(); virtual void d68(); virtual void d69(); virtual void d70(); virtual void d71(); virtual void d72(); virtual void d73(); virtual void d74(); virtual void d75(); virtual void d76(); virtual void d77(); virtual void d78(); virtual void d79(); virtual void d80(); virtual void d81(); virtual void d82(); virtual void d83(); virtual void d84(); virtual void d85(); virtual void d86(); virtual void d87(); virtual void d88(); virtual void d89(); virtual void d90(); virtual void d91(); virtual void d92(); virtual void d93(); virtual void d94(); virtual void d95(); virtual void d96(); virtual void d97(); virtual void d98(); virtual void d99(); virtual void d100(); virtual void d101(); virtual void d102(); virtual void d103(); virtual void d104(); virtual void d105(); virtual void d106(); virtual void d107(); virtual void d108(); virtual void d109(); virtual void d110(); virtual void d111(); virtual void d112(); virtual void d113(); virtual void d114(); virtual void d115(); virtual void d116(); virtual void d117(); virtual void d118(); virtual void d119(); virtual void d120(); virtual void d121(); virtual void d122(); virtual void d123(); virtual void d124(); virtual void d125(); virtual void d126(); virtual void d127(); virtual void d128(); virtual void d129(); virtual void d130(); virtual void d131(); virtual void d132(); virtual void d133(); virtual void d134(); virtual void d135(); virtual void d136(); virtual void d137(); virtual void d138(); virtual void d139(); virtual void d140(); virtual void d141(); virtual void d142(); virtual void d143(); virtual void d144(); virtual void d145(); virtual void d146(); virtual void d147(); virtual void d148(); virtual void d149(); virtual void d150(); virtual void d151(); virtual void d152(); virtual void d153(); virtual void d154(); virtual void d155(); virtual void d156(); virtual void d157(); virtual void d158(); virtual void d159(); virtual void d160(); virtual void d161(); virtual void d162(); virtual void d163(); virtual void d164(); virtual void d165(); virtual void d166(); virtual void d167(); virtual void d168(); virtual void d169(); virtual void d170(); virtual void d171(); virtual void d172(); virtual void d173(); virtual void d174(); virtual void d175(); virtual void d176(); virtual void d177(); virtual void d178(); virtual void d179(); virtual void d180(); virtual void d181(); virtual void d182(); virtual void d183(); virtual void d184(); virtual void d185(); virtual void d186(); virtual void d187(); virtual void d188(); virtual void d189(); virtual void d190(); virtual void d191(); virtual void d192(); virtual void d193(); virtual void d194(); virtual void d195(); virtual void d196(); virtual void d197(); virtual void d198(); virtual void d199(); virtual void d200(); virtual int vX(int, char *); };
class DW4VC_832_2 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual void d49(); virtual void d50(); virtual void d51(); virtual void d52(); virtual void d53(); virtual void d54(); virtual void d55(); virtual void d56(); virtual void d57(); virtual void d58(); virtual void d59(); virtual void d60(); virtual void d61(); virtual void d62(); virtual void d63(); virtual void d64(); virtual void d65(); virtual void d66(); virtual void d67(); virtual void d68(); virtual void d69(); virtual void d70(); virtual void d71(); virtual void d72(); virtual void d73(); virtual void d74(); virtual void d75(); virtual void d76(); virtual void d77(); virtual void d78(); virtual void d79(); virtual void d80(); virtual void d81(); virtual void d82(); virtual void d83(); virtual void d84(); virtual void d85(); virtual void d86(); virtual void d87(); virtual void d88(); virtual void d89(); virtual void d90(); virtual void d91(); virtual void d92(); virtual void d93(); virtual void d94(); virtual void d95(); virtual void d96(); virtual void d97(); virtual void d98(); virtual void d99(); virtual void d100(); virtual void d101(); virtual void d102(); virtual void d103(); virtual void d104(); virtual void d105(); virtual void d106(); virtual void d107(); virtual void d108(); virtual void d109(); virtual void d110(); virtual void d111(); virtual void d112(); virtual void d113(); virtual void d114(); virtual void d115(); virtual void d116(); virtual void d117(); virtual void d118(); virtual void d119(); virtual void d120(); virtual void d121(); virtual void d122(); virtual void d123(); virtual void d124(); virtual void d125(); virtual void d126(); virtual void d127(); virtual void d128(); virtual void d129(); virtual void d130(); virtual void d131(); virtual void d132(); virtual void d133(); virtual void d134(); virtual void d135(); virtual void d136(); virtual void d137(); virtual void d138(); virtual void d139(); virtual void d140(); virtual void d141(); virtual void d142(); virtual void d143(); virtual void d144(); virtual void d145(); virtual void d146(); virtual void d147(); virtual void d148(); virtual void d149(); virtual void d150(); virtual void d151(); virtual void d152(); virtual void d153(); virtual void d154(); virtual void d155(); virtual void d156(); virtual void d157(); virtual void d158(); virtual void d159(); virtual void d160(); virtual void d161(); virtual void d162(); virtual void d163(); virtual void d164(); virtual void d165(); virtual void d166(); virtual void d167(); virtual void d168(); virtual void d169(); virtual void d170(); virtual void d171(); virtual void d172(); virtual void d173(); virtual void d174(); virtual void d175(); virtual void d176(); virtual void d177(); virtual void d178(); virtual void d179(); virtual void d180(); virtual void d181(); virtual void d182(); virtual void d183(); virtual void d184(); virtual void d185(); virtual void d186(); virtual void d187(); virtual void d188(); virtual void d189(); virtual void d190(); virtual void d191(); virtual void d192(); virtual void d193(); virtual void d194(); virtual void d195(); virtual void d196(); virtual void d197(); virtual void d198(); virtual void d199(); virtual void d200(); virtual void d201(); virtual void d202(); virtual void d203(); virtual void d204(); virtual void d205(); virtual int vX(int, char *); };
struct RR { int w0; int rc; };
struct OO { char pad[20]; void *f20; RR *f24; int pad3; char f32; char pad2[3]; int f36; char buf[512]; };
typedef struct R_15cb50 { int w0; int refs; } R_15cb50;
class DW4VC_812 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual void d49(); virtual void d50(); virtual void d51(); virtual void d52(); virtual void d53(); virtual void d54(); virtual void d55(); virtual void d56(); virtual void d57(); virtual void d58(); virtual void d59(); virtual void d60(); virtual void d61(); virtual void d62(); virtual void d63(); virtual void d64(); virtual void d65(); virtual void d66(); virtual void d67(); virtual void d68(); virtual void d69(); virtual void d70(); virtual void d71(); virtual void d72(); virtual void d73(); virtual void d74(); virtual void d75(); virtual void d76(); virtual void d77(); virtual void d78(); virtual void d79(); virtual void d80(); virtual void d81(); virtual void d82(); virtual void d83(); virtual void d84(); virtual void d85(); virtual void d86(); virtual void d87(); virtual void d88(); virtual void d89(); virtual void d90(); virtual void d91(); virtual void d92(); virtual void d93(); virtual void d94(); virtual void d95(); virtual void d96(); virtual void d97(); virtual void d98(); virtual void d99(); virtual void d100(); virtual void d101(); virtual void d102(); virtual void d103(); virtual void d104(); virtual void d105(); virtual void d106(); virtual void d107(); virtual void d108(); virtual void d109(); virtual void d110(); virtual void d111(); virtual void d112(); virtual void d113(); virtual void d114(); virtual void d115(); virtual void d116(); virtual void d117(); virtual void d118(); virtual void d119(); virtual void d120(); virtual void d121(); virtual void d122(); virtual void d123(); virtual void d124(); virtual void d125(); virtual void d126(); virtual void d127(); virtual void d128(); virtual void d129(); virtual void d130(); virtual void d131(); virtual void d132(); virtual void d133(); virtual void d134(); virtual void d135(); virtual void d136(); virtual void d137(); virtual void d138(); virtual void d139(); virtual void d140(); virtual void d141(); virtual void d142(); virtual void d143(); virtual void d144(); virtual void d145(); virtual void d146(); virtual void d147(); virtual void d148(); virtual void d149(); virtual void d150(); virtual void d151(); virtual void d152(); virtual void d153(); virtual void d154(); virtual void d155(); virtual void d156(); virtual void d157(); virtual void d158(); virtual void d159(); virtual void d160(); virtual void d161(); virtual void d162(); virtual void d163(); virtual void d164(); virtual void d165(); virtual void d166(); virtual void d167(); virtual void d168(); virtual void d169(); virtual void d170(); virtual void d171(); virtual void d172(); virtual void d173(); virtual void d174(); virtual void d175(); virtual void d176(); virtual void d177(); virtual void d178(); virtual void d179(); virtual void d180(); virtual void d181(); virtual void d182(); virtual void d183(); virtual void d184(); virtual void d185(); virtual void d186(); virtual void d187(); virtual void d188(); virtual void d189(); virtual void d190(); virtual void d191(); virtual void d192(); virtual void d193(); virtual void d194(); virtual void d195(); virtual void d196(); virtual void d197(); virtual void d198(); virtual void d199(); virtual void d200(); virtual int vX(int, char *); };
struct Y { char pad0[20]; DW4VC_812 *dev; R_15cb50 *obj; char pad1[4]; unsigned char b32; char pad2[3]; int w36; };
struct V_15cb50 {
  virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
  virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
  virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
  virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39();
  virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47();
  virtual int v48();
  virtual void d49(); virtual void d50();
  virtual void v51(int, int *, int *);
};
struct S4d0 {
  char p0[20]; V_15cb50 *o;
  char p1[272];
  float m[16];
  int w, h;
  float nl, nr, nb, nt, nn, nf;
};
class V164 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual int vX(int, int); };
struct S740 { char pad24[24]; V164 *f24; };
class V168 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual int vX(int, int); };
struct S7c0 { char pad24[24]; V168 *f24; };
class igPointSpriteVertexArrayView {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31();
    virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39();
    virtual void d40();
    virtual void vfunc_41(unsigned int index);
    virtual void vfunc_42(unsigned int index);
    virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual void d49(); virtual void d50();
    virtual void vfunc_51(unsigned int index, float value);
    virtual void d52();
    virtual void setPointSize2(unsigned int index, igVec2f size);
    virtual void d54();
    virtual void vfunc_55();
    virtual void vfunc_56();
};
class igPointSpriteExtView {
public:
    int _vtable;
    unsigned int _refCount;
    char _pad8[16];
    igPointSpriteVertexArrayView *_vertexArray;
};
class T_15cb50 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual int m200(int, int, ...); virtual int m204(int, int, ...); };
struct O880 { char pad24[24]; T_15cb50 *p; };
class DW4VC_204_2 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual int vX(int, int); };
class DW4VC_208_2 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual void d49(); virtual int vX(int, int); };
extern "C" void igPointSpriteExt_SetContext(int a0, int a1);
extern "C" int igPointSpriteExt_ConfigureVertexArray(O_15cb50 *arg0, A1 *arg1, int *arg2, unsigned int arg3, int arg4);
extern "C" void igPointSpriteExt_BeginSprites(OO *arg0);
extern "C" void igPointSpriteExt_EndSprites(Y *arg0);
extern "C" void FUN_0015d050(void *arg0, int dummy1, void *arg2);
extern "C" void FUN_0015d070(igPointSpriteExt *arg0, int arg1, void *arg2);
extern "C" void FUN_0015d0a0(igPointSpriteExt *arg0, int arg1, void *arg2);
extern "C" void FUN_0015d4d0(S4d0 *s);
extern "C" void igPointSpriteExt_SetPosition(void *arg0, int arg1, void *arg2);
extern "C" void igPointSpriteExt_GetPosition(igPsx2PointSpriteExt *arg0, int arg1, void *arg2);
extern "C" void igPointSpriteExt_SetColorPacked(S740 *arg0, int arg1, int arg2);
extern "C" void igPointSpriteExt_SetColor(S7c0 *arg0, int arg1, int arg2);
extern "C" void igPointSpriteExt_GetColorPacked(igPointSpriteExtView *self, unsigned int index);
extern "C" void igPointSpriteExt_GetColor(igPointSpriteExtView *self, unsigned int index);
extern "C" void igPointSpriteExt_SetTextureCoord(O880 *arg0, int arg1, int arg2, float *arg3);
extern "C" void igPointSpriteExt_GetTextureCoord(igPointSpriteExt *self, int arg1, int arg2);
extern "C" void igPointSpriteExt_GetTextureCoordPointer(igPointSpriteExt *self, int arg1, int arg2);
extern "C" void igPointSpriteExt_SetRadian(igPointSpriteExtView *self);
extern "C" void igPointSpriteExt_GetRadian(igPointSpriteExtView *self);
extern "C" int igVertexArray1_1_CountBits(unsigned int v);
extern "C" igVertexFormat igVertexArray1_1_GetFormatFromType(unsigned int vtype);
/* Copies vertex `srcIndex` of `src` to vertex `dstIndex` of `dst`, for the arrays `format` names. */
extern "C" void igVertexArray1_1_CopyVertex(Gap::Gfx::igVertexArray *dst, unsigned int dstIndex, const Gap::Gfx::igVertexArray *src, unsigned int srcIndex, const igVertexFormat &format);
extern "C" int igParticleArray_Configure(igParticleArrayDispatchView *self, igParticleFormat *format, unsigned int maxNum, Gap::Gfx::igVisualContext *context, float lifeStart, float lifeEnd);
extern "C" void igParticleArray_WriteConstantAttributes(igParticleArrayDispatchView *self);
extern "C" void igParticleArray_WriteParticles(igParticleArrayDispatchView *self, int checkLife, int written);
/* Picks the routine that writes the array's particles into its vertex array, from how the particle format moves
 * each attribute and from the vertex format. */
extern "C" void igParticleArray_SelectUpdateFunction(igParticleArrayDispatchView *self, const igVertexFormat &format);
typedef struct L { int p0,p4; int n; int p12; int *data; } L;
/* Vertex-data lookups: by component type and index, and with a user ID. */
extern "C" igVertexData *igVertexDataList_FindVertexData(igVertexDataList *list, int type, unsigned int index);
extern "C" igVertexData *igVertexDataList_FindVertexDataByUserID(igVertexDataList *list, int type, int userID, int index);

/* compressVertexData's fixed-point conversions: `value` with `fractionBits` fraction bits, and back (integer part). */
extern "C" int igVertexArray2Helper_FloatToFixedPoint(float value, unsigned int fractionBits);
extern "C" float igVertexArray2Helper_FixedPointToFloat(int value, int fractionBits);
extern "C" ObjectRefWord *igSmartPointer_igUnsignedShortList_Destruct(ObjectRefWord *self,int delete_storage);
extern "C" int *igVertexArray2_GetPositionListMetas(void);
extern "C" int *igVertexArray2_GetColorListMetas(void);
extern "C" int *igVertexArray2_GetNormalListMetas(void);
extern "C" int *igVertexArray2_GetTexCoordListMetas(void);
extern "C" int *igVertexArray2_GetWeightListMetas(void);
extern "C" int *igVertexArray2_GetIndexListMetas(void);
extern "C" int *igVertexArray2_GetBinormalListMetas(void);
extern "C" int *igVertexArray2_GetTangentListMetas(void);
extern "C" int *igVertexArray2_GetSizeListMetas(void);
extern "C" int *igVertexArray2_GetCustomListMetas(void);
/* The metaobjects custom vertex data may hold: none. */
extern "C" int g_customListMetaObjects[4];
/* The shared-pool globals are declared as 4-element arrays so they stay out of small data (lui/lw
 * addressing). Each arm of the pool fill stores the slot itself (the store is duplicated). */

/* igObjectSlotView is a local view of igObject that adds the one virtual the manager calls. The 23-bit
 * reference count lives in the word at +4 (decrement, then destroy when the masked count reaches zero).
 * The 29 dummy virtuals place vfunc_29 at vtable byte +124 = +0x08 + 4*29 (MWCC puts two header words
 * ahead of the slots). */

class igObjectSlotView {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28();
    virtual void vfunc_29();
    unsigned int _refCount; /* +4: 23-bit reference count, flags above it */
    /* the kit's static ref/release, forwarding to Gap::Core::igObject's members as the flat igObject's do */
    static inline void release(igObjectSlotView *obj) { if (obj != 0) ((const Gap::Core::igObject *)obj)->release(); }
    static inline void ref(igObjectSlotView *obj) { if (obj != 0) ((const Gap::Core::igObject *)obj)->ref(); }
};
static inline void igObject_Destroy(igObjectSlotView *object) { igObject_Destroy((igObject *)object); }
typedef igTDataList<Gap::Gfx::igVisualContext *> LiveContextList;
/* The visual contexts alive, whose index in the list is their _contextIndex. */
extern "C" LiveContextList *g_visualContexts;

/* updateFrameRateDisplay's running figures, restarted each time it prints them. */
extern "C" float g_minFrameTime;
extern "C" float g_maxFrameTime;
extern "C" float g_frameRateTime;
extern "C" float g_frameRateDrawTime;
extern "C" int g_frameRateFrameCount;
extern "C" float g_framesPerSecond;
extern "C" float g_averageDrawMilliseconds;
extern "C" char g_frameRateText[];

extern "C" igSmartPointer<igObject> igVertexArray2_GetInternalBuffer(Gap::Gfx::igVertexArray2 *array);
/* Dummy class: igVisualContext virtual at vtable byte offset 148. */
class VisualContextQuerySlot {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14();
    virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24();
    virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
    virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34();
    virtual int Query();
};
extern "C" int Gap__Gfx__igVisualContextCapabilityManager__vfunc_23(igVisualContextCapabilityManager *self);
/* The object whose memory pool libpng's callbacks allocate from. */
extern "C" Gap::Core::igObject *g_pngMemoryOwner;
extern "C" void *pngAllocate(png_structp png, png_size_t size);
extern "C" void pngFree(png_structp png, void *storage);
extern "C" void pngRead(png_structp png, png_bytep data, png_size_t length);
extern "C" void pngError(png_structp png, png_const_charp message);
extern "C" void pngWarning(png_structp png, png_const_charp message);
extern "C" void pngRowTransform(png_structp png_ptr, png_row_infop row_info, png_bytep data);

/* igTgaLoader's classification of a file: its kind (0 unsupported) by the header's image type and the bytes per
 * pixel, and by kind the flags 1 (colour-mapped), 2 (run-length encoded) and 4 (grey). */
extern "C" unsigned char g_tgaImageKinds[12][4];
extern "C" unsigned char g_tgaKindFlags[13];
/* A five-bit colour component scaled to eight bits. */
extern "C" unsigned char g_tgaExpand5To8[32];
#define MIN(a,b) ((a) < (b) ? (a) : (b))
extern "C" void igPsx2ClutRecord_Reset(igPsx2ClutRecord *record);

extern "C" void Gap__Gfx__igPsx2DisableExt__vfunc_29(igPsx2DisableExt *self, int arg1);
extern "C" int Gap__Gfx__igPsx2DisableExt__vfunc_30(void *self, unsigned int ext);
extern "C" void Gap__Gfx__igPsx2DisableExt__vfunc_31(int arg0, unsigned int arg1, char arg2);

typedef struct Obj_16e180 { char pad[24]; int f24; } Obj_16e180;
extern "C" void Gap__Gfx__igPsx2BlendEquationExt__vfunc_29(Obj_16e180 *arg0, int arg1);

class igBlendContextView {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31();
    virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39();
    virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47();
    virtual void d48(); virtual void d49(); virtual void d50(); virtual void d51(); virtual void d52(); virtual void d53(); virtual void d54(); virtual void d55();
    virtual void d56(); virtual void d57(); virtual void d58(); virtual void d59(); virtual void d60(); virtual void d61(); virtual void d62(); virtual void d63();
    virtual void d64(); virtual void d65(); virtual void d66(); virtual void d67(); virtual void d68(); virtual void d69(); virtual void d70(); virtual void d71();
    virtual void d72(); virtual void d73(); virtual void d74(); virtual void d75(); virtual void d76(); virtual void d77(); virtual void d78(); virtual void d79();
    virtual void d80(); virtual void d81(); virtual void d82(); virtual void d83(); virtual void d84(); virtual void d85(); virtual void d86(); virtual void d87();
    virtual void d88(); virtual void d89(); virtual void d90(); virtual void d91(); virtual void d92(); virtual void d93(); virtual void d94(); virtual void d95();
    virtual void d96(); virtual void d97(); virtual void d98(); virtual void d99(); virtual void d100(); virtual void d101(); virtual void d102(); virtual void d103();
    virtual void d104(); virtual void d105(); virtual void d106(); virtual void d107(); virtual void d108(); virtual void d109(); virtual void d110(); virtual void d111();
    virtual void d112(); virtual void d113(); virtual void d114(); virtual void d115(); virtual void d116(); virtual void d117(); virtual void d118(); virtual void d119();
    virtual void d120(); virtual void d121(); virtual void d122(); virtual void d123(); virtual void d124(); virtual void d125(); virtual void d126(); virtual void d127();
    virtual void d128(); virtual void d129(); virtual void d130(); virtual void d131(); virtual void d132(); virtual void d133(); virtual void d134(); virtual void d135();
    virtual void d136(); virtual void d137(); virtual void d138(); virtual void d139(); virtual void d140(); virtual void d141(); virtual void d142(); virtual void d143();
    virtual void d144(); virtual void d145(); virtual void d146(); virtual void d147(); virtual void d148(); virtual void d149(); virtual void d150(); virtual void d151();
    virtual void d152(); virtual int getBlendSource(); virtual void d154(); virtual int getBlendDestination();
};
extern "C" void Gap__Gfx__igPsx2BlendEquationExt__vfunc_30(igPsx2BlendEquationExt *ext);
extern "C" void Gap__Gfx__igPsx2DecalExt__vfunc_29(igPsx2DecalExt *self, int context);

extern "C" void Gap__Gfx__igPsx2DecalExt__vfunc_30(igPsx2DecalExt *self, int arg1);
typedef struct ImagePalette {
    char pad0[12];
    int lastIndex;
    char pad10[4];
    unsigned int *colors;
    char pad18[4];
    unsigned char used;
} ImagePalette;
extern "C" void Gap__Gfx__igPsx2MultiTextureExt__vfunc_29(igPsx2MultiTextureExt *self, int context);
extern "C" int DAT_004df5e0[];
extern "C" void Gap__Gfx__igPsx2MultiTextureExt__vfunc_30(igPsx2MultiTextureExt *self, int unit, int, int mode);
extern "C" void Gap__Gfx__igPsx2MultiTextureExt__vfunc_31(int a0, int a1, int a2, int a3);
extern "C" void Gap__Gfx__igPsx2MultiTextureExt__vfunc_32(void);
typedef struct A_16fea0 { char p[24]; unsigned int f24; unsigned char f28; char p1[3]; int f32; int f36; int f40; int f44; unsigned char f48; } A_16fea0;
extern "C" void FUN_0016fea0(A_16fea0 *arg0, int arg1, int arg2, int arg3);
extern "C" void Gap__Gfx__igPsx2ScissorExt__vfunc_29(igPsx2ScissorExt *self, int context);
class A_1700f0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void vX(int, int, int, int); };
class B_1700f0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual void d49(); virtual void d50(); virtual void d51(); virtual void d52(); virtual void d53(); virtual void d54(); virtual void d55(); virtual void d56(); virtual void d57(); virtual void d58(); virtual void d59(); virtual void d60(); virtual void d61(); virtual void d62(); virtual void d63(); virtual void d64(); virtual void d65(); virtual void d66(); virtual void d67(); virtual void d68(); virtual void d69(); virtual void d70(); virtual void d71(); virtual void d72(); virtual void d73(); virtual void d74(); virtual void d75(); virtual void d76(); virtual void d77(); virtual void d78(); virtual void d79(); virtual void d80(); virtual void d81(); virtual void d82(); virtual void d83(); virtual void d84(); virtual void d85(); virtual void d86(); virtual void d87(); virtual void d88(); virtual void d89(); virtual void d90(); virtual void d91(); virtual void d92(); virtual void d93(); virtual void d94(); virtual void d95(); virtual void d96(); virtual void d97(); virtual void d98(); virtual void d99(); virtual void d100(); virtual void d101(); virtual void d102(); virtual void d103(); virtual void d104(); virtual void d105(); virtual void d106(); virtual void d107(); virtual void d108(); virtual void d109(); virtual void d110(); virtual void d111(); virtual void d112(); virtual void d113(); virtual void d114(); virtual void d115(); virtual void d116(); virtual void d117(); virtual void d118(); virtual void d119(); virtual void d120(); virtual void d121(); virtual void d122(); virtual void d123(); virtual void d124(); virtual void d125(); virtual void d126(); virtual void d127(); virtual void d128(); virtual void d129(); virtual void d130(); virtual void d131(); virtual void d132(); virtual void d133(); virtual void d134(); virtual void d135(); virtual void d136(); virtual void d137(); virtual void d138(); virtual void d139(); virtual void d140(); virtual void d141(); virtual void d142(); virtual void d143(); virtual void d144(); virtual void d145(); virtual void d146(); virtual void d147(); virtual void d148(); virtual void d149(); virtual void d150(); virtual void d151(); virtual void d152(); virtual void d153(); virtual void d154(); virtual void d155(); virtual void d156(); virtual void d157(); virtual void d158(); virtual void d159(); virtual void d160(); virtual void d161(); virtual void d162(); virtual void d163(); virtual void d164(); virtual void d165(); virtual void d166(); virtual void d167(); virtual void d168(); virtual void d169(); virtual void d170(); virtual void d171(); virtual void d172(); virtual void d173(); virtual void d174(); virtual void d175(); virtual void d176(); virtual void d177(); virtual void d178(); virtual void d179(); virtual void d180(); virtual void d181(); virtual void d182(); virtual void d183(); virtual void vX(int *, int *, int *, int *); };
extern "C" void Gap__Gfx__igPsx2ScissorExt__vfunc_30(int *arg0, int arg1);
extern "C" unsigned char Gap__Gfx__igPsx2ScissorExt__vfunc_31(igPsx2ScissorExt *self);
extern "C" void Gap__Gfx__igPsx2ScissorExt__vfunc_32(igPsx2ScissorExt *arg0, int arg1, int arg2, int arg3, int arg4);
extern "C" void Gap__Gfx__igPsx2ScissorExt__vfunc_33(igPsx2ScissorExt *self, int *originX, int *originY, int *width, int *height);
extern "C" void igPsx2VisualContext_ResetLight(p2Light *light);
/* The lights enabled in each of the p2 light slots, as the entry's address, or -1 for a free slot. */
extern igMatrix44f g_gfxIdentityMatrix;

/* A matrix stack read as the list of matrices it is (kit igUtils/igMatrixStack.h: an igTDataStack<igMatrix44f>). */
typedef igTDataList<igMatrix44f> MatrixList;

extern "C" void igPsx2VisualContext_ResetMaterial(p2Material *material);
struct Obj;

extern "C" int igPsx2ParticleArray_Configure(igPsx2ParticleArrayDispatchView *self, igParticleFormat *format, unsigned int maxNum, Gap::Gfx::igVisualContext *context, float lifeStart, float lifeEnd);
extern "C" void igPsx2ParticleArray_SetParticle(igPsx2ParticleArrayDispatchView *self, const igParticleRecord *particle, unsigned int index);
extern "C" int igPsx2ParticleArray_CreateParticleBlock(igPsx2ParticleArrayDispatchView *self);
extern "C" int igPsx2ParticleArray_Update(igPsx2ParticleArrayDispatchView *self, float time, unsigned int num, unsigned int offset, int *status);
extern "C" void igParticleArray_Draw(igParticleArrayDispatchView *self);
extern "C" void igPsx2ParticleArray_Draw(igPsx2ParticleArrayDispatchView *self);
extern "C" int igPsx2ParticleArray_AppendParticle(igPsx2ParticleArrayDispatchView *self, const igParticleRecord *particle);
#include "dw4/p2/psx2ParticleFormat.h"
/* The particle igPsx2ParticleArray's getParticle hands out, decoded from the PS2 block. */
extern "C" igParticleRecord g_decodedParticle;
extern "C" igParticleRecord *igPsx2ParticleArray_GetParticle(igPsx2ParticleArrayDispatchView *self, unsigned int index);
extern "C" void igPsx2ParticleArray_CommitParticle(igPsx2ParticleArrayDispatchView *self, const igParticleRecord *particle);
extern "C" igVec2f *FUN_00175ed0(igVec2f *self, const igVec2f *vector);
extern "C" igVec4f *FUN_00175ef0(igVec4f *self, const igVec4f *vector);
extern "C" igVec3f *FUN_00175f20(igVec3f *self, const igVec3f *vector);
extern "C" void igPsx2ParticleArray_SetLifeStart(igPsx2ParticleArrayDispatchView *self, float time);
extern "C" void igPsx2ParticleArray_SetLifeEnd(igPsx2ParticleArrayDispatchView *self, float time);
extern "C" void igPsx2ParticleArray_SetTimeControlState(igPsx2ParticleArrayDispatchView *self, int state);
extern "C" void igPsx2ParticleArray_UserApplyWriteProxy(igPsx2ParticleArrayDispatchView *self);
extern "C" void igPsx2ParticleArray_ReleaseDefaults(igPsx2ParticleArrayDispatchView *self);
struct UCodeState;
struct O176a50;
class V96;
class W_1767c0;
extern "C" void FUN_00193c50(igVec4f *out, igVec3f *in, float *matrix);
/* igPointSpriteExt drawn without hardware sprites: a camera-facing quad (two triangles, six vertices) per sprite. */
struct VertexArrayLock { int f0; int f4; char pad8[20]; };
class PointSpriteVertexArray : public igVirtualObject {
public:
    virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8();
    virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14();
    virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20();
    virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24();
    virtual igVertexFormat *v25();
    virtual void d26();
    virtual void v27(VertexArrayLock *lock, int mode);
    virtual void v28(VertexArrayLock *lock, int mode);
    virtual void setPosition(unsigned int index, igVec3f *position);
};
class PointSpriteDraw : public igVirtualObject {
public:
    virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8();
    virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14();
    virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20();
    virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26();
    virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32();
    virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36();
    virtual void getPosition(int index, igVec3f *position);
    virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43();
    virtual void d44(); virtual void d45();
    virtual float getRotation(unsigned int index);
    char pad8[12];
    Gap::Gfx::igVisualContext *_context;
    PointSpriteVertexArray *_vertexArray;
    char pad28[8];
    int _space;
    char pad40[192];
    float _matrix[16];
};
extern "C" void igPointSpriteExt_Draw(PointSpriteDraw *self, int count, int first);
extern "C" int DAT_004df6b0[4];

class VA_1767c0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual int * vX(); };
class VB { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual void d49(); virtual void d50(); virtual void d51(); virtual void d52(); virtual void d53(); virtual void d54(); virtual void d55(); virtual void d56(); virtual void d57(); virtual void d58(); virtual void d59(); virtual void d60(); virtual void d61(); virtual void d62(); virtual void d63(); virtual void d64(); virtual void d65(); virtual void d66(); virtual void d67(); virtual void d68(); virtual void vX(int,int,int); };
struct UCodeAttr : igObject {
    char pad8[12];
    int flags;
};
class UCodeSource {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5();
    virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17();
    virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
    virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35();
    virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41();
    virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47();
    virtual void d48(); virtual void d49(); virtual void d50(); virtual void d51(); virtual void d52(); virtual void d53();
    virtual void d54(); virtual void d55(); virtual void d56(); virtual void d57(); virtual void d58();
    virtual UCodeAttr *currentAttr();
};
struct UCodeState {
    char pad0[24];
    UCodeAttr *attr;
    char pad28[4];
    unsigned char loaded;
    char pad33[3];
    int mode;
    char pad40[352];
    UCodeSource *source;
};
class V188 { public: virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(); virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23(); virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27(); virtual void a28(); virtual void a29(); virtual void a30(); virtual void a31(); virtual void a32(); virtual void a33(); virtual void a34(); virtual void a35(); virtual void a36(); virtual void a37(); virtual void a38(); virtual void a39(); virtual void a40(); virtual void a41(); virtual void a42(); virtual void a43(); virtual void a44(); virtual int v188(int *); };
class V96 { public: virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4(); virtual void b5(); virtual void b6(); virtual void b7(); virtual void b8(); virtual void b9(); virtual void b10(); virtual void b11(); virtual void b12(); virtual void b13(); virtual void b14(); virtual void b15(); virtual void b16(); virtual void b17(); virtual void b18(); virtual void b19(); virtual void b20(); virtual void b21(); virtual void v96(int *, int, int, int); };
struct O176a50 { char p0[24]; void *f24; char p28[364]; int f392; };
struct R_1767c0 { int w0; int rc; };
class DW4VC_116_0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual int vX(); };
class DW4VC_120_0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual int vX(); };
class DW4VC_164_0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual int vX(); };
class DW4VC_168_0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual int vX(); };
class DW4VC_172_0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual int vX(); };
class DW4VC_176_0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual int vX(); };
class O176d90 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void set(int,int,float *); virtual void get(int,int,float *); int pad[4]; unsigned flags; };
struct V2_1767c0 { float x, y; };
class W_1767c0 { public: int pad[6]; O176d90 *o; };
class DW4VC_204_0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual int vX(); };
class DW4VC_208_0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual void d49(); virtual int vX(); };
class DW4VC_228_0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual void d49(); virtual void d50(); virtual void d51(); virtual void d52(); virtual void d53(); virtual void d54(); virtual int vX(); };
class DW4VC_232_0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47(); virtual void d48(); virtual void d49(); virtual void d50(); virtual void d51(); virtual void d52(); virtual void d53(); virtual void d54(); virtual void d55(); virtual int vX(); };
extern "C" void igPsx2PointSpriteExt_SetContext(void *self, int value);
extern "C" void igPsx2PointSpriteExt_Draw(int *arg0, int arg1, int arg2);
extern "C" void igPsx2PointSpriteExt_SetSpriteSize(igPsx2PointSpriteExt *self, float farg0);
extern "C" void igPsx2PointSpriteExt_BeginSprites(UCodeState *state);
extern "C" void igPsx2PointSpriteExt_EndSprites(igPsx2PointSpriteExt *self);
extern "C" void igPsx2PointSpriteExt_ConfigureVertexArray(O176a50 *arg0, V96 *arg1, int *arg2, int arg3, int arg4);
extern "C" int FUN_00176ba0(void *arg0);
extern "C" void igPsx2PointSpriteExt_SetPosition(igPsx2PointSpriteExt *self, int arg1, void *arg2);
extern "C" void igPsx2PointSpriteExt_GetPosition(igPsx2PointSpriteExt *self, int arg1, void *arg2);
extern "C" void igPsx2PointSpriteExt_SetColorPacked(igPsx2PointSpriteExt *self, int arg1, int arg2);
extern "C" void igPsx2PointSpriteExt_SetColor(igPsx2PointSpriteExt *self, int arg1, int arg2);
extern "C" void igPsx2PointSpriteExt_GetColorPacked(igPsx2PointSpriteExt *self, unsigned int arg1);
extern "C" void igPsx2PointSpriteExt_GetColor(igPsx2PointSpriteExt *self, unsigned int arg1);
extern "C" void igPsx2PointSpriteExt_SetTextureCoord(W_1767c0 *arg0, int arg1, int arg2, float *arg3);
extern "C" void igPsx2PointSpriteExt_GetTextureCoord(igPsx2PointSpriteExt *self, int arg1, int arg2);
extern "C" void igPsx2PointSpriteExt_GetTextureCoordPointer(igPsx2PointSpriteExt *self, int arg1, int arg2);
extern "C" void igPsx2PointSpriteExt_SetRadian(igPsx2PointSpriteExt *self);
extern "C" void igPsx2PointSpriteExt_GetRadian(igPsx2PointSpriteExt *self);

#define TICKS_PER_SECOND 9216000

extern "C" void igPsx2TextureRecord_Reset(igPsx2TextureRecord *record);
extern "C" void igPsx2TextureRecord_ReleaseImages(igPsx2TextureRecord *record);
extern "C" int igPsx2TextureFormat_GetP2Format(int format);
struct R_17cef0 { int w0; int refs; };
class M_17cef0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void *meta(); };
struct O_17cef0 { char pad[20]; M_17cef0 *m; R_17cef0 *b; R_17cef0 *a; };
extern "C" void Gap__Gfx__igPsx2UserUCodeExt__vfunc_29(O_17cef0 *arg0, M_17cef0 *arg1);
extern "C" void igPsx2VertexStream_ScaleAlpha(igSmartPointer<Gap::Core::igUnsignedIntList> colors, igSmartPointer<Gap::Core::igUnsignedIntList> converted, int alphaRange);
extern "C" int igPsx2UserUCodeExt_GetMeta(void);
extern "C" int igContextExt_UpdateFrameRateDisplay(void);
extern "C" int igPsx2PointSpriteExt_GetMeta(void);
extern "C" int igPsx2ParticleArray_GetMeta(void);
extern "C" float igParticleArray_GetCurrentTime(igParticleArrayDispatchView *self);
extern "C" float igParticleArray_GetLifeStart(igParticleArrayDispatchView *self);
extern "C" int igPsx2ScissorExt_GetMeta(void);
extern "C" igMetaObject *igPsx2MultiTextureExt_GetMeta(void);
extern "C" int igPsx2DecalExt_GetMeta(void);
extern "C" igMetaObject *igPsx2BlendEquationExt_GetMeta(void);
extern "C" igMetaObject *igPsx2DisableExt_GetMeta(void);
extern "C" int igVisualContextCapabilityManager_GetMeta(void);
extern "C" int igPointSpriteExt_GetMeta(void);
extern "C" int FUN_00180f10(void);
extern "C" int igParticleArray_GetMeta(void);
extern "C" void igParticleArray_SetLifeStart(igParticleArrayDispatchView *self, float time);
extern "C" void igParticleArray_SetLifeEnd(igParticleArrayDispatchView *self, float time);
extern "C" void FUN_00180fa0(igParticleFormat *self);
extern "C" igMetaObject *FUN_00180fd0(void);
extern "C" int igPsx2LongList_GetMeta(void);
extern "C" int igCustomStateCollection_GetMeta(void);
extern "C" igMetaObject *igCustomStateCollectionList_GetMeta(void);
extern "C" igMetaObject *igCustomStateField_GetMeta(void);
extern "C" igMetaObject *igCustomStateFieldList_GetMeta(void);
extern "C" igMetaObject *igTrackedElementMetaField_GetMeta(void);
extern "C" int igTrackedElementMetaField_GetDescriptor(void);
extern "C" int igParticleFormat_GetMeta(void);
extern "C" int FUN_00181070(void);
extern "C" int igVertexData_GetMeta(void);
extern "C" igMetaObject *igVertexDataList_GetMeta(void);
extern "C" igMetaObject *igVisualContextList_GetMeta(void);
extern "C" igMetaObject *igVisualContextList_GetElementMeta(void);
extern "C" int FUN_001810c0(void);
extern "C" igMetaObject *igCustomStateFieldList_GetElementMeta(void);
extern "C" igMetaObject *igCustomStateCollectionList_GetElementMeta(void);
extern "C" int igCustomStateCollection_GetElementMeta(void);
extern "C" igMetaObject *igVertexDataList_GetElementMeta(void);
extern "C" void igDataList_TrimCapacity(igDataList *arg0);

#endif
