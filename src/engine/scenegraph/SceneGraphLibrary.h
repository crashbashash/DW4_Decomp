#ifndef DW4_SCENE_GRAPH_LIBRARY_H
#define DW4_SCENE_GRAPH_LIBRARY_H

#include <stdlib.h>
#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTDataList.h"
#include "dw4/core/igMemoryPoolView.h"
#include "dw4/gfx/igVertexArrayLock.h"
#include "dw4/maths/igMath.h"
#include "dw4/core/igUtils.h"
#include "dw4/core/igTimer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/core/igobject_release.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/scenegraph/igActor.h"
#include "dw4/enbaya/PgAnimationContext.h"
#include "dw4/enbaya/PgMemoryManagement.h"
#include "dw4/scenegraph/igActorInfo.h"
#include "dw4/scenegraph/igActorList.h"
#include "dw4/scenegraph/igAnimationDatabase.h"
#include "dw4/scenegraph/igAppearanceList.h"
#include "dw4/scenegraph/igAttrSet.h"
#include "dw4/scenegraph/igBumpMapShader.h"
#include "dw4/scenegraph/igCamera.h"
#include "dw4/scenegraph/igCartoonShader.h"
#include "dw4/scenegraph/igDOFShader.h"
#include "dw4/scenegraph/igEnbayaTransformSource.h"
#include "dw4/scenegraph/igFrustCullTraversal.h"
#include "dw4/scenegraph/igGeometry.h"
#include "dw4/scenegraph/igGeometryList.h"
#include "dw4/scenegraph/igGraphPath.h"
#include "dw4/scenegraph/igGroup.h"
#include "dw4/scenegraph/igCommonTraversalDispatchView.h"
#include "dw4/scenegraph/igCompiledGraph.h"
#include "dw4/scenegraph/igHit.h"
#include "dw4/scenegraph/igIntersectTraversal.h"
#include "dw4/scenegraph/igInverseKinematics.h"
#include "dw4/scenegraph/igJoint.h"
#include "dw4/scenegraph/igSelfShadowShader.h"
#include "dw4/scenegraph/igShader.h"
#include "dw4/scenegraph/igTimeSwitch.h"
#include "dw4/scenegraph/igLightSet.h"
#include "dw4/scenegraph/igLightStateSet.h"
#include "dw4/scenegraph/igLod.h"
#include "dw4/scenegraph/igMorphInstance.h"
#include "dw4/scenegraph/igNode.h"
#include "dw4/scenegraph/igNodeList.h"
#include "dw4/scenegraph/igPlanarShadowShader.h"
#include "dw4/scenegraph/igProbe.h"
#include "dw4/scenegraph/igProjectiveShadowShader.h"
#include "dw4/scenegraph/igSceneInfo.h"
#include "dw4/scenegraph/igSegment.h"
#include "dw4/scenegraph/igSwitch.h"
#include "dw4/scenegraph/igTransform.h"
#include "dw4/scenegraph/igTransformList.h"
#include "dw4/scenegraph/igTransformRecorder.h"
#include "dw4/scenegraph/igAppearance.h"
#include "dw4/scenegraph/igAttrStackManager.h"
#include "dw4/scenegraph/igBitMask.h"
#include "dw4/scenegraph/igIniShaderManager.h"
#include "dw4/scenegraph/igShaderFunction.h"
#include "dw4/scenegraph/igSimpleShader.h"
#include "dw4/scenegraph/igEnbayaAnimationSource.h"
#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/scenegraph/igTransformSource.h"
#include "dw4/scenegraph/igTraversal.h"
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "dw4/support/softfloat.h"
#include "dw4/gfx/igVisualContext.h"
#include "dw4/attrs/igVertexBlendMatrixListAttr.h"
#include "dw4/attrs/igMipMapAttr.h"
#include "dw4/attrs/igVertexBlendMatrixAttr.h"
#include "dw4/attrs/igTimeAttr.h"
#include "dw4/attrs/igTextureStateAttr.h"
#include "dw4/attrs/igTextureMatrixAttr.h"
#include "dw4/attrs/igTextureList.h"
#include "dw4/attrs/igTextureBindAttr.h"
#include "dw4/attrs/igTextureAttr.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igRegistry.h"
#include "dw4/attrs/igProjectionMatrixAttr.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igObjectList.h"
#include "dw4/attrs/igObjectList.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/attrs/igModelViewMatrixAttr.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/attrs/igMatrixOptStateAttr.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igMatrix44fVu0.h"
#include "dw4/attrs/igLightingStateAttr.h"
#include "dw4/attrs/igLightStateAttr.h"
#include "dw4/attrs/igLightAttr.h"
#include "dw4/gfx/igImage.h"
#include "dw4/gfx/GfxMetaEnums.h"
#include "dw4/attrs/igGeometrySetAttr.h"
#include "dw4/attrs/igGeometryAttr.h"
#include "dw4/attrs/igDisplayListAttr.h"
#include "dw4/core/igDataLists.h"
#include "dw4/support/list-services.h"
#include "dw4/core/igStringRef.h"
#include "dw4/attrs/igColorAttr.h"
#include "dw4/attrs/igClearAttr.h"
#include "dw4/attrs/igBlendStateAttr.h"
#include "dw4/attrs/igBlendMatrixPaletteAttr.h"
#include "dw4/attrs/igBlendFunctionAttr.h"
#include "dw4/attrs/igAttrList.h"
#include "dw4/cri/sndf.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/game/beModelCtrlInfo.h"
#include "dw4/game/beHitLandModelTraversal.h"
#include "dw4/core/StringPool.h"
#include "dw4/game/ParticleTimer.h"
#include "dw4/game/ParticleInfo.h"
#include "dw4/core/igUnsignedIntList.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igInfo.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igCharArrayMetaField.h"
#include "dw4/core/igCharMetaField.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igDoubleList.h"
#include "dw4/core/igDoubleMetaField.h"
#include "dw4/core/igDriverDatabase.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongList.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igObjectDirEntry.h"
#include "dw4/core/igObjectStringMap.h"
#include "dw4/core/igPointerList.h"
#include "dw4/core/igPointerListList.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igResource.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igStringObjList.h"
#include "dw4/core/igStringRefList.h"
#include "dw4/core/igUnsignedCharArrayMetaField.h"
#include "dw4/core/igUnsignedCharList.h"
#include "dw4/core/igUnsignedCharMetaField.h"
#include "dw4/core/igTimer.h"
#include "dw4/core/igUnsignedLongMetaField.h"
#include "dw4/core/igUnsignedShortList.h"
#include "dw4/maths/igVec3fList.h"
#include "dw4/support/typecast.h"
#include "dw4/maths/igIntersect.h"
#include "dw4/maths/igQuaternionf.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/attrs/igVertexBlendStateAttr.h"
#include "dw4/maths/igVolume.h"

typedef void (*igMetaObjectCallback)();

