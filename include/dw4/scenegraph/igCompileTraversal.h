#ifndef DW4_SCENEGRAPH_IGCOMPILETRAVERSAL_H
#define DW4_SCENEGRAPH_IGCOMPILETRAVERSAL_H

#include "dw4/scenegraph/igTraversal.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/attrs/igBlendMatrixPaletteAttrList.h"
#include "dw4/attrs/igModelViewMatrixAttrList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/datapump/igNonRefCountedMatrixObjectList.h"
#include "dw4/maths/igAABox.h"
#include "dw4/scenegraph/igCompiledTransformList.h"
#include "dw4/scenegraph/igEnvironmentMapShader2List.h"
#include "dw4/scenegraph/igNonRefCountedTransformList.h"

namespace Gap {
namespace Sg {
/* Turns a graph into one flat list of attributes, for a compiled graph. 520 bytes. */
class igCompileTraversal : public igCommonTraversal {
public:
    igSmartPointer<igModelViewMatrixAttrList> _mvmList; /* +472 */
    igSmartPointer<igCompiledTransformList> _xformInfoList; /* +476 */
    igSmartPointer<igNonRefCountedMatrixObjectList> _moList; /* +480 */
    bool _containsShader;                          /* +484 */
    char _pad485[3];
    igSmartPointer<igAABox> _bound;                /* +488 */
    igSmartPointer<igNonRefCountedTransformList> _transformList; /* +492 */
    bool _isSkin;                                  /* +496 */
    char _pad497[3];
    igSmartPointer<igEnvironmentMapShader2List> _environmentShader2List; /* +500 */
    igSmartPointer<igBlendMatrixPaletteAttrList> _bmpaList; /* +504 */
    int _jointChainCount_;                         /* +508 */
    int _jointBaseMvmIndex;                        /* +512 */
    int _currentBoneIndex;                         /* +516 */
    IG_OBJECT_DEFINE(igCompileTraversal)
    static igMetaField *k_mvmList;
    static igMetaField *k_xformInfoList;
    static igMetaField *k_moList;
    static igMetaField *k_containsShader;
    static igMetaField *k_bound;
    static igMetaField *k_transformList;
    static igMetaField *k_isSkin;
protected:
    static igMetaField *k_environmentShader2List;
public:
    static igMetaField *k_bmpaList;
    static igMetaField *k_jointChainCount;
    static igMetaField *k_jointBaseMvmIndex;
    static igMetaField *k_currentBoneIndex;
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
    virtual void reset();
    virtual void begin(igNode *root);
    virtual void end(igNode *root);
private:
    static void _classDestructor();
};
}
}

namespace Gap {
namespace Sg {

/* The function a compile traversal calls for a node of each class, after igCompileTraverseTransform
 * (alchemy-kit_202309 igOpt/igCompileTraversal.h). */
IG_TRAVERSAL_RETURN igCompileTraverseTransform(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseJoint(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseGeometry(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseProjectiveShadowShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseDOFShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseMultiTextureShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseCartoonShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseBumpMapShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraversePlanarShadowShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseShader(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseEnvironmentMapShader2(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseModelViewMatrixBoneSelect(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseBlendMatrixSelect(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseCompiledGraph(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseActor(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igCompileTraverseSegment(igTraversal *traversal, igObject *object);
}
}

#endif
