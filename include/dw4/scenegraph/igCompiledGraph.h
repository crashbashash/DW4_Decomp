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
 * hold a matrix, a blend palette or an attribute equal to the traversal's default. */
class igCompiledGraph : public igGroup {
public:
    /* what compile() answers and _status keeps */
    enum Status { COMPILED = 0, NO_CHILDREN = 1, CONTAINS_SHADER = 3, NOTHING_COMPILED = 4 };
    virtual void reset();                                                                  /* slot 29 */
    igSmartPointer<igNonRefCountedAttrList> _attributes;                       /* +32 */
    igSmartPointer<igIntList> _matrixIndices;                                   /* +36 */
    igSmartPointer<Gap::Core::igTDataList<igAttr **> > _matrixSlots;            /* +40 */
    /* The matrices of the current traversal, by compiled transform: the graph's update fills it. */
    igSmartPointer<Gap::Core::igTDataList<igModelViewMatrixAttr *> > _currentMvms;/* +44 */
    igSmartPointer<Gap::Core::igTObjectList<igBlendListRecord> > _blendRecords;             /* +48 */
    int _defaultAttrMode;                                                                  /* +52 */
    igSmartPointer<Gap::Core::igTDataList<igAttr **> > _defaultAttrSlots;       /* +56 */
    igSmartPointer<igNonRefCountedAttrList> _defaultAttrs;                     /* +60 */
    igSmartPointer<igAttrList> _sharedAttrs;                                   /* +64 */
    igSmartPointer<igModelViewMatrixAttrList> _mvmList;                                    /* +68 */
    igSmartPointer<igCompiledTransformList> _xformInfoList;                                /* +72 */
    int _moCount;                                                                          /* +76 */
    int _status;                                                                           /* +80 */
    igSmartPointer<igMatrixOptStateAttr> _matrixOptimization;                              /* +84 */
    igSmartPointer<igEnvironmentMapShader2List> _environmentShader2List;                   /* +88 */
    static igMetaObject *_Meta;

    static inline igMetaObject *getClassMeta() { return _Meta; }
    inline int getStatus() const { return _status; }
    inline bool isCompiled() const { return _attributes->_count > 0 ? true : false; }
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
