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
#include "dw4/scenegraph/igAttrStackManager.h"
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
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igMatrix44fVu0.h"
#include "dw4/attrs/igLightAttr.h"
#include "dw4/gfx/GfxMetaEnums.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igStringRef.h"
#include "dw4/cri/sndf.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/game/beModelCtrlInfo.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igMetaObjectList.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igInfo.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igCharArrayMetaField.h"
#include "dw4/core/igCharMetaField.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/core/igDirectory.h"
#include "dw4/core/igDoubleMetaField.h"
#include "dw4/core/igEnumMetaField.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igFloatMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igLongMetaField.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/core/igObjectStringMap.h"
#include "dw4/core/igPointerList.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igResource.h"
#include "dw4/core/igStringMetaField.h"
#include "dw4/core/igStringObjList.h"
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
#include "dw4/maths/igVolume.h"

typedef void (*igMetaObjectCallback)();

#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igUnsignedIntMetaField.h"
#include "dw4/support/emptyString.h"
#include "dw4/attrs/igTextureCubeAttr.h"
#include "dw4/datapump/igMatrixObject.h"
#include "dw4/datapump/igCompressVec.h"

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

/* The matrix fields of two classes the game does not register. */
extern "C" igMetaField *g_igInverseKinematicsHandle_matrixField;
extern "C" igMetaField *g_igInverseKinematicsJoint_matrixField;
/* Builds the billboard rotation in `matrix` from its up vector and the direction to the viewer. */

extern "C" igMetaField *g_igVertexBlendMatrixAttr_mField[4];

extern "C" void igCreateSphereMap(Gap::Attrs::igTextureCubeAttr *texture);

extern "C" float g_outerFrustCullScaleInverse;
extern "C" float g_fullFrustCullScale;

extern "C" int text_system[4];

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

/* The formats of a self-shadow map, by _shadowTexFormat. */
extern "C" const int g_shadowTexFormats[3];

extern "C" int g_maxLightStateCount;

extern Gap::Sg::igRenderPackageList *g_sortedPackages; /* the packages whose indices are being sorted */

extern "C" void SceneGraphLibrary_MarkRegistered(void);

extern "C" igSmartPointer<igFloatList> *igSmartPointer_igFloatList_Construct(igSmartPointer<igFloatList> *self);

extern unsigned char g_cleanCombinerStates;
extern "C" void igAttrStackManager_FlushAttrs(igAttrStackManager *manager, igNonRefCountedAttrList *attrs);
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
extern unsigned char g_compileKeepBound;
/* The kit's igObjectList::get, which returns the pointer. */
static inline Gap::Core::igObject *objectAt(const Gap::Core::igObjectList *list, int index) { return list->get(index); }
/* The kit's igObject::isNotOfType. */
static inline bool isNotOfType(const Gap::Core::igObject *object, const igMetaObject *meta) { return !object->isOfType(meta); }

extern "C" igSmartPointer<igStringRefList> igFolder_ListDirectories(const Gap::Core::igFolder *folder);
extern "C" int getSgMaxLightStateCount(void);
/* Eight-sample jitter offsets, in unit coordinates. */
extern "C" const float g_blurTapOffsets[8][2];

extern "C" int igDoubleList_GetMeta(void);
extern "C" int igDoubleList_GetElementSize(void);

extern "C" void igDoubleList_TrimCapacity(Gap::Core::igDoubleList *list);

extern "C" int igSelfShadowShader_BuildQuad(Gap::Attrs::igGeometryAttr **out);
static inline Gap::Sg::IG_TRAVERSAL_RETURN passStop(Gap::Sg::IG_TRAVERSAL_RETURN r) {
    if (r == Gap::Sg::IG_TRAVERSAL_STOP) {
        return Gap::Sg::IG_TRAVERSAL_STOP;
    }
    return Gap::Sg::IG_TRAVERSAL_CONTINUE;
}

typedef igTDataList<AttrObjectStack *> AttrObjectStackList;

static inline igObject *topAttr(AttrObjectStack *stack) {
    int n = stack->_count;
    if (n == 0) {
        return 0;
    }
    return stack->get(n - 1);
}
namespace Gap {
namespace Sg {
int getLightStackCount(igMetaObject *meta);
void buildRotation(float *matrix, const float *up, const float *direction);
/* The bounds of a geometry attribute's vertices. */
void getGeometryBound(Gap::Attrs::igGeometryAttr *geometry, igVec3f *min, igVec3f *max);
void getGeometryBound(igGeometryAttr2 *geometry, igVec3f *min, igVec3f *max);
/* The halves of a transform's traversal: its matrix goes on the stack, its children follow. */
igMatrix44f *pushTransformMatrix(igTransform *self, igCommonTraversal *traversal);
IG_TRAVERSAL_RETURN traverseChildrenAndPopMatrix(igMatrix44f *matrix, igTransform *self, igCommonTraversal *traversal);
igMatrix44f *compileTransformMatrix(igTransform *self, igCompileTraversal *traversal);
IG_TRAVERSAL_RETURN compileChildrenAndPopMatrix(igMatrix44f *matrix, igTransform *self, igCompileTraversal *traversal);
}
}
#endif
