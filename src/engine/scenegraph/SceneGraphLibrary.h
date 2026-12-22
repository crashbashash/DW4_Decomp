#ifndef DW4_SCENE_GRAPH_LIBRARY_H
#define DW4_SCENE_GRAPH_LIBRARY_H

#include <stdlib.h>
#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTDataList.h"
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
#include "dw4/support/softfloat.h"
#include "dw4/attrs/igMipMapAttr.h"
#include "dw4/core/igStringObj.h"
#include "dw4/core/igDriverDatabase.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igRegistry.h"
#include "dw4/datapump/igUtils.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igMatrix44fVu0.h"
#include "dw4/attrs/igLightAttr.h"
#include "dw4/gfx/GfxMetaEnums.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igStringRef.h"
#include "dw4/cri/sndf.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/core/igInternalStringPool.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igInfo.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igTimer.h"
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

static inline float keyLerp(float a, float b, float t) { return a + t * (b - a); }
/* The cubic Bezier curve through p0 and p3 with control points p1 and p2, by repeated interpolation. */
static inline float keyBezier(float p0, float p1, float p2, float p3, float t) {
    float q0 = keyLerp(p0, p1, t);
    float q1 = keyLerp(p1, p2, t);
    float q2 = keyLerp(p2, p3, t);
    return keyLerp(keyLerp(q0, q1, t), keyLerp(q1, q2, t), t);
}

/* The formats of a self-shadow map, by _shadowTexFormat. */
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
