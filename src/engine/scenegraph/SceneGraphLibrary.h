#ifndef DW4_SCENE_GRAPH_LIBRARY_H
#define DW4_SCENE_GRAPH_LIBRARY_H

#include <stdlib.h>
#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTDataList.h"
#include "dw4/core/igMemoryPoolView.h"
#include "dw4/gfx/igComponentEditInfo.h"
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
#include "dw4/core/StringPool.h"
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

extern igMetaObject *g_igOverrideAttrSet_metaObject;
extern igMetaObject *g_igProjectiveShadowShader_metaObject;


/* The live attribute stack managers, and the registered attribute types each new manager builds stacks for. */
extern Gap::Sg::igNonRefCountedAttrStackManagerList *g_attrStackManagers; /* every manager there is */

extern Gap::Core::igObjectList *g_attrStackManagerAttrMetas; /* the registered concrete attribute classes */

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

extern unsigned int g_bitMaskNewWord;
extern "C" void igGeometryAttr_GetBound(Gap::Attrs::igGeometryAttr *geometry, igVec3f *min, igVec3f *max);
extern "C" igMetaObject *g_igGeometryAttr2_metaObject;
class igGeometryAttr2;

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
extern "C" igMetaObject *g_igCartoonShader_metaObject;
extern "C" igMetaObject *g_igBumpMapShader_metaObject;

struct igBumpMapShader;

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

extern "C" int igCompileTraversal_TraverseGeometry(Gap::Sg::igCompileTraversal *traversal, Gap::Sg::igGeometry *geometry);

extern "C" igMatrix44f *igTransform_CompilePushMatrix(Gap::Sg::igTransform *self, Gap::Sg::igCompileTraversal *traversal);
extern "C" igMetaField *g_igVertexBlendMatrixAttr_mField[4];

extern "C" void igCreateSphereMap(Gap::Attrs::igTextureCubeAttr *texture);
extern "C" int igFrustCullTraversal_TraverseClassified(Gap::Sg::igFrustCullTraversal *traversal, Gap::Sg::igNode *node, int result);

extern "C" int igFrustCullTraversal_TraverseNode(Gap::Sg::igFrustCullTraversal *traversal, Gap::Sg::igNode *node);

extern "C" int igFrustCullTraversal_ClassifyBoxAgainstMatrix(const float *matrix, const float *boxMin, const float *boxMax);
extern "C" float g_outerFrustCullScaleInverse;
extern "C" float g_fullFrustCullScale;

extern "C" int igIniShaderFactory_SetFieldValue(Gap::Sg::igIniShaderFactory *self, Gap::Core::igObject *target, Gap::Core::igMetaField *field,
                            Gap::Core::igObject *value, Gap::Utils::igDataPumpInterface *source);

/* A driver database's parsed tokens as the shader factory walks them: a node is a section of further nodes (type 0) or a
 * list of settings (type 1). */
struct IniConfigSetting { igStringObj *name; igStringObj *value; };
struct IniConfigNode { int type; char pad0[4]; igTDataList<IniConfigSetting *> *settings; char pad1[4]; igTDataList<ConfigNode *> *children; };
extern "C" int text_system[4];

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

static inline float keyLerp(float a, float b, float t) { return a + t * (b - a); }
/* The cubic Bezier curve through p0 and p3 with control points p1 and p2, by repeated interpolation. */
static inline float keyBezier(float p0, float p1, float p2, float p3, float t) {
    float q0 = keyLerp(p0, p1, t);
    float q1 = keyLerp(p1, p2, t);
    float q2 = keyLerp(p2, p3, t);
    return keyLerp(keyLerp(q0, q1, t), keyLerp(q1, q2, t), t);
}

/* Row `row` of a 4x4 matrix held as 16 floats. */
static inline igVec4f &matrixRow(float *matrix, int row) { return *(igVec4f *)&matrix[row * 4]; }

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
extern "C" const int g_shadowTexFormats[3];

extern "C" int g_maxLightStateCount;

/* igTransform's slot 37 evaluates its source at a time and stores the result in its matrix. ABI view only: never instantiated. */
class igTransformUpdateView : public igObjectDispatchView {
public:
    virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28();
    virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35(); virtual void d36();
    virtual void update(long long time);                                    /* slot 37 */
};

extern Gap::Sg::igRenderPackageList *g_sortedPackages; /* the packages whose indices are being sorted */

extern "C" void SceneGraphLibrary_MarkRegistered(void);

extern "C" igMetaObject *igOverrideAttrSet_GetOrCreateMetaObject(void);

extern "C" igSmartPointer<igFloatList> *igSmartPointer_igFloatList_Construct(igSmartPointer<igFloatList> *self);

