#ifndef DW4_SCENEGRAPH_IGFRUSTCULLTRAVERSAL_H
#define DW4_SCENEGRAPH_IGFRUSTCULLTRAVERSAL_H

#include "dw4/scenegraph/igTraversal.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/attrs/igClippingStateAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igAABox.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igSg.h"
#include "dw4/maths/igMatrix44f.h"

extern "C" {

/* Where a box lies: inside the frustum, outside, across an edge the hardware has to clip at, or across one but inside
 * the window the hardware's scissoring covers, or the smaller one of the outer cull scale. */
enum igFrustCullResult {
    FRUST_CULL_INSIDE = 1,
    FRUST_CULL_OUTSIDE = 2,
    FRUST_CULL_CLIPPED = 3,
    FRUST_CULL_INSIDE_SCISSOR_WINDOW = 4,
    FRUST_CULL_INSIDE_WINDOW = 5
};

}

namespace Gap {
namespace Sg {

/* The functions of a culling traversal (alchemy-kit_202309 igSg/igFrustCullTraversal.h). */
IG_TRAVERSAL_RETURN igFrustCullNode(igTraversal *traversal, igObject *object);
IG_TRAVERSAL_RETURN igFrustCullPlanarShadowShader(igTraversal *traversal, igObject *object);
}
}

class igVec3f;
namespace Gap {
namespace Sg {
/* A drawing traversal that leaves out what lies outside the view, and clips only what crosses its edge. 560 bytes. */
class igFrustCullTraversal : public igCommonTraversal {
public:
    enum FRUST_CULL_TRAVERSAL_FLAG { FRUST_CULL = 1 << 9 };
    igSmartPointer<igAABox> _boundingBox;          /* +472 */
    igMatrix44f _compMat;                          /* +476 */
    const igMatrix44f *_curMVMat;                  /* +540 */
    const igMatrix44f *_curProjectionMat;          /* +544 */
    igSmartPointer<igClippingStateAttr> _cd;       /* +548 */
    float _outerFrustCullScale;                    /* +552 */
    float _outerScissorWindowScale;                /* +556 */
    IG_OBJECT_DEFINE(igFrustCullTraversal)
    static igMetaField *k_boundingBox;
private:
    static igMetaField *k_compMat;
public:
    static igMetaField *k_curMVMat;
    static igMetaField *k_curProjectionMat;
    static igMetaField *k_cd;
protected:
    static igMetaField *k_outerFrustCullScale;
public:
    static igMetaField *k_outerScissorWindowScale;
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
private:
    static void arkRegisterUser();
public:
    virtual void end(igNode *root);
    virtual void reset();
    bool setOuterFrustCullScale(float outerFrustCullScaleParam);
    void computeCompositeMatrix(const igMatrix44f *mat, const igMatrix44f *proj);
    static int testBox(const igVec3f &min, const igVec3f &max, const igMatrix44f &modelViewProj);
    static int testBoxAgainstMatrix(const float *matrix, const float *boxMin, const float *boxMax); /* our name */
    int testBound(const igAABox *box); /* our name */
    IG_TRAVERSAL_RETURN traverseTested(igNode *node, int result);
    inline bool isCompositeMatrixCurrent(const igMatrix44f *mat, const igMatrix44f *proj) { return _curMVMat == mat && _curProjectionMat == proj; }
    inline void updateCompositeMatrix(const igMatrix44f *mat, const igMatrix44f *proj) { if (!isCompositeMatrixCurrent(mat, proj)) computeCompositeMatrix(mat, proj); }
    inline const igMatrix44f *getCompositeMatrix() { return &_compMat; }
    inline igClippingStateAttr *getClippingStateAttr() { return _cd; }
private:
    static void _classDestructor();
};
}
}

#endif