#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igUnsignedIntMetaField.h"
#include "dw4/support/emptyString.h"
#include "dw4/attrs/igAlphaFunctionAttr.h"
#include "dw4/attrs/igAlphaStateAttr.h"
#include "dw4/attrs/igBlendMatricesAttr.h"
#include "dw4/attrs/igColorMaskAttr.h"
#include "dw4/attrs/igCullFaceAttr.h"
#include "dw4/attrs/igDepthStateAttr.h"
#include "dw4/attrs/igGenericAttrDefaultManager.h"
#include "dw4/attrs/igGeometryMaskAttr.h"
#include "dw4/attrs/igMultiPassStateAttr.h"
#include "dw4/attrs/igPixelPipelineModeAttr.h"
#include "dw4/attrs/igRenderDestinationAttr.h"
#include "dw4/attrs/igStencilFunctionAttr.h"
#include "dw4/attrs/igTexGenMatrixAttr.h"
#include "dw4/attrs/igTextureCoordSourceAttr.h"
#include "dw4/attrs/igTextureFunctionAttr.h"
#include "dw4/attrs/igTextureMatrixStateAttr.h"
#include "dw4/attrs/igVisualContextAttrDefaultManager.h"
#include "dw4/attrs/igAttrDefaultManager.h"
#include "dw4/attrs/igAttrListList.h"
#include "dw4/attrs/igBlendMatrixPaletteAttrList.h"
#include "dw4/attrs/igClippingStateAttr.h"
#include "dw4/attrs/igCopyRenderDestinationAttr.h"
#include "dw4/attrs/igDepthWriteStateAttr.h"
#include "dw4/attrs/igLightList.h"
#include "dw4/attrs/igLightStateAttrList.h"
#include "dw4/attrs/igModelViewMatrixAttrList.h"
#include "dw4/attrs/igNormalizeNormalsStateAttr.h"
#include "dw4/attrs/igRenderListAttr.h"
#include "dw4/attrs/igSetRenderDestinationAttr.h"
#include "dw4/attrs/igStencilStateAttr.h"
#include "dw4/attrs/igTextureCubeAttr.h"
#include "dw4/attrs/igTextureUnloadAttr.h"
#include "dw4/attrs/igViewportAttr.h"
#include "dw4/datapump/igDataPumpInfo.h"
#include "dw4/datapump/igDataPumpManager.h"
#include "dw4/datapump/igMatrixObject.h"
#include "dw4/gfx/igCapabilityManager.h"
#include "dw4/gfx/igVisualContextCapabilityManager.h"
#include "dw4/datapump/igCompressVec.h"

extern igMetaObject *g_igCompiledTransform_metaObject;
extern igMetaObject *g_igCompiledTransformList_metaObject;
extern igMetaObject *g_igOverrideAttrSet_metaObject;
extern igMetaObject *g_igProjectiveShadowShader_metaObject;

extern "C" int g_igTraversal_vtable[4];

struct Rc { int vt; int rc; };

extern "C" int g_igIntersectTraversal_vtable[4];
struct S1 { char pad4[4]; int f4; };

struct Obj_1a34c0 { int *vt; char pad[28]; };
extern "C" int g_igCompiledTransformList_vtable[4];
union U_1a3620 { int vt; int w[12]; void *p[12]; char b[48]; };
extern "C" int g_igCompiledTransform_vtable[4];
struct Fld_1a37a0 { char p0[38]; char f38; char p39[13]; char f52; char p53[3]; int f56; };

struct igMatrix44fView { float m[16]; igMatrix44fView(); };

typedef struct { int p[2]; int cnt; int p2; void **arr; } I;

typedef struct X_1ad5c0 { char p0[12]; int w12; } X_1ad5c0;
typedef struct It { int p0; int refs; char p8[4]; X_1ad5c0 *x; char p16[32]; int prio; } It;
typedef struct Ls { int p0, p1; int count; int cap; It **data; } Ls;

struct Retained {
    It *p;
    Retained(It *object) : p(object) {
        It *o = p;
        if (o != 0) {
            o->refs += 1;
        }
    }
};

class igPoolObject {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20();
    virtual void slot21();
    virtual int reset();
    unsigned int _refCount;
};
struct CombinerBoneInfo { char pad[8]; int _lastKeyframe; igAnimationState *_animationState; int _transformSource; float _q[4]; float _t[3]; int _priority; unsigned char _useTranslation; char pad53[3]; int _reflect; };
struct CombinerBoneRow { char pad[8]; int _count; int _capacity; CombinerBoneInfo **_data; };
struct CombinerBoneRows { char pad[16]; CombinerBoneRow **_data; };
struct CombinerIntList { char pad[8]; int _count; int _capacity; int *_data; };

struct CombinerPool { char pad[8]; int _capacity; int pad12; igPoolObject **_data; int _used; };

struct CombinerBitMask { char pad[16]; unsigned int *_data; };
struct CombinerTrack { igPoolObject _base; int _name; igPoolObject *_source; float _q[4]; float _t[3]; };
struct CombinerTrackList { char pad[16]; CombinerTrack **_data; };
struct CombinerAnimation { igPoolObject _base; int _name; int _priority; int _bindingList; CombinerTrackList *_trackList; char pad24[32]; CombinerBitMask *_useTrans; };

struct CombinerStateList_1ae2d0 { char pad[8]; int _count; int _capacity; igPoolObject **_data; };
struct CombinerStateView {
    char pad0[12];
    igPoolObject *_animHierarchy;
    char pad16[32];
    CombinerBoneRows *_boneInfoListList;
    CombinerIntList *_boneInfoListBase;
    CombinerStateList_1ae2d0 *_animationStateList;
    char pad60[20];
    unsigned char _cacheValid;
};

/* The live attribute stack managers, and the registered attribute types each new manager builds stacks for. */
extern Gap::Sg::igNonRefCountedAttrStackManagerList *g_attrStackManagers; /* every manager there is */

extern Gap::Core::igObjectList *g_attrStackManagerAttrMetas; /* the registered concrete attribute classes */

struct AttrObj : igObject { int _id; };

struct AttrList { char pad[8]; int _count; int _capacity; igObject **_data; };

/* An igAttrStack seen as its object stack. The pushes follow the stack classes' layering: the
 * override push marks where the overrides start, the object stack's push hands the object to the
 * data stack by reference, and the data stack stores it at the old count. */
struct AttrObjectStack : igTDataList<igObject *> {
    int _default;
    int _cachedOverride;
    void (*_popProc)(igObject *, int);
    int pushItem(igObject *const &item) {
        const int count = getCount();
        if (count < _capacity) {
            _count++;
        } else {
            ((Gap::Core::igDataList *)this)->resizeAndSetCount(count + 1, sizeof(igObject *));
        }
        _data[count] = item;
        return count;
    }
    int push(const igObject *object) { return pushItem((igObject *const &)object); }
    void pushOverride(const igObject *override) {
        if (_cachedOverride < 0) {
            _cachedOverride = _count;
        }
        push(override);
    }
};

struct B_1b11b0 { char p[8]; int idx; };

struct L_1b1490 { char pad[8]; int n; int cap; int *arr; };

extern unsigned int DAT_0048d8d0;
extern "C" void igGeometryAttr_GetBound(Gap::Attrs::igGeometryAttr *geometry, igVec3f *min, igVec3f *max);
extern "C" igMetaObject *g_igGeometryAttr2_metaObject;
class igGeometryAttr2;

struct TravObject { int _vtable; unsigned int _refCount; int _id; };
struct TravObjectList { char pad[8]; int _count; int _capacity; TravObject **_data; };

extern "C" igMetaObject *g_igTimeTransform_metaObject;
extern "C" igMetaObject *g_igTimeSwitch_metaObject;
extern "C" igMetaObject *g_igShader2_metaObject;
extern "C" igMetaObject *g_igShader_metaObject;
extern "C" igMetaObject *g_igSelfShadowShader_metaObject;
extern "C" igMetaObject *g_igMultiTextureShader_metaObject;
extern "C" igMetaObject *g_igMultiResolutionMeshInstance_metaObject;
extern "C" igMetaObject *g_igMorphInstance2_metaObject;
extern "C" igMetaObject *g_igMorphInstance_metaObject;
extern "C" igMetaObject *g_igInverseKinematicsSolver_metaObject;
extern "C" igMetaObject *g_igInverseKinematicsJoint_metaObject;
extern "C" igMetaObject *g_igInverseKinematicsHandle_metaObject;
extern "C" igMetaObject *g_igDOFShader_metaObject;
extern "C" igMetaObject *g_igCompiledGraph_metaObject;
extern "C" igMetaObject *g_igCartoonShader_metaObject;
extern "C" igMetaObject *g_igBumpMapShader_metaObject;

