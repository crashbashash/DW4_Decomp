#ifndef DW4_SCENEGRAPH_IGCOMMONTRAVERSAL_H
#define DW4_SCENEGRAPH_IGCOMMONTRAVERSAL_H

#include "dw4/scenegraph/igTraversal.h"
#include "dw4/attrs/igAttrDefaultManager.h"
#include "dw4/attrs/igMatrixOptStateAttr.h"
#include "dw4/attrs/igNonRefCountedAttrList.h"
#include "dw4/attrs/igNormalizeNormalsStateAttr.h"
#include "dw4/attrs/igTimeAttr.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringObjList.h"
#include "dw4/datapump/igLongStack.h"
#include "dw4/datapump/igNonRefCountedMatrixObjectList.h"
#include "dw4/gfx/igCapabilityManager.h"
#include "dw4/gfx/igVisualContext.h"
#include "dw4/scenegraph/igAttrStackManager.h"
#include "dw4/scenegraph/igBlendMatricesAttrPool.h"
#include "dw4/scenegraph/igMatrixObjectPool.h"
#include "dw4/scenegraph/igModelViewMatrixAttrPool.h"
#include "dw4/scenegraph/igNodeListList.h"
#include "dw4/scenegraph/igNonRefCountedTransformList.h"
#include "dw4/scenegraph/igProjectionMatrixAttrPool.h"
#include "dw4/scenegraph/igSorter.h"
#include "dw4/scenegraph/igTextureMatrixAttrPool.h"
#include "dw4/scenegraph/igTimeAttrPool.h"
#include "dw4/scenegraph/igTransformStack.h"
#include "dw4/scenegraph/igVertexBlendMatrixAttrPool.h"
#include "dw4/scenegraph/igVertexBlendMatrixListAttrPool.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/attrs/igModelViewMatrixAttr.h"
#include "dw4/scenegraph/igAttrStack.h"
#include "dw4/scenegraph/igTransform.h"