extern unsigned char g_cleanCombinerStates;
extern "C" void igAttrStackManager_FlushAttrs(igAttrStackManager *manager, igNonRefCountedAttrList *attrs);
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
extern "C" int igCommonTraversal_TraverseTimeTransform(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igTimeTransform *transform);
extern "C" int igCommonTraversal_TraverseShader2(Gap::Sg::igTraversal *base, Gap::Sg::igShader2 *shader);
extern "C" int igCommonTraversal_TraverseEnvironmentMapShader2(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igEnvironmentMapShader2 *shader);
extern "C" int igSelfShadowShader_TraverseEnvironmentMapShader2(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igEnvironmentMapShader2 *shader);
extern "C" int igCommonTraversal_TraverseModelViewMatrixBoneSelect(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igModelViewMatrixBoneSelect *select);
extern "C" int igCommonTraversal_TraverseBlendMatrixSelect(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igBlendMatrixSelect *select);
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
extern "C" int igFrustCullTraversal_ClassifyBound(Gap::Sg::igFrustCullTraversal *traversal, const Gap::Math::igAABox *box);
extern unsigned char g_compileKeepBound;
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

extern "C" igSmartPointer<igStringRefList> igFolder_ListDirectories(const Gap::Core::igFolder *folder);
extern "C" igSmartPointer<Gap::Gfx::igIndexArray> igGeometryAttr2_GetIndexArray(igGeometryAttr2 *attr);
extern "C" int igIntersectTraversal_TraverseGroup(Gap::Sg::igIntersectTraversal *traversal, Gap::Sg::igGroup *group);
extern "C" int igIntersectTraversal_TraverseTransform(Gap::Sg::igIntersectTraversal *traversal, Gap::Sg::igTransform *transform);
extern "C" int igIntersectTraversal_TraverseGeometry(Gap::Sg::igIntersectTraversal *self, Gap::Sg::igGeometry *geometry);
extern "C" void igSceneInfo_AppendCameraPaths(Gap::Sg::igSceneInfo *info, Gap::Sg::igNode *node, Gap::Sg::igGraphPath *path);
extern "C" int getSgMaxLightStateCount(void);
extern "C" int igAttrStackManager_GetLightStackCount(igMetaObject *meta);
extern "C" void igSimpleShader_SetPassState(igSimpleShaderDispatchView *shader, int pass, bool enable);
extern "C" int igSorter_ComparePackageDistance(const void *a, const void *b);
extern "C" int igSorter_ComparePackageTexture(const void *a, const void *b);
extern "C" int igSorter_ComparePackageTextureDistance(const void *a, const void *b);
extern "C" const float g_blurTapOffsets[8][2];
extern "C" int igProjectiveShadowShader_BuildBlurQuads(Gap::Attrs::igGeometryAttr **out, int width, int height, int *border);

extern "C" int igCommonTraversal_TraverseMultiTextureShader(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igMultiTextureShader *shader);

extern "C" int igDoubleList_GetMeta(void);
extern "C" int igDoubleList_GetElementSize(void);
extern "C" int igIntList_BinaryInsert(igIntList *list, int *value);

extern "C" void igDoubleList_TrimCapacity(Gap::Core::igDoubleList *list);

extern "C" int igCommonTraversal_TraverseActor(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igActor *actor);
extern "C" int igCommonTraversal_TraverseProjectiveShadowShader(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igProjectiveShadowShader *shader);
extern "C" int igCommonTraversal_TraverseDOFShader(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igDOFShader *shader);
extern "C" int igSelfShadowShader_BuildQuad(Gap::Attrs::igGeometryAttr **out);
extern "C" int igFrustCullTraversal_TraversePlanarShadowShader(Gap::Sg::igFrustCullTraversal *traversal, Gap::Sg::igPlanarShadowShader *shader);
extern "C" int igIntersectTraversal_TraverseNode(Gap::Sg::igTraversal *traversal, Gap::Core::igObject *object);
extern "C" int igTraversal_TraverseLeaf(void);
static inline int overrideName(igStringObjList *names, int i) {
    int text = ((igStringObj **)names->_data)[i]->_buffer;
    text = text == 0 ? ((int)g_stringObjEmptyText) : text;
    return text;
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
static inline int passStop(int r) {
    if (r == 2) {
        return 2;
    }
    return 0;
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

extern "C" igMatrix44f *igTransform_PushMatrix(Gap::Sg::igTransform *self, Gap::Sg::igCommonTraversal *traversal);
extern "C" int igTransform_TraverseChildrenAndPopMatrix(igMatrix44f *matrix, Gap::Sg::igTransform *self, Gap::Sg::igCommonTraversal *traversal);
extern "C" int igCommonTraversal_TraverseOverrideAttrSet(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igOverrideAttrSet *set);
extern "C" int igCommonTraversal_TraverseAttrSet(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igAttrSet *set);
extern "C" int igCommonTraversal_TraverseSelfShadowShader(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igSelfShadowShader *shader);
extern "C" int igTransform_CompileChildrenAndPopMatrix(igMatrix44f *matrix, Gap::Sg::igTransform *self, Gap::Sg::igCompileTraversal *traversal);
extern "C" int igCompileTraversal_TraverseJointTransform(Gap::Sg::igTraversal *base, Gap::Sg::igJoint *joint);

#endif