struct igBumpMapShader;

typedef struct R_1b7010 : public igObject { struct R_1b7010 *f8; } R_1b7010;

class igAttrStackOps {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void push(int attr);
};
struct AttrStackView { char pad[20]; igAttrStackOps *_ops; };
struct AttrStackListView { char pad[16]; AttrStackView **_data; };
struct AttrManagerView { char pad[16]; AttrStackListView *_attrStacks; char pad2[48]; int *_firstUnit; };

struct L_1b75b0 { int p0; int p1; int size; int cap; long long *data; };

struct SegmentStackList { char pad8[8]; int _count; int _capacity; igObject **_data; int count() const { return _count; } };

struct ActorMatrixEntry { char _pad0[12]; float _matrix[16]; };
struct ActorMatrixStack { int _pad0[2]; int _count; int _pad0c; ActorMatrixEntry **_data; };

struct ActorCountedList { int _pad0[2]; int _count; };

class ActorAnimationHolder {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void updateNodes(void *t, void *actor, int status, float *bones, float *blend, void *list);
};
class ActorAnimationStateSlots {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual int update(void *t, void *actor);
    virtual int isReady();
    virtual void setReady(int v);
    virtual float *bones();
    virtual void slot26();
    virtual float *blends();
};
struct ActorAnimationState : ActorAnimationStateSlots { int _pad4[2]; ActorAnimationHolder *_holder; };
struct ActorChildren { char _pad[8]; };
struct ActorView {
    char _pad0[32]; ActorAnimationState *_animationState; float *_bones; float *_blends; ActorChildren _children; ActorCountedList *_nodes;
    char _pad38[64]; unsigned char _forced; unsigned char _useCached; char _pad7a[2]; float _world[16]; float _view[16];     unsigned char _animate; unsigned char _traverse;
};
/* The matrix fields of two classes the game does not register. */
extern "C" igMetaField *g_igInverseKinematicsHandle_matrixField;
extern "C" igMetaField *g_igInverseKinematicsJoint_matrixField;
/* Builds the billboard rotation in `matrix` from its up vector and the direction to the viewer. */
extern "C" void igBillboard_BuildRotation(float *matrix, const float *up, const float *direction);

struct TransformAttrView { char _pad0[12]; char _matrix[64]; };
struct TransformStackView { int _pad0[2]; int _count; int _pad0c; TransformAttrView **_data; TransformAttrView *_default; int _base; };
struct TransformStackList { int _pad0[4]; TransformStackView **_data; };
struct TransformStateView { char _pad0[16]; TransformStackList *_stacks; char _pad14[48]; int *_slotOfIndex; };
struct AttrClassView { int _pad0[2]; int _stackIndex; };
struct TraversalStateHolder { char _pad0[52]; TransformStateView *_state; };
typedef struct CullMatrixEntry { char _pad0[12]; float _matrix[16]; } CullMatrixEntry;
typedef struct CullMatrixStack { int _pad0[2]; int _count; int _pad0c; CullMatrixEntry **_data; CullMatrixEntry *_default; int _current; } CullMatrixStack;
typedef struct CullStackList { int _pad0[4]; CullMatrixStack **_data; } CullStackList;
typedef struct CullAttrState { char _pad0[16]; CullStackList *_stacks; char _pad14[48]; int *_slotOfIndex; } CullAttrState;
typedef struct CullMeta { int _pad0[2]; int _index; } CullMeta;

extern "C" int igCompiledGraph_Update(Gap::Sg::igCompiledGraph *graph, Gap::Sg::igCompileTraversal *traversal);

struct RecorderFrame { char _pad0[16]; long long _time; };
struct RecorderFramePool { int _pad0[2]; int _capacity; int _pad0c; RecorderFrame **_data; int _used; };
class TransformRecorderVisitor {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual long long sample(int a);
};
class TransformRecorderTraversal {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual int channel();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void begin(long long t);
    virtual void end();
};
struct RecorderTraversalView : TransformRecorderTraversal {
    char _pad4[48]; int _state; char _pad38[20]; RecorderFramePool *_frames;
};

class PooledDrawItem { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void v(char *); };
struct DrawItemPool { int p0; int p4; int cap; int pc; PooledDrawItem **data; int idx; };
struct BaseTable { int p0; int p4; int count; int pc; int *data; };
struct DrawItemSource { char pad[52]; int f52; char pad2[16]; DrawItemPool *f72; char pad3[172]; BaseTable *f248; };
struct DrawItemIndex { char pad[32]; int f32; };
typedef struct MatrixFrame { char _pad0[12]; char *_matrices; unsigned int _count; unsigned int _capacity; } MatrixFrame;
typedef struct MatrixFramePool { int _pad0[2]; int _capacity; int _pad0c; MatrixFrame **_data; int _used; } MatrixFramePool;
typedef struct MatrixArrayList { int _pad0[2]; int _count; int _pad0c; char **_data; } MatrixArrayList;
typedef struct BoneIndexList { int _pad0[2]; int _count; int _pad0c; int *_data; } BoneIndexList;
typedef struct BlendNodeView { char _pad0[40]; BoneIndexList *_boneIndices; } BlendNodeView;
typedef struct CompileTraversalHead { char _pad0[52]; int _state; char _pad38[196]; MatrixArrayList *_palettes; char _pad100[12]; MatrixFramePool *_frames; } CompileTraversalHead;

typedef struct RefCountedEntry { int w0; int ref; } RefCountedEntry;
typedef struct RefCountedEntryList { char pad0[8]; int cnt; int pad12; RefCountedEntry **data; } RefCountedEntryList;

extern "C" int igCompileTraversal_TraverseGeometry(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igGeometry *geometry);

extern "C" float *igTransform_CompilePushMatrix(Gap::Sg::igTransform *self, Gap::Sg::igCompileTraversal *traversal);
extern "C" igMetaField *g_igVertexBlendMatrixAttr_mField[4];
extern "C" igMetaField *g_igJoint_inverseOriginalTransformField;

typedef struct EnbayaIntList { int _pad0[2]; int _count; int _capacity; int *_data; int count() const { return _count; } } EnbayaIntList;

class Obj_1c20b0;

class Obj_1c20b0 : public igVirtualObject {
public:
  virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22();
  virtual void configure(int);        /* +100 */
  virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
  virtual void setKind(int);          /* +128 */
  virtual void setValue(int);         /* +132 */
  
  int field8;
  int field12;
};
extern "C" void igCreateSphereMap(Gap::Attrs::igTextureCubeAttr *texture);
extern "C" int igFrustCullTraversal_TraverseClassified(Gap::Sg::igFrustCullTraversal *traversal, Gap::Sg::igNode *node, int result);

extern "C" int igFrustCullTraversal_TraverseNode(Gap::Sg::igFrustCullTraversal *traversal, Gap::Sg::igNode *node);

extern "C" int igFrustCullTraversal_ClassifyBoxAgainstMatrix(const float *matrix, const float *boxMin, const float *boxMax);
extern "C" float DAT_0048da28[4];
typedef struct ObjectRefFieldView { int _vtable; int _refCount; char _pad8[30]; unsigned char _flag38; char _pad27[13]; unsigned char _flag52; char _pad35[3]; int _metaObject; } ObjectRefFieldView;

extern "C" void *DAT_00562768[4];

struct FieldHolder { ObjectRefFieldView *p; ~FieldHolder() {} };

typedef struct { char pad[8]; int f8; char pad2[4]; int *f10; } L_1c58c0;

struct OO;
class DW4VC_88_0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual int vX(); };
class DW4VC_156_2 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void vX(long long); };
class DW4VC_164_1 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36(); virtual void d37(); virtual void d38(); virtual long long vX(long long); };
struct LL_1c59f0 { char pad[16]; char **items; };
struct OO { char pad[8]; LL_1c59f0 *list; };
struct EE { char pad[96]; int f96; };

