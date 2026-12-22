#ifndef DW4_SCENE_GRAPH_LIBRARY_H
#define DW4_SCENE_GRAPH_LIBRARY_H

#include <stdlib.h>
/* The lists first, and in this order: the compiler writes their shared functions in the reverse of it, and that is how they
 * stand in the original. */
#include "dw4/core/igIntList.h"
#include "dw4/core/igUnsignedIntList.h"
#include "dw4/scenegraph/igTraversalFunctionList.h"
#include "dw4/scenegraph/igNonRefCountedNodeList.h"
#include "dw4/scenegraph/igNodeList.h"
#include "dw4/scenegraph/igNodeListList.h"
#include "dw4/scenegraph/igNonRefCountedTransformList.h"
#include "dw4/scenegraph/igTransformList.h"
#include "dw4/scenegraph/igNonRefCountedAttrStackManagerList.h"
#include "dw4/scenegraph/igRenderPackageList.h"
#include "dw4/scenegraph/igAttrStackList.h"
#include "dw4/scenegraph/igGeometryList.h"
#include "dw4/scenegraph/igCompiledTransformList.h"
#include "dw4/scenegraph/igSkinList.h"
#include "dw4/scenegraph/igAnimationModifierList.h"
#include "dw4/scenegraph/igSkeletonBoneInfoList.h"
#include "dw4/scenegraph/igSkeletonList.h"
#include "dw4/scenegraph/igShaderFactoryList.h"
#include "dw4/scenegraph/igModelViewMatrixBoneSelectList.h"
#include "dw4/scenegraph/igAnimationBindingList.h"
#include "dw4/scenegraph/igAnimationTrackList.h"
#include "dw4/scenegraph/igAnimationTransitionPointList.h"
#include "dw4/scenegraph/igAnimationTransitionDefinitionList.h"
#include "dw4/scenegraph/igAnimationList.h"
#include "dw4/scenegraph/igGraphPathList.h"
#include "dw4/scenegraph/igEnvironmentMapShader2List.h"
#include "dw4/scenegraph/igAnimationCombinerBoneInfoList.h"
#include "dw4/scenegraph/igAnimationCombinerBoneInfoListList.h"
#include "dw4/scenegraph/igAnimationStateList.h"
#include "dw4/scenegraph/igAppearanceList.h"
#include "dw4/scenegraph/igAnimationCombinerList.h"
#include "dw4/scenegraph/igActorList.h"