namespace Gap {
namespace Sg {
/* The traversal that draws. It keeps the matrices and attributes in force, and hands the geometry to a sorter.
 * 472 bytes. */
class igCommonTraversal : public igTraversal {
public:
    enum COMMON_TRAVERSAL_FLAG { START_BIT = 0, END_BIT = 1 };
    enum SEPARATE_OUTPUT_PASS { DEFAULT_PASS = 0, FIRST_PASS = 1, OPAQUE_PASS = 2, TRANSPARENT_PASS = 3 };
    igSmartPointer<igCapabilityManager> _capabilityManager; /* +32 */
    igSmartPointer<igAttrDefaultManager> _defaultManager; /* +36 */
    long long _timeLongBuf;                        /* +40 */
    bool _timeBuffered;                            /* +48 */
    bool _jointGraphRootTraversed;                 /* +49 */
    char _pad50[2];
    igSmartPointer<igAttrStackManager> _attrStack; /* +52 */
    igSmartPointer<igTransformStack> _transformStack; /* +56 */
    igSmartPointer<igVisualContext> _vc;           /* +60 */
    igSmartPointer<igNonRefCountedAttrList> _flushedAttrs; /* +64 */
    igSmartPointer<igSorter> _sorter;              /* +68 */
    igSmartPointer<igModelViewMatrixAttrPool> _matrixPool; /* +72 */
    igSmartPointer<igTimeAttrPool> _timePool;      /* +76 */
    igSmartPointer<igVertexBlendMatrixAttrPool> _blendMatrixPool; /* +80 */
    igSmartPointer<igTextureMatrixAttrPool> _texMatPool; /* +84 */
    igSmartPointer<igVertexBlendMatrixListAttrPool> _vertexBlendMatListPool; /* +88 */
    igSmartPointer<igMatrixObjectPool> _matrixObjectPool; /* +92 */
    igSmartPointer<igProjectionMatrixAttrPool> _projectionMatrixPool; /* +96 */
    igMatrix44f _viewMat;                          /* +100 */
    igMatrix44f _viewMatInv;                       /* +164 */
    int _modeMask;                                 /* +228 */
    igSmartPointer<igMatrixOptStateAttr> _matrixOptimization; /* +232 */
    igSmartPointer<igNormalizeNormalsStateAttr> _normalizeNormalsEnable; /* +236 */
    igSmartPointer<igLongStack> _timeStack;        /* +240 */
    igSmartPointer<igNonRefCountedMatrixObjectList> _matrixObjectList; /* +244 */
    igSmartPointer<igNonRefCountedTransformList> _boneMatrixPaletteList; /* +248 */
    igSmartPointer<igNonRefCountedTransformList> _blendMatrixPaletteList; /* +252 */
    igSmartPointer<igIntList> _blendMatrixPaletteLengths; /* +256 */
    igSmartPointer<igStringObjList> _segmentOverrideNames; /* +260 */
    igSmartPointer<igNodeListList> _segmentOverrideStacks; /* +264 */
    igSmartPointer<igBlendMatricesAttrPool> _blendMatricesAttrPool; /* +268 */
    igMatrix44f _projMat;                          /* +272 */
    igSmartPointer<igTimeAttr> _defaultTimeAttr;   /* +336 */
    int _jointChainCount;                          /* +340 */
    igMatrix44f _jointMvmBase;                     /* +344 */
    igMatrix44f _jointMvmInverseBase;              /* +408 */
    IG_OBJECT_DEFINE(igCommonTraversal)
    inline igAttrStackManager *getAttrStackManager() { return _attrStack; }
    inline igSorter *getSorter() { return _sorter; }
    inline igMatrix44f *getTopMatrix() const {
        igAttrStack *stack = _attrStack->getStack(igModelViewMatrixAttr::getClassMeta());
        igModelViewMatrixAttr *mvm = (igModelViewMatrixAttr *)stack->getTopOrDefault();
        return mvm->getMatrix();
    }
    inline igMatrix44f *getInverseViewMatrix() const { return (igMatrix44f *)&_viewMatInv; }
    inline igMatrix44f *getProjectionMatrix() { return &_projMat; }
protected:
    static igMetaField *k_attrStack;
    static igMetaField *k_transformStack;
    static igMetaField *k_vc;
private:
    static igMetaField *k_capabilityManager;
    static igMetaField *k_defaultManager;
protected:
    static igMetaField *k_flushedAttrs;
    static igMetaField *k_sorter;
    static igMetaField *k_matrixPool;
    static igMetaField *k_timePool;
    static igMetaField *k_blendMatrixPool;
    static igMetaField *k_texMatPool;
    static igMetaField *k_vertexBlendMatListPool;
    static igMetaField *k_matrixObjectPool;
    static igMetaField *k_projectionMatrixPool;
    static igMetaField *k_viewMat;
    static igMetaField *k_viewMatInv;
    static igMetaField *k_modeMask;
    static igMetaField *k_matrixOptimization;
    static igMetaField *k_normalizeNormalsEnable;
    static igMetaField *k_timeStack;
    static igMetaField *k_matrixObjectList;
private:
    static igMetaField *k_timeLongBuf;
    static igMetaField *k_timeBuffered;
protected:
    static igMetaField *k_boneMatrixPaletteList;
    static igMetaField *k_blendMatrixPaletteList;
    static igMetaField *k_blendMatrixPaletteLengths;
    static igMetaField *k_segmentOverrideNames;
    static igMetaField *k_segmentOverrideStacks;
    static igMetaField *k_blendMatricesAttrPool;
    static igMetaField *k_projMat;
    static igMetaField *k_defaultTimeAttr;
    static igMetaField *k_jointChainCount;
    static igMetaField *k_jointMvmBase;
    static igMetaField *k_jointMvmInverseBase;
    static igMetaField *k_jointGraphRootTraversed;
private:
    static igTraversalFunctionList *travProcs;
public:
    static void registerClass(igMetaObject *meta);
protected:
    void cacheTravProcs() { _travProcs = travProcs; }
public:
    static void _registerClass(igTraversalFunctionList *tpl, igMetaObject *meta);
    inline static igTraversalFunctionList *_getTraversalFunctions() { return travProcs; }
    inline static void _setTraversalFunctions(igTraversalFunctionList *list) { travProcs = list; }
    static void userRegister();
    static void userUnregister();
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
private:
    static void arkRegisterUser();
public:
    inline void setCapabilityManager(igCapabilityManager *capabilityManagerParam) { _capabilityManager = capabilityManagerParam; }
    inline igCapabilityManager *getCapabilityManager() const { return _capabilityManager; }
    inline void setDefaultManager(igAttrDefaultManager *defaultManagerParam) { _defaultManager = defaultManagerParam; }
    inline igAttrDefaultManager *getDefaultManager() const { return _defaultManager; }
    virtual void setVisualContext(igVisualContext *vc);
    inline virtual void setSorter(igSorter *so) { _sorter = so; }
    virtual igDisplayListAttr *getOutput();
    virtual void reset();
    virtual void pushTime(long long t);
    virtual void popTime();
    void setup(igAttrDefaultManager *defaultManager, igCapabilityManager *capabilityManager);
    void setViewMatrix(const igMatrix44f *mat);
    void setFrustum(float left, float right, float bottom, float top, float nearval, float farval);
    void setPerspective(float hfov, float vfov, float aspect, float zNear, float zFar);
    igModelViewMatrixAttr *pushMatrix(igMatrix44f *m);
    void popMatrix();
    void pushSegmentOverride(const char *segmentName, igNode *override);
    igNode *popSegmentOverride(const char *segmentName);
    igNode *getSegmentOverride(const char *segmentName);
    inline virtual long long getTimeAsLong() {
        if (_timeStack->isEmpty()) {
            if (!_timeBuffered) {
                if (_userTimeState) {
                    _timeLongBuf = _timeLong;
                } else {
                    _timeLongBuf = g_globalTimer->getTimeAsLong();
                }
                _timeBuffered = true;
            }
            return _timeLongBuf;
        }
        return _timeStack->getTop();
    }
    inline virtual void setTimeAsLong(long long time) {
        if (_timeStack->isEmpty()) {
            _timeBuffered = false;
            _timeLong = time;
        } else {
            _timeStack->setTop(time);
        }
    }
    void begin(igNode *root);
    void end(igNode *root);
    inline void pushBoneMatrixPalette(igMatrix44f *palette) { _boneMatrixPaletteList->append((igTransform *)palette); }
    inline void popBoneMatrixPalette() { _boneMatrixPaletteList->removeLast(); }
    inline void pushBlendMatrixPalette(igMatrix44f *palette, int length) {
        _blendMatrixPaletteList->append((igTransform *)palette);
        _blendMatrixPaletteLengths->append(length);
    }
    inline void popBlendMatrixPalette() { _blendMatrixPaletteList->removeLast(); _blendMatrixPaletteLengths->removeLast(); }
    inline igNonRefCountedTransformList *getBoneMatrixPaletteList() { return _boneMatrixPaletteList; }
    inline igNonRefCountedTransformList *getBlendMatrixPaletteList() { return _blendMatrixPaletteList; }
    inline igMatrix44f *getCurrentBoneMatrixPalette() {
        if (getBoneMatrixPaletteList()->getCount() > 0) {
            return (igMatrix44f *)getBoneMatrixPaletteList()->getLast();
        }
        return 0;
    }
    inline igMatrix44f *getCurrentBlendMatrixPalette() {
        if (getBlendMatrixPaletteList()->getCount() > 0) {
            return (igMatrix44f *)getBlendMatrixPaletteList()->getLast();
        }
        return 0;
    }
private:
    static void _classDestructor();
};
}
}

namespace Gap {
namespace Sg {

/* The function a common traversal calls for a node of each class (alchemy-kit_202309 igSg/igCommonTraverseFunctions.h;
 * the classes it no longer has are named after the same pattern). */
IG_TRAVERSAL_RETURN igCommonTraverseSwitch(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseMorphInstance(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseMorphInstance2(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseMultiResolutionMeshInstance(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseActor(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseJoint(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseInverseKinematicsHandle(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseInverseKinematicsJoint(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseInverseKinematicsSolver(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseBillboard(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseOverrideAttributeSet(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseAttributeSet(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseGeometry(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseTransform(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseLightSet(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseCompiledGraph(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseLightStateSet(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseLod(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseBumpMapShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseCartoonShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseMultiTextureShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraversePlanarShadowShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseProjectiveShadowShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseSelfShadowShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseDOFShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseTransformRecorder(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseTimeTransform(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseShader2(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseEnvironmentMapShader2(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseModelViewMatrixBoneSelect(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseBlendMatrixSelect(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseSegment(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCommonTraverseTimeSwitch(igTraversal *traversal, igObject *object);
}
}

#endif