extern "C" int igIniShaderFactory_SetFieldValue(Gap::Sg::igIniShaderFactory *self, Gap::Core::igObject *target, Gap::Core::igMetaField *field,
                            Gap::Core::igObject *value, Gap::Utils::igDataPumpInterface *source);

/* A driver database's parsed tokens as the shader factory walks them: a node is a section of further nodes (type 0) or a
 * list of settings (type 1). */
struct IniConfigSetting { igStringObj *name; igStringObj *value; };
struct IniConfigNode { int type; char pad0[4]; igTDataList<IniConfigSetting *> *settings; char pad1[4]; igTDataList<ConfigNode *> *children; };
extern "C" int text_system[4];

typedef struct MatrixStackEntry { float f[16]; } MatrixStackEntry;
typedef struct MatrixStackList { int pad0, pad4; int n; int cap; MatrixStackEntry *data; } MatrixStackList;

struct HitMetaView { char pad0[8]; int index; };
struct HitMatrix { float m[16]; };
class HitBound {
public:
    virtual void d0();    virtual void d1();    virtual void d2();    virtual void d3();    virtual void d4();    virtual void d5();    virtual void d6();    virtual void d7();    virtual void d8();    virtual void d9();    virtual void d10();    virtual void d11();    virtual void d12();    virtual void d13();    virtual void d14();    virtual void d15();    virtual void d16();    virtual void d17();    virtual void d18();    virtual void d19();
    virtual HitMetaView *getMeta();
};
struct HitBoundList { char pad0[16]; HitBound **data; };
struct HitMatrixStack { char pad0[8]; int count; char pad1[4]; HitMatrix *data; };
struct HitSegment { char pad0[8]; float x, y, z; };
struct HitSegmentList { char pad0[8]; unsigned int count; char pad1[4]; HitSegment **data; };
struct HitQuery { char pad0[8]; void *volume; HitSegmentList *segments; Gap::Core::igIntList *_intersectFaceType; };
struct HitAttr;
struct HitAttrList { char pad0[8]; unsigned int count; char pad1[4]; HitAttr **data; };
struct HitNode { char pad0[12]; HitBound *bound; char pad1[16]; HitAttrList *attrs; };
struct HitReport {
    int type;
    HitQuery *query;
    int context;
    HitMatrix *matrix;
    void *object;
    float distance;
    igVec3f local;
    igVec3f point;
    igVec3f normal;
    int index;
    int first;
    int second;
    int pad0;
};
struct HitTraversal;
typedef int (*HitCallback)(HitTraversal *, HitNode *, HitReport *);
struct HitTraversal {
    char pad0[32];
    HitMatrixStack *matrices;
    int context;
    HitQuery *query;
    unsigned int flags;
    HitCallback callback;
    HitBoundList *cache;
    HitBound *scratch;
};
/* The geometry attribute that keeps its vertices in an igVertexArray2 (meta-object DAT_0055f158); this build
 * has no reflected record for it, and nothing reads the word at +20. */
class igGeometryAttr2 : public Gap::Attrs::igVisualAttribute {
public:
    igSmartPointer<Gap::Gfx::igVertexArray2> _vertexArray;  /* +12 */
    igSmartPointer<Gap::Gfx::igIndexArray> _indexArray;     /* +16 */
    igSmartPointer<Gap::Gfx::igPrimLengthArray> _stripLengths; /* +20 */
    int _primType;                                /* +24 */
    unsigned int _numPrims;                       /* +28 */
    unsigned int _offset;                         /* +32 */
    virtual void setVertexArray(igSmartPointer<Gap::Gfx::igVertexArray2> vertexArray);
    virtual void setPrimLengthArray(igSmartPointer<Gap::Gfx::igPrimLengthArray> stripLengths);
    virtual igSmartPointer<Gap::Gfx::igPrimLengthArray> getPrimLengthArray() const;
    virtual bool configurePrimitive(IG_GFX_DRAW type, unsigned int num, unsigned int offset = 0);
    virtual unsigned int getNumVerts() const;
    static igMetaObject *getClassMeta() { return g_igGeometryAttr2_metaObject; }
};

struct RangeRefObject { int pad0; int _refCount; };
struct RangeFloatList { char pad0[8]; int count; char pad1[4]; float *data; };
struct RangeRefList { char pad0[8]; int count; char pad1[4]; RangeRefObject **data; };
struct RangeLookup {
    char pad0[28];
    RangeRefList *refs;
    RangeFloatList *times;
    RangeRefObject *current;
    int index;
    float start;
    float end;
    char pad1[12];
    RangeFloatList *blends;
};
static inline float keyLerp(float a, float b, float t) { return a + t * (b - a); }
/* The cubic Bezier curve through p0 and p3 with control points p1 and p2, by repeated interpolation. */
static inline float keyBezier(float p0, float p1, float p2, float p3, float t) {
    float q0 = keyLerp(p0, p1, t);
    float q1 = keyLerp(p1, p2, t);
    float q2 = keyLerp(p2, p3, t);
    return keyLerp(keyLerp(q0, q1, t), keyLerp(q1, q2, t), t);
}
struct L1d { int a; int b; int count; int cap; int *data; };

struct NodeParentListView { int _vtable; unsigned int _refCount; int _count; int _capacity; void **_data; };
class NodeSlots {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
    virtual int getChildCount();
    virtual class GroupChild *getChild(int);
    virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32();
    virtual void replaceChild(int index, void *with);
    int _refCount;
};
class GroupChild : public NodeSlots { public: char pad[20]; NodeParentListView *_parents; };

/* Row `row` of a 4x4 matrix held as 16 floats. */
static inline igVec4f &matrixRow(float *matrix, int row) { return *(igVec4f *)&matrix[row * 4]; }
class ShadowRefObj { public: virtual void s0(); int refCount; };

class Gfx;
/* Generic render-state object: select() is +100, set() +128. */
class Gfx {
public:
  virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22();
  virtual void select(int);           /* +100 */
  virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
  virtual void set(int);              /* +128 */
  virtual void set2(int);             /* +132 */
  virtual void set3(int);             /* +136 */
  int refs;                           /* +4 */
  int w8;
  int mode;                           /* +12 */
  int w16;
  int w20;
  unsigned char flag24;
  char pad25[3];
  int w28, w32;
  int w36;
};

/* The formats of a self-shadow map, by _shadowTexFormat. */
extern "C" const int g_shadowTexFormats[];
static inline void addRef(ShadowRefObj *o) { if (o) { o->refCount++; } }
static inline void releaseRef(ShadowRefObj *o) {
    if (o) {
        --o->refCount;
        if (((unsigned long long)(long long)o->refCount & 0x7fffffULL) == 0)
            igObject_Destroy((igObject *)o);
    }
}

extern "C" int g_maxLightStateCount;

typedef struct SkeletonBitListView { int _vtable; unsigned int _refCount; int _count; int _capacity; unsigned int *_data; int _bitCount; } SkeletonBitListView;
typedef struct SkeletonBitOwnerView { char pad[44]; SkeletonBitListView *_bits; } SkeletonBitOwnerView;
/* igTransform's slot 37 evaluates its source at a time and stores the result in its matrix. ABI view only: never instantiated. */
class igTransformUpdateView : public igObjectDispatchView {
public:
    virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28();
    virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36();
    virtual void update(long long time);                                    /* slot 37 */
};

extern Gap::Sg::igRenderPackageList *g_sortedPackages; /* the packages whose indices are being sorted */

typedef struct L_1db500 { char pad[8]; int count; int cap; int *data; } L_1db500;
struct L_1dc400 { char p0[8]; int cnt; int cap; int *data; };