#include "dw4/attrs/igAlphaFunctionAttr.h"
#include "dw4/attrs/igAlphaStateAttr.h"
#include "dw4/attrs/igClearAttr.h"
#include "dw4/attrs/igColorMaskAttr.h"
#include "dw4/attrs/igDepthStateAttr.h"
#include "dw4/attrs/igFogStateAttr.h"
#include "dw4/attrs/igGenericAttrDefaultManager.h"
#include "dw4/attrs/igGeometryAttr1_5.h"
#include "dw4/attrs/igGeometryMaskAttr.h"
#include "dw4/attrs/igGeometrySetAttr.h"
#include "dw4/attrs/igLightingStateAttr.h"
#include "dw4/attrs/igPixelPipelineModeAttr.h"
#include "dw4/attrs/igStencilFunctionAttr.h"
#include "dw4/attrs/igTextureMatrixStateAttr.h"
#include "dw4/attrs/igTextureStateAttr.h"
#include "dw4/attrs/igVertexBlendStateAttr.h"
#include "dw4/attrs/igVisualContextAttrDefaultManager.h"
#include "dw4/core/__internalObjectList.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igCharArrayMetaField.h"
#include "dw4/core/igCompoundMetaField.h"
#include "dw4/core/igDoubleMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igObjectDirEntry.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igResource.h"
#include "dw4/core/igUnsignedCharArrayMetaField.h"
#include "dw4/core/igUnsignedIntMetaField.h"
#include "dw4/core/igUnsignedLongMetaField.h"
#include "dw4/datapump/igBoolObject.h"
#include "dw4/datapump/igFloatObject.h"
#include "dw4/datapump/igIntObject.h"
#include "dw4/gfx/igGenericCapabilityManager.h"
#include "dw4/gfx/igPsx2MultiTextureExt.h"
#include "dw4/gfx/igVisualContextCapabilityManager.h"
#include "dw4/maths/igMatrix44fMetaField.h"
#include "dw4/maths/igVec3fMetaField.h"
#include "dw4/maths/igVec4fMetaField.h"
#include "dw4/scenegraph/igActorInfo.h"
#include "dw4/scenegraph/igAnimationCombinerBoneInfoPool.h"
#include "dw4/scenegraph/igAnimationStatePool.h"
#include "dw4/scenegraph/igBillboard.h"
#include "dw4/scenegraph/igBlendMatrixSelect.h"
#include "dw4/scenegraph/igBoundingBoxesMaker.h"
#include "dw4/scenegraph/igCamera.h"
#include "dw4/scenegraph/igCompressedAnimationSequenceQS.h"
#include "dw4/scenegraph/igEnbayaAnimationState.h"
#include "dw4/scenegraph/igEnbayaContextPool.h"
#include "dw4/scenegraph/igEnbayaTransformSource.h"
#include "dw4/scenegraph/igIniShaderFactory.h"
#include "dw4/scenegraph/igLightSet.h"
#include "dw4/scenegraph/igLightStateSet.h"
#include "dw4/scenegraph/igLod.h"
#include "dw4/scenegraph/igOverrideAttrSet.h"
#include "dw4/scenegraph/igPlanarShadowShader.h"
#include "dw4/scenegraph/igProjectiveShadowShader.h"
#include "dw4/scenegraph/igPsx2EnvironmentMapShader.h"
#include "dw4/scenegraph/igSceneInfo.h"
#include "dw4/scenegraph/igSegment.h"
#include "dw4/scenegraph/igShaderInfo.h"
#include "dw4/scenegraph/igSwitch.h"
#include "dw4/scenegraph/igTransformRecorder.h"
#include "dw4/scenegraph/igTransformSequence1_5.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTDataList.h"
#include "dw4/gfx/igComponentEditInfo.h"
#include "dw4/maths/igMath.h"
#include "dw4/datapump/igUtils.h"
#include "dw4/core/igTimer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igActor.h"
#include "dw4/enbaya/PgAnimationContext.h"
#include "dw4/enbaya/PgMemoryManagement.h"
#include "dw4/scenegraph/igBumpMapShader.h"
#include "dw4/scenegraph/igCartoonShader.h"
#include "dw4/scenegraph/igDOFShader.h"
#include "dw4/scenegraph/igFrustCullTraversal.h"
#include "dw4/scenegraph/igCompiledGraph.h"
#include "dw4/scenegraph/igHit.h"
#include "dw4/scenegraph/igIntersectTraversal.h"
#include "dw4/scenegraph/igInverseKinematics.h"
#include "dw4/scenegraph/igJoint.h"
#include "dw4/scenegraph/igSelfShadowShader.h"
#include "dw4/scenegraph/igShader.h"
#include "dw4/scenegraph/igTimeSwitch.h"
#include "dw4/scenegraph/igMorphInstance.h"
#include "dw4/scenegraph/igIniShaderManager.h"
#include "dw4/scenegraph/igShaderFunction.h"
#include "dw4/scenegraph/igSimpleShader.h"
#include "dw4/scenegraph/igEnbayaAnimationSource.h"
#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/scenegraph/igTransformSource.h"
#include "dw4/scenegraph/igTraversal.h"
#include "dw4/attrs/igGeometryAttr2.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/scenegraph/igCompileTraversal.h"
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "dw4/attrs/igMipMapAttr.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igDriverDatabase.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igRegistry.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igMatrix44fVu0.h"
#include "dw4/attrs/igLightAttr.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/core/igStringRef.h"
#include "dw4/cri/sndf.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/maths/igVec3fList.h"
#include "dw4/support/typecast.h"
#include "dw4/maths/igIntersect.h"
#include "dw4/maths/igQuaternionf.h"
#include "dw4/maths/igVec4f.h"

