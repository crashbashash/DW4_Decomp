#ifndef DW4_SCENEGRAPH_IGCOMPILEDGRAPH_H
#define DW4_SCENEGRAPH_IGCOMPILEDGRAPH_H

#include "dw4/attrs/igMatrixOptStateAttr.h"
#include "dw4/attrs/igModelViewMatrixAttrList.h"
#include "dw4/attrs/igNonRefCountedAttrList.h"
#include "dw4/core/igIntList.h"
#include "dw4/scenegraph/igBlendListRecord.h"
#include "dw4/scenegraph/igCompiledTransformList.h"
#include "dw4/scenegraph/igEnvironmentMapShader2List.h"
#include "dw4/core/igTDataList.h"

namespace Gap {
namespace Sg {

/* A group whose subtree is compiled into one attribute list. A compile traversal fills the list the first
 * time the graph is drawn, along with the matrices the attributes refer to and the places in the list that
 * hold a matrix, a blend palette or an attribute equal to the traversal's default. The names of the fields and
 * of the two enums are from the game's GameCube version, which registers the class with them. */
class igCompiledGraph : public igGroup {
public:
    /* what compile() answers and _lastCompileResult keeps; 2 and 5 are never given here */
    enum igCompileError {
        kNone,
        kNothingToCompile,
        kVertexBlendMatrixListUnknownMatrixObject,
        kShaderEncountered,
        kNoOutputGenerated,
        kSkinGraphEncountered
    };
    /* What becomes of the attributes that are equal to the traversal's defaults: they are left out; they take what is on the
     * stacks when the graph is drawn, but for those at the end; or those too, so that the state is as before. */
    enum PriorStateUsage { kNotUsed, kUsed, kUsedAndRestored };
    virtual void reset();                                                                  /* slot 29 */
    igSmartPointer<igNonRefCountedAttrList> _compiledList;                                 /* +32 */
    igSmartPointer<igIntList> _srcMvmAttrIdx;                                              /* +36 */
    igSmartPointer<Gap::Core::igTDataList<igAttr **> > _destMvmAttrPtr;                    /* +40 */
    /* The matrices of the current traversal, by compiled transform: the graph's update fills it. */
    igSmartPointer<Gap::Core::igTDataList<igModelViewMatrixAttr *> > _instMvmAttrPtr;      /* +44 */
    igSmartPointer<Gap::Core::igTObjectList<igBlendListRecord> > _bRecList;                /* +48 */
    int _priorStateUsage;                                                                  /* +52 */
    igSmartPointer<Gap::Core::igTDataList<igAttr **> > _destRestoreAttrPtr;                /* +56 */
    igSmartPointer<igNonRefCountedAttrList> _restoreAttrs;                                 /* +60 */
    igSmartPointer<igAttrList> _dupDefaultAttrs;                                           /* +64 */
    igSmartPointer<igModelViewMatrixAttrList> _mvmList;                                    /* +68 */
    igSmartPointer<igCompiledTransformList> _xformInfoList;                                /* +72 */
    int _moCount;                                                                          /* +76 */
    int _lastCompileResult;                                                                /* +80 */
    igSmartPointer<igMatrixOptStateAttr> _matOptStateAttr;                                 /* +84 */
    igSmartPointer<igEnvironmentMapShader2List> _environmentShader2List;                   /* +88 */
    IG_OBJECT_DEFINE(igCompiledGraph)
    static igMetaEnum *getigCompileErrorMetaEnum();
    static igMetaEnum *igCompileError_Meta;
    static igMetaField *k_xformInfoList;
    static igMetaField *k_environmentShader2List;
    inline int getStatus() const { return _lastCompileResult; }
    inline bool isCompiled() const { return _compiledList->_count > 0 ? true : false; }
    int compile(igVisualContext *vc);
    int update(igCommonTraversal *traversal);
private:
    void appendDisplayList(igDisplayListAttr *displayList);
    void shareDefaultAttrs(igCompileTraversal *traversal);
    void recordMatrixSlots(igCompileTraversal *traversal);
    int buildBlendPalettes(igCompileTraversal *traversal);
};
}
}

#endif