struct SeqData {
    char pad0[4];
    int refCount;
    int count;
    int capacity;
};
struct SeqTempRef {
    SeqData *p;
    SeqTempRef(SeqData *x) : p(x) {}
    ~SeqTempRef() {
        if (p) {
            --p->refCount;
            if (((unsigned long long)(long long)p->refCount & 0x7fffffULL) == 0)
                igObject_Destroy((igObject *)p);
        }
    }
};

struct V_1e04c0;
class V_1e04c0 { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual int vX(); };

struct L_1e07a0 { char p[8]; int n; char q[4]; int *arr; };
struct S_1e07a0 { char p[28]; L_1e07a0 *f28; };

struct EnvMapAttr { char pad[4]; int f4; };
class EnvMapAttrOps { public: virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(int); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29(); virtual void vX(int); virtual void vY(int); };
struct EnvMapTempRef {
    EnvMapAttr *p;
    EnvMapTempRef(EnvMapAttr *x) : p(x) {}
    ~EnvMapTempRef() {
        if (p) {
            --p->f4;
            if (((unsigned long long)(long long)p->f4 & 0x7fffffULL) == 0)
                igObject_Destroy((igObject *)p);
        }
    }
};

extern "C" void SceneGraphLibrary_MarkRegistered(void);
extern "C" void thunk_FUN_001e0470(void);

extern "C" void thunk_FUN_001d8ab0(void);

extern "C" igMetaObject *igOverrideAttrSet_GetOrCreateMetaObject(void);

extern "C" igSmartPointer<igFloatList> *igSmartPointer_igFloatList_Construct(igSmartPointer<igFloatList> *self);
extern "C" void thunk_igIntersectTraversal_UserUnregister(void);

extern "C" void thunk_FUN_001c51d0(void);

extern "C" void thunk_FUN_001c45d0(void);

extern "C" void *FUN_001a2ef0(int allocator);

extern "C" void thunk_FUN_001bb230(void);
extern "C" igMetaObject *igCompiledTransformList_GetOrCreateMetaObject(void);
extern "C" igMetaObject *igCompiledTransformList_GetMetaObject(void);
extern "C" int igCompiledTransformList_GetVTable(void);
extern "C" void igCompiledTransformList_EnsureRegistered(void);
extern "C" CallbackArray *igCompiledTransformList_Register(void);
extern "C" void igCompiledTransformList_GetMetaObjectFunction(void);
extern "C" Gap::Sg::igCompiledTransform *igCompiledTransform_Create(igMemoryPoolView *pool);
extern "C" igMetaObject *igCompiledTransform_GetMetaObject(void);
extern "C" int igCompiledTransform_GetVTable(void);
extern "C" void igCompiledTransform_EnsureRegistered(void);
extern "C" CallbackArray *igCompiledTransform_Register(void);
extern "C" void igCompiledTransform_GetMetaObjectFunction(void);
extern "C" void igCompiledTransform_InitFields(void);

extern "C" void thunk_igCommonTraversal_UserUnregister(void);

extern unsigned char g_cleanCombinerStates;
extern "C" void FUN_001b0450(igAttrStackManager *manager, igNonRefCountedAttrList *attrs);
extern "C" void igGeometryAttr2_GetBound(igGeometryAttr2 *geometry, igVec3f *min, igVec3f *max);
extern "C" igSmartPointer<Gap::Gfx::igVertexArray2> igGeometryAttr2_GetVertexArray(igGeometryAttr2 *attr);
extern "C" bool igBoundingBoxesMaker_ComputeBound(Gap::Math::igVolume *bound, Gap::Attrs::igGeometryAttr *geometry);
extern "C" bool igBoundingBoxesMaker_ComputeBound2(Gap::Math::igVolume *bound, igGeometryAttr2 *geometry);
extern "C" bool igGeometry_ExtendBound(Gap::Math::igVolume *bound, Gap::Sg::igGeometry *geometry);
extern "C" int igTransform_ExtendBound(Gap::Math::igAABox *bound, Gap::Sg::igTransform *transform, long long time);
extern "C" bool igTransformSequence_ExtendBound(Gap::Math::igAABox *bound, Gap::Sg::igTransformSource *source);
extern "C" int igCommonTraversal_CompareSegmentNames(igStringObj *const *a, igStringObj *const *b);
namespace Gap {
namespace Attrs {
inline const igVec3f &igLightAttr::getPosition() const {
    return *(const igVec3f *)((const char *)this + k_position->_offset);
}
inline const igVec3f &igLightAttr::getDirection() const {
    return *(const igVec3f *)((const char *)this + k_direction->_offset);
}
}
}
extern "C" int igCommonTraversal_TraverseSwitch(Gap::Sg::igCommonTraversal *traversal, Gap::Core::igObject *object);
extern "C" int igCommonTraversal_TraverseMorphInstance(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igGeometry *instance);
extern "C" int igCommonTraversal_TraverseMorphInstance2(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igGeometry *instance);
extern "C" int igCommonTraversal_TraverseMultiResolutionMeshInstance(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igMultiResolutionMeshInstance *instance);
extern "C" int igCommonTraversal_TraverseJointTransform(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igJoint *joint);
extern "C" int igCommonTraversal_TraverseInverseKinematicsHandle(Gap::Sg::igTraversal *base, Gap::Sg::igInverseKinematicsHandle *handle);
extern "C" int igCommonTraversal_TraverseInverseKinematicsJoint(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igJoint *joint);
extern "C" int igCommonTraversal_TraverseInverseKinematicsSolver(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igInverseKinematicsSolver *solver);
extern "C" int igCommonTraversal_TraverseBillboard(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igBillboard *billboard);
extern "C" int igCommonTraversal_TraverseShader(Gap::Sg::igCommonTraversal *self, Gap::Sg::igShader *shader);
extern "C" int igCommonTraversal_TraverseTransform(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igTransform *transform);
extern "C" int igCommonTraversal_TraverseLightSet(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igLightSet *lightSet);
extern "C" int igCommonTraversal_TraverseCompiledGraph(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igCompiledGraph *graph);
extern "C" int igCommonTraversal_TraverseLightStateSet(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igLightStateSet *set);
extern "C" int igCommonTraversal_TraverseLod(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igLod *lod);
extern "C" int igCommonTraversal_TraverseBumpMapShader(Gap::Sg::igTraversal *base, Gap::Sg::igBumpMapShader *shader);
extern "C" int igCommonTraversal_TraverseCartoonShader(Gap::Sg::igTraversal *base, Gap::Sg::igCartoonShader *shader);
extern "C" int igCommonTraversal_TraversePlanarShadowShader(Gap::Sg::igTraversal *base, Gap::Sg::igPlanarShadowShader *shader);
extern "C" int igCommonTraversal_TraverseTransformRecorder(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igTransformRecorder *recorder);
extern "C" int igCommonTraversal_TraverseTimeTransform(RecorderTraversalView *o, TransformRecorderVisitor *v);
extern "C" int igCommonTraversal_TraverseShader2(Gap::Sg::igTraversal *base, Gap::Sg::igShader2 *shader);
extern "C" int igCommonTraversal_TraverseEnvironmentMapShader2(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igEnvironmentMapShader2 *shader);
extern "C" int igSelfShadowShader_TraverseEnvironmentMapShader2(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igEnvironmentMapShader2 *shader);
extern "C" int igCommonTraversal_TraverseModelViewMatrixBoneSelect(DrawItemSource *arg0, DrawItemIndex *arg1);
extern "C" int igCommonTraversal_TraverseBlendMatrixSelect(CompileTraversalHead *o, BlendNodeView *node);
extern "C" int igCommonTraversal_TraverseSegment(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igSegment *segment);
extern "C" int igCommonTraversal_TraverseTimeSwitch(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igTimeSwitch *node);
extern "C" int igCompileTraversal_TraverseTransform(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igTransform *transform);
extern "C" int igCompileTraversal_TraverseProjectiveShadowShader(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igProjectiveShadowShader *shader);
extern "C" int igCompileTraversal_TraverseDOFShader(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igDOFShader *shader);
extern "C" int igCompileTraversal_TraverseMultiTextureShader(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igMultiTextureShader *shader);
extern "C" int igCompileTraversal_TraverseCartoonShader(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igCartoonShader *shader);
extern "C" int igCompileTraversal_TraverseBumpMapShader(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igBumpMapShader *shader);
extern "C" int igCompileTraversal_TraversePlanarShadowShader(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igPlanarShadowShader *shader);
extern "C" int igCompileTraversal_TraverseShader(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igShader *shader);
extern "C" int igCompileTraversal_TraverseEnvironmentMapShader2(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igEnvironmentMapShader2 *shader);
extern "C" int igCompileTraversal_TraverseModelViewMatrixBoneSelect(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igModelViewMatrixBoneSelect *select);
extern "C" int igCompileTraversal_TraverseBlendMatrixSelect(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igBlendMatrixSelect *select);
extern "C" int igCompileTraversal_TraverseCompiledGraph(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igCompiledGraph *graph);
extern "C" int igCompileTraversal_TraverseActor(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igActor *actor);
extern "C" int igCompileTraversal_TraverseSegment(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igSegment *segment);
extern "C" void igCompiledGraph_AppendDisplayList(Gap::Sg::igCompiledGraph *graph, Gap::Attrs::igDisplayListAttr *displayList);
extern "C" void igAttrSet_ShareCompiledAttrs(Gap::Sg::igCompiledGraph *graph, igCompileTraversal *traversal);
extern "C" void igCompiledGraph_RecordMatrixSlots(Gap::Sg::igCompiledGraph *graph, igCompileTraversal *traversal);
extern "C" int igCompiledGraph_BuildBlendPalettes(Gap::Sg::igCompiledGraph *graph, igCompileTraversal *traversal);
extern "C" int igFrustCullTraversal_ClassifyBound(Gap::Sg::igFrustCullTraversal *traversal, const Gap::Math::igAABox *box);
extern unsigned char DAT_00554980;
#define g_compileKeepBound DAT_00554980
extern "C" int igCompiledGraph_Compile(Gap::Sg::igCompiledGraph *self, Gap::Gfx::igVisualContext *vc);