#include "dw4/support/emptyString.h"
#include "dw4/attrs/igTextureCubeAttr.h"
#include "dw4/datapump/igMatrixObject.h"
#include "dw4/datapump/igCompressVec.h"

/* The live attribute stack managers, and the registered attribute types each new manager builds stacks for. */
extern igNonRefCountedAttrStackManagerList *g_attrStackManagers; /* every manager there is */

extern igObjectList *g_attrStackManagerAttrMetas; /* the registered concrete attribute classes */


extern float g_outerFrustCullScaleInverse;
extern float g_fullFrustCullScale;

/* The places of a sequence's three kinds of keys in _interpolationMethod. */
enum { TRANSLATION_KEYS, ROTATION_KEYS, SCALE_KEYS };

static inline float keyLerp(float a, float b, float t) { return a + t * (b - a); }
/* The cubic Bezier curve through p0 and p3 with control points p1 and p2, by repeated interpolation. */
static inline float keyBezier(float p0, float p1, float p2, float p3, float t) {
    float q0 = keyLerp(p0, p1, t);
    float q1 = keyLerp(p1, p2, t);
    float q2 = keyLerp(p2, p3, t);
    return keyLerp(keyLerp(q0, q1, t), keyLerp(q1, q2, t), t);
}

/* Grows [min, max] to cover [boxMin, boxMax], one component at a time. */
static inline void extendBox(igVec3f &min, igVec3f &max, const igVec3f &boxMin, const igVec3f &boxMax) {
    if (boxMin[0] < min[0]) min[0] = boxMin[0];
    if (boxMax[0] > max[0]) max[0] = boxMax[0];
    if (boxMin[1] < min[1]) min[1] = boxMin[1];
    if (boxMax[1] > max[1]) max[1] = boxMax[1];
    if (boxMin[2] < min[2]) min[2] = boxMin[2];
    if (boxMax[2] > max[2]) max[2] = boxMax[2];
}

/* The formats of a self-shadow map, by _depthIndex. */
extern "C" const int g_shadowTexFormats[3];

extern "C" int g_maxLightStateCount;

extern igRenderPackageList *g_sortedPackages; /* the packages whose indices are being sorted */

namespace Gap {
void _libIGSg_Init();
}

extern bool g_cleanCombinerStates;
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
extern bool g_compileKeepBound;

/* Eight-sample jitter offsets, in unit coordinates. */
extern "C" const float g_blurTapOffsets[8][2];

namespace Gap {
namespace Sg {
/* What a node's function answers for its children: only a stop goes up to the parent. */
static inline IG_TRAVERSAL_RETURN stopOrContinue(IG_TRAVERSAL_RETURN result) {
    if (result == IG_TRAVERSAL_STOP) {
        return IG_TRAVERSAL_STOP;
    }
    return IG_TRAVERSAL_CONTINUE;
}
void igCreateSphereMap(igTextureCubeAttr *texture);
int getMaxLightStateCount();
int getLightStackCount(igMetaObject *meta);
void buildRotation(float *matrix, const float *up, const float *direction);
/* The bounds of a geometry attribute's vertices. */
void getGeometryBound(igGeometryAttr *geometry, igVec3f *min, igVec3f *max);
void getGeometryBound(igGeometryAttr2 *geometry, igVec3f *min, igVec3f *max);
/* The halves of a transform's traversal: its matrix goes on the stack, its children follow. */
igMatrix44f *pushTransformMatrix(igTransform *self, igCommonTraversal *traversal);
IG_TRAVERSAL_RETURN traverseChildrenAndPopMatrix(igMatrix44f *matrix, igTransform *self, igCommonTraversal *traversal);
igMatrix44f *compileTransformMatrix(igTransform *self, igCompileTraversal *traversal);
IG_TRAVERSAL_RETURN compileChildrenAndPopMatrix(igMatrix44f *matrix, igTransform *self, igCompileTraversal *traversal);
}
}
#endif
