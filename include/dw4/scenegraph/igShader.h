#ifndef DW4_SCENEGRAPH_IGSHADER_H
#define DW4_SCENEGRAPH_IGSHADER_H

#include "dw4/support/gap_classes.h"
#include "dw4/attrs/igAttrListList.h"
#include "dw4/attrs/igModelViewMatrixAttrList.h"
#include "dw4/core/igBitMask.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igGroup.h"
#include "dw4/scenegraph/igSg.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igMatrix44fList.h"

namespace Gap {
namespace Sg {

/* Alchemy's multi-pass shaders. The game registers none of these classes; the scene graph keeps the code that
 * traverses them, and the shader factories make igShader2's subclasses. */

/* The kit's igShader (alchemy-kit_202309 igSg/igShader.h): a list of attributes for each pass, with a matrix and
 * its attribute where the pass has one. */
class igShader : public igGroup {
public:
    IG_OBJECT_DEFINE(igShader)
    static igMetaField *k_attrLists;
    static igMetaField *k_defaultPass;
    static igMetaField *k_passInherit;
    static igMetaField *k_transformList;
    static igMetaField *k_mvmList;
    static igMetaField *k_passMask;
    static igMetaField *k_childMode;
    enum CHILD_MODE { ONE_PER_PASS, ALL_PER_PASS };
    igSmartPointer<igAttrListList> _attrLists;                                             /* +32 */
    int _defaultPass;                                                                      /* +36 */
    bool _passInherit;                                                                     /* +40 */
    igSmartPointer<igMatrix44fList> _transformList;                                        /* +44 */
    igSmartPointer<igModelViewMatrixAttrList> _mvmList;                                    /* +48 */
    igSmartPointer<igBitMask> _passMask;                                                   /* +52 */
    int _childMode;                                                                        /* +56 */
    inline igAttrList *getPassAttrs(int pass) const { return _attrLists->get(pass); }
    inline int getPassCount() const { return _attrLists->getCount(); }
    igAttr *getAttr(int pass, int index);
    const igMatrix44f *getMatrix(int pass);
    igModelViewMatrixAttr *getModelViewMatrix(int pass);
    bool getPassState(int pass) const;
};

/* A shader of texture stages. optimizePasses() merges its passes into as few as the hardware's stages allow and leaves
 * them in _platformAttrLists. */
class igMultiTextureShader : public Gap::Sg::igShader {
public:
    static igMetaObject *_Meta;
    static inline igMetaObject *getClassMeta() { return _Meta; }
    unsigned short _numTextureStages;                                                      /* +60 */
    unsigned short _numTotalPasses;                                                        /* +62 */
    bool _isOptimized;                                                                     /* +64 */
    igSmartPointer<igAttrListList> _platformAttrLists;                                     /* +68 */
    inline igAttrList *getPlatformPassAttrs(int pass) const { return _platformAttrLists->get(pass); }
    inline int getPlatformPassCount() const { return _platformAttrLists->getCount(); }
    inline void appendPlatformAttr(int pass, igAttr *attr) { _platformAttrLists->get(pass)->append(attr); }
    int processFunction(igTextureFunctionAttr *multitextureFunction, igTextureFunctionAttr *textureFunctionMultipass, igBlendFunctionAttr *blendFunction, bool testOnly = false);
    void optimizePasses();
};

/* A shader that draws itself: configured for the hardware once, then updated and shaded each traversal. */
class igShader2 : public igGroup {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igShader2)
    static igMetaField *k_isTransparent;
    static igMetaField *k_configured;
    static igMetaField *k_useRenderPackage;
    bool _isTransparent;                                                                   /* +32 */
    bool _configured;                                                                      /* +33 */
    bool _useRenderPackage;                                                                /* +34 */
    virtual bool configureRequired();                                                      /* slot 35 */
    virtual bool configure(igCapabilityManager *capabilityManager) = 0;
    virtual void update(igCommonTraversal *ct);
    virtual IG_TRAVERSAL_RETURN shade(igCommonTraversal *ct) = 0;
    virtual bool isTransparent() const;
    virtual void setRenderPackageState(bool enable);
    virtual bool getRenderPackageState() const;                                            /* slot 41 */
};
}
}

#endif