extern "C" void igMetaField_CallInvarianceFunction(Gap::Core::igMetaField *field, Gap::Core::igObject *object);
/* The kit's igObjectList::get, which returns the pointer. */
static inline Gap::Core::igObject *objectAt(const Gap::Core::igObjectList *list, int index) { return list->get(index); }
/* The kit's igStringObj::getLength, getBuffer and append on the flat classes. */
static inline unsigned int stringLength(const igStringObj *string) { return string->_length; }
static inline const char *stringText(const igStringObj *string) {
    if (string->_buffer == 0) return g_stringObjEmptyText;
    return (const char *)string->_buffer;
}
static inline void appendText(igStringObj *string, const char *text) {
    igStringObj_Insert(string, (char *)text, stringLength(string), strlen(text));
}
/* The kit's igObject::isNotOfType. */
static inline bool isNotOfType(const Gap::Core::igObject *object, const igMetaObject *meta) { return !object->isOfType(meta); }

extern "C" igStringRef StringList_GetFirst(igStringRefList *list);
extern "C" igSmartPointer<igStringRefList> igFolder_ListDirectories(const Gap::Core::igFolder *folder);
extern "C" igSmartPointer<Gap::Gfx::igIndexArray> igGeometryAttr2_GetIndexArray(igGeometryAttr2 *attr);
extern "C" int igIntersectTraversal_TraverseGroup(Gap::Sg::igIntersectTraversal *traversal, Gap::Sg::igGroup *group);
extern "C" int igIntersectTraversal_TraverseTransform(Gap::Sg::igIntersectTraversal *traversal, Gap::Sg::igTransform *transform);
extern "C" int igIntersectTraversal_TraverseGeometry(Gap::Sg::igIntersectTraversal *self, Gap::Sg::igGeometry *geometry);
extern "C" void igNode_userConstruct(void **arg0, int arg1);
extern "C" void igSceneInfo_AppendCameraPaths(Gap::Sg::igSceneInfo *info, Gap::Sg::igNode *node, Gap::Sg::igGraphPath *path);
extern "C" int getSgMaxLightStateCount(void);
extern "C" int igAttrStackManager_GetLightStackCount(igMetaObject *meta);
extern "C" void FUN_001d9090(SkeletonBitOwnerView *o, int index, int value);
extern "C" int igSorter_ComparePackageDistance(const void *a, const void *b);
extern "C" int igSorter_ComparePackageTexture(const void *a, const void *b);
extern "C" int igSorter_ComparePackageTextureDistance(const void *a, const void *b);
/* Eight-sample jitter offsets, in unit coordinates. */
extern "C" igVec2f g_blurTapOffsets[8];
extern "C" int igProjectiveShadowShader_BuildBlurQuads(Gap::Attrs::igGeometryAttr **out, int width, int height, int *border);

extern "C" int igCommonTraversal_TraverseMultiTextureShader(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igMultiTextureShader *shader);

extern "C" int DAT_00562a40;
extern "C" long long DAT_00562a48;
extern "C" V_1e04c0 *DAT_00562a50;
extern "C" int igUnsignedIntList_GetMeta(void);
extern "C" int igCompiledTransform_GetMeta(void);
extern "C" igMetaObject *igCompiledTransformList_GetMeta(void);
extern "C" int igDoubleList_GetMeta(void);
extern "C" int igDoubleList_GetElementSize(void);
extern "C" int igIntList_BinaryInsert(igIntList *list, int *value);

extern "C" int igCompiledTransformList_GetElementMeta(void);

extern "C" void igDoubleList_TrimCapacity(Gap::Core::igDoubleList *list);
extern "C" int igCommonTraversal_TraverseActor(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igActor *actor);
extern "C" int igCommonTraversal_TraverseProjectiveShadowShader(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igProjectiveShadowShader *shader);
extern "C" int igCommonTraversal_TraverseDOFShader(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igDOFShader *shader);
extern "C" int igSelfShadowShader_BuildQuad(Gap::Attrs::igGeometryAttr **out);
extern "C" int igFrustCullTraversal_TraversePlanarShadowShader(Gap::Sg::igFrustCullTraversal *traversal, Gap::Sg::igPlanarShadowShader *shader);
extern "C" int igIntersectTraversal_TraverseNode(Gap::Sg::igTraversal *traversal, Gap::Core::igObject *object);
extern "C" int igTraversal_TraverseLeaf(void);
static int igEnbayaAnimationSource_GetCycleTime(float *arg0, float fparg0, float fparg1);
static inline void insertRetained(Ls *list, int index, It *object) {
    Retained retained(object);
    List_InsertWords((igDataList *)list, index, 1, &retained.p);
}
static inline void releaseWord(igPoolObject *o) {
    if (o != 0) {
        o->_refCount = o->_refCount - 1;
        if (((unsigned long long)((long long)(int)o->_refCount << 0x29) >> 0x29) == 0) {
            igObject_Destroy((igObject *)o);
        }
    }
}
static inline igPoolObject *poolTake(CombinerPool *pool, void *ctor) {
    int i;
    if (pool->_used >= pool->_capacity) {
        ((Gap::Sg::igObjectPool *)pool)->grow((Gap::Core::igObject *(*)(igMemoryPoolView *))ctor);
    }
    i = pool->_used;
    pool->_used = i + 1;
    return pool->_data[i];
}
static inline int useTranslation(CombinerAnimation *a, unsigned int i) {
    CombinerBitMask *m = a->_useTrans;
    if (m != 0) {
        return ((1 << (i & 31)) & m->_data[i >> 5]) != 0;
    }
    return 0;
}
static inline void retain(igPoolObject *o) {
    if (o != 0) {
        o->_refCount = o->_refCount + 1;
    }
}
static inline void setState(CombinerBoneInfo *b, igPoolObject *s) {
    retain(s);
    releaseWord((igPoolObject *)b->_animationState);
    b->_animationState = (igAnimationState *)s;
}
static inline void setBase(CombinerStateView *c, int bone, int value) {
    CombinerIntList *s = c->_boneInfoListBase;
    int n = s->_count;
    if (n != 0 && bone >= 0 && bone < n) {
        s->_data[bone] = value;
    }
    c->_cacheValid = 0;
}
static inline int overrideName(igStringObjList *names, int i) {
    int text = ((igStringObj **)names->_data)[i]->_buffer;
    text = text == 0 ? ((int)g_stringObjEmptyText) : text;
    return text;
}
static inline void attrRelease(igObject *o) {
    if (o != 0) {
        o->_refCount = o->_refCount - 1;
        if ((o->_refCount & 0x7FFFFF) == 0) {
            igObject_Destroy(o);
        }
    }
}
static inline void attrRetain(igObject *o) {
    if (o != 0) {
        o->_refCount = o->_refCount + 1;
    }
}
static inline void attrListSet(AttrList *l, int i, igObject *o) {
    attrRetain(o);
    attrRelease(l->_data[i]);
    {
        int n = l->_count;
        if (n != 0 && i >= 0 && i < n) {
            l->_data[i] = o;
        }
    }
}
static inline void attrFieldSet(AttrObj **slot, AttrObj *v) {
    attrRetain(v);
    attrRelease(*slot);
    *slot = v;
}
static inline int n_of_1b1490(const struct L_1b1490 *list) { return list->n; }
static inline void clearRetained(TravObjectList *l) {
    int n = l->_count;
    int i;
    for (i = 0; i < n; i++) {
        TravObject *o = l->_data[i];
        if (o != 0) {
            o->_refCount = o->_refCount - 1;
            if (((unsigned long long)((long long)(int)o->_refCount << 0x29) >> 0x29) == 0) {
                igObject_Destroy((igObject *)o);
            }
        }
    }
    {
        int total = l->_count;
        for (i = 0; i < total; i++) {
            l->_data[i] = 0;
        }
    }
    l->_count = 0;
}
static inline void retain_1b7010(R_1b7010 *object) {
    if (object != 0) {
        object->_refCount = object->_refCount + 1;
    }
}
static inline void release(R_1b7010 *object) {
    if (object != 0) {
        object->_refCount = object->_refCount - 1;
        if ((object->_refCount & 0x7FFFFF) == 0) {
            igObject_Destroy(object);
        }
    }
}
static inline void pushAttr(AttrManagerView *m, igMetaObject *meta, int attr) {
    m->_attrStacks->_data[m->_firstUnit[meta->_id]]->_ops->push(attr);
}
static inline int size_of(const struct L_1b75b0 *list) { return list->size; }
static inline void removeRetained(SegmentStackList *list, int i) {
    igObject *o = list->_data[i];
    if (o != 0) {
        o->_refCount = o->_refCount - 1;
        if (((unsigned long long)((long long)(int)o->_refCount << 0x29) >> 0x29) == 0) {
            igObject_Destroy((igObject *)o);
        }
    }
    List_RemoveWordAt((igDataList *)list, i);
    list->_data[list->_count] = 0;
}
static inline ActorMatrixEntry *entryAt(ActorMatrixStack *s, int i) { return s->_data[i]; }
static inline ActorMatrixEntry *lastEntry(ActorMatrixStack *s) {
    int n = s->_count;
    if (n == 0) return 0;
    return entryAt(s, n - 1);
}
static inline float *bonesOf(ActorView *o) {
    if (o->_useCached) return o->_bones;
    return o->_animationState->bones();
}
static inline float *blendsOf(ActorView *o) {
    if (o->_useCached) return o->_blends;
    return o->_animationState->blends();
}
static inline TransformAttrView *attrAt(TransformStackView *s, int i) { return s->_data[i]; }
static inline TransformAttrView *topOf(TransformStackView *s) {
    if (s->_base >= 0) {
        return attrAt(s, s->_base);
    }
    if (s->_count != 0) {
        return attrAt(s, s->_count - 1);
    }
    return s->_default;
}
static inline TransformStackView *stackOf(TransformStateView *st) {
    return st->_stacks->_data[st->_slotOfIndex[((AttrClassView *)Gap::Attrs::igModelViewMatrixAttr::getClassMeta())->_stackIndex]];
}
static inline CullMatrixEntry *entryAt_1b9d90(CullMatrixStack *s, int i) { return s->_data[i]; }
static inline CullMatrixEntry *currentEntry(CullMatrixStack *s) {
    int cur = s->_current;
    int n;
    if (cur >= 0) return entryAt_1b9d90(s, cur);
    n = s->_count;
    if (n != 0) return entryAt_1b9d90(s, n - 1);
    return s->_default;
}
static inline CullMatrixStack *stackOf_1b9d90(CullAttrState *st, CullMeta *meta) {
    return st->_stacks->_data[st->_slotOfIndex[meta->_index]];
}
static inline CullMatrixEntry *entryAt_1ba080(CullMatrixStack *s, int i) { return s->_data[i]; }
static inline CullMatrixEntry *currentEntry_1ba080(CullMatrixStack *s) {
    int cur = s->_current;
    int n;
    if (cur >= 0) return entryAt_1ba080(s, cur);
    n = s->_count;
    if (n != 0) return entryAt_1ba080(s, n - 1);
    return s->_default;
}
static inline char *paletteAt(MatrixArrayList *l, int i) { return l->_data[i]; }
static inline void clearEntries(RefCountedEntryList *l) {
    int n;
    int m;
    int i;
    int j;
    n = l->cnt;
    for (i = 0; i < n; i++) {
        RefCountedEntry *o = l->data[i];
        if (o) {
            o->ref = o->ref - 1;
            if (((unsigned long long)((long long)o->ref << 0x29) >> 0x29) == 0) igObject_Destroy((igObject *)o);
        }
    }
    m = l->cnt;
    for (j = 0; j < m; j++) l->data[j] = 0;
    l->cnt = 0;
}
template <class T> static inline void releaseRefCounted(T *p) {
    p->_refCount = (int)p->_refCount - 1;
    if (((unsigned long long)((long long)(int)p->_refCount << 0x29) >> 0x29) == 0) {
        igObject_Destroy((igObject *)p);
    }
}
template <class T> static inline void retainRefCounted(T *p) {
    if (p != 0) {
        p->_refCount = p->_refCount + 1;
    }
}
static inline int findIndex(EnbayaIntList *l0, int n0, int boneCount, int &i) {
    for (i = 0; i < n0; i++) {
        if (boneCount == l0->_data[i]) return i;
    }
    i = -1;
    return -1;
}
static inline void release_1c20b0(Obj_1c20b0 *o) {
  if (o != 0) {
    o->_refCount = o->_refCount - 1;
    if ((o->_refCount & 0x7FFFFF) == 0) igObject_Destroy(o);
  }
}
static inline void assign(Obj_1c20b0 *&field, Obj_1c20b0 *value) {
  if (value) value->_refCount = value->_refCount + 1;
  release_1c20b0(field);
  field = value;
}
static inline CullMatrixEntry *entryAt_1c4ac0(CullMatrixStack *s, int i) { return s->_data[i]; }
static inline CullMatrixEntry *currentEntry_1c4ac0(CullMatrixStack *s) {
    int cur = s->_current;
    int n;
    if (cur >= 0) return entryAt_1c4ac0(s, cur);
    n = s->_count;
    if (n != 0) return entryAt_1c4ac0(s, n - 1);
    return s->_default;
}
static inline CullMatrixStack *stackOf_1c4ac0(CullAttrState *st, CullMeta *meta) {
    return st->_stacks->_data[st->_slotOfIndex[meta->_index]];
}
static inline char *internText(const char *text) {
    int pool;
    if (text == 0) return 0;
    if (g_stringPool == 0) {
        pool = (int)StringPool_Allocate(16);
        if (pool != 0) {
            pool = (int)StringPool_Construct((StringPool *)pool);
        }
        g_stringPool = (StringPool *)pool;
    }
    return ((char *)StringPool_Intern(g_stringPool, text));
}
static inline int f8_of(const L_1c58c0 *list) { return list->f8; }
static inline char *releaseText(char *s) {
    if (s != 0) {
        int *header = (int *)s - 2;
        int count = ((int *)s)[-1] - 1;
        ((int *)s)[-1] = count;
        if (count == 0) {
            StringChunk_ReleaseHeader((StringChunk *)*header, (StringTokenHeader *)header);
        }
    }
    return 0;
}
static inline void releaseString(char *s) {
    if (s != 0) {
        int *h = (int *)s - 2;
        int c = ((int *)s)[-1] - 1;
        ((int *)s)[-1] = c;
        if (c == 0) {
            StringChunk_ReleaseHeader((StringChunk *)*h, (StringTokenHeader *)h);
        }
    }
}
static inline int n_of_1ce970(const MatrixStackList *list) { return list->n; }
static inline HitMatrix *topMatrix(HitTraversal *self) {
    HitMatrixStack *s = self->matrices;
    return &s->data[s->count - 1];
}
static inline int passStop(int r) {
    if (r == 2) {
        return 2;
    }
    return 0;
}
static inline void dropCurrent(RangeLookup *self) {
    RangeRefObject *o = self->current;
    if (o != 0) {
        o->_refCount = o->_refCount - 1;
        if (((unsigned long long)((long long)(int)o->_refCount << 0x29) >> 0x29) == 0) {
            igObject_Destroy((igObject *)o);
        }
    }
}
static inline int count_of(const struct L1d *list) { return list->count; }
static inline int findParent(NodeParentListView *l, int *x) {
    int n = l->_count;
    for (int i = 0; i < n; i++) {
        if (x[0] == (int)l->_data[i]) { return i; }
    }
    return -1;
}
static inline void retain_1d3410(int *slot) {
    NodeSlots *x = (NodeSlots *)*slot;
    if (x != 0) { x->_refCount = x->_refCount + 1; }
}
static inline void release_1d3410(int *slot) {
    if (*slot != 0) {
        ((NodeSlots *)*slot)->_refCount = ((NodeSlots *)*slot)->_refCount - 1;
        if ((((NodeSlots *)*slot)->_refCount & 0x7fffff) == 0) { igObject_Destroy((igObject *)*slot); }
    }
}
static inline void clearBytes(char *p, unsigned int n) {
    if (p != 0) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != 0);
    }
}
static inline void setBit(SkeletonBitListView *l, int i) {
    unsigned int mask = 1 << (i & 31);
    int w = (unsigned int)i >> 5;
    unsigned int *p = &l->_data[w];
    int c = l->_count;
    unsigned int v = mask | *p;
    if (c != 0 && w >= 0 && c > w) { *p = v; }
}
static inline void clearBit(SkeletonBitListView *l, int i) {
    unsigned int mask = ~(1 << (i & 31));
    int w = (unsigned int)i >> 5;
    unsigned int *p = &l->_data[w];
    int c = l->_count;
    unsigned int v = mask & *p;
    if (c != 0 && w >= 0 && c > w) { *p = v; }
}
static inline int count_of_1db500(const L_1db500 *list) { return list->count; }
static inline int cnt_of(const struct L_1dc400 *list) { return list->cnt; }
static inline void releaseRef_1de040(SeqData *old) {
    if (old) {
        --old->refCount;
        if (((unsigned long long)(long long)old->refCount & 0x7fffffULL) == 0)
            igObject_Destroy((igObject *)old);
    }
}
static inline void assignRef(SeqData *&field, const SeqTempRef &r) {
    SeqData *o = r.p;
    if (o) { o->refCount++; }
    releaseRef_1de040(field);
    field = o;
}
static inline void setCount_1de040(SeqData *list, int n, int size) {
    if (n >= 0) {
        if (n <= list->capacity) { list->count = n; } else { ((Gap::Core::igDataList *)list)->resizeAndSetCount(n, size); }
    }
}
static inline void releaseRef_1de4e0(SeqData *old) {
    if (old) {
        --old->refCount;
        if (((unsigned long long)(long long)old->refCount & 0x7fffffULL) == 0)
            igObject_Destroy((igObject *)old);
    }
}
static inline void assignRef_1de4e0(SeqData *&field, const SeqTempRef &r) {
    SeqData *o = r.p;
    if (o) { o->refCount++; }
    releaseRef_1de4e0(field);
    field = o;
}
static inline void setCount_1de4e0(SeqData *list, int n, int size) {
    if (n >= 0) {
        if (n <= list->capacity) { list->count = n; } else { ((Gap::Core::igDataList *)list)->resizeAndSetCount(n, size); }
    }
}
static inline void assignRef_1e22c0(EnvMapAttrOps *&field, const EnvMapTempRef &r) {
    EnvMapAttr *o = r.p;
    if (o) { o->f4++; }
    EnvMapAttr *old = (EnvMapAttr *)field;
    if (old) {
        --old->f4;
        if (((unsigned long long)(long long)old->f4 & 0x7fffffULL) == 0)
            igObject_Destroy((igObject *)old);
    }
    field = (EnvMapAttrOps *)o;
}

typedef igTDataList<AttrObjectStack *> AttrObjectStackList;

static inline igObject *topAttr(AttrObjectStack *stack) {
    int n = stack->_count;
    if (n == 0) {
        return 0;
    }
    return stack->get(n - 1);
}
static inline igObject *takePooled(igObjectPool *pool, void *create) {
    int i;
    if (pool->_freeIndex >= pool->_count) {
        ((Gap::Sg::igObjectPool *)pool)->grow((Gap::Core::igObject *(*)(igMemoryPoolView *))create);
    }
    i = pool->_freeIndex;
    pool->_freeIndex = i + 1;
    return ((igObject **)pool->_data)[i];
}

class MatrixAttrView {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual void setUnitID(int unit);
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28();
    virtual void s29();
    virtual void setMatrix(float *m);
    unsigned int _refCount;
    short _cachedAttrIndex;
    short _cachedUnitID;
    float _m[16];
};

extern "C" float *igTransform_PushMatrix(Gap::Sg::igTransform *self, Gap::Sg::igCommonTraversal *traversal);
extern "C" int igTransform_TraverseChildrenAndPopMatrix(float *matrix, Gap::Sg::igTransform *self, Gap::Sg::igCommonTraversal *traversal);
extern "C" int igCommonTraversal_TraverseOverrideAttrSet(igCommonTraversal *self, igOverrideAttrSet *set);
extern "C" int igCommonTraversal_TraverseAttrSet(igCommonTraversal *self, igAttrSet *set);
extern "C" int igCommonTraversal_TraverseSelfShadowShader(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igSelfShadowShader *shader);
extern "C" int igTransform_CompileChildrenAndPopMatrix(float *matrix, Gap::Sg::igTransform *self, Gap::Sg::igCompileTraversal *traversal);
extern "C" int igCompileTraversal_TraverseJointTransform(Gap::Sg::igTraversal *base, Gap::Sg::igJoint *joint);

#endif
