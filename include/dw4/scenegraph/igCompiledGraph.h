#ifndef DW4_IGCOMPILEDGRAPH_H
#define DW4_IGCOMPILEDGRAPH_H

#include "dw4/support/reflected.h"
#include "dw4/core/igTDataList.h"

namespace Gap {
namespace Sg {

/* A group whose subtree is compiled into one attribute list. A compile traversal fills the list the first
 * time the graph is drawn, along with the matrices the attributes refer to and the places in the list that
 * hold a matrix, a blend palette or an attribute equal to the traversal's default. */
class igCompiledGraph : public Gap::Sg::igGroup {
public:
    virtual void d27();
    virtual void d28();
    virtual void reset();                                                                  /* slot 29 */
    igSmartPointer<Gap::Attrs::igNonRefCountedAttrList> _attributes;                       /* +32 */
    igSmartPointer<Gap::Core::igIntList> _matrixIndices;                                   /* +36 */
    igSmartPointer<Gap::Core::igTDataList<Gap::Attrs::igAttr **> > _matrixSlots;            /* +40 */
    /* The matrices of the current traversal, by compiled transform: the graph's update fills it. */
    igSmartPointer<Gap::Core::igTDataList<Gap::Attrs::igModelViewMatrixAttr *> > _currentMvms;/* +44 */
    igSmartPointer<Gap::Core::igTObjectList<igBlendListRecord> > _blendRecords;             /* +48 */
    int _defaultAttrMode;                                                                  /* +52 */
    igSmartPointer<Gap::Core::igTDataList<Gap::Attrs::igAttr **> > _defaultAttrSlots;       /* +56 */
    igSmartPointer<Gap::Attrs::igNonRefCountedAttrList> _defaultAttrs;                     /* +60 */
    igSmartPointer<Gap::Attrs::igAttrList> _sharedAttrs;                                   /* +64 */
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
    int compile(Gap::Gfx::igVisualContext *vc);
    int update(igCommonTraversal *traversal);
private:
    void appendDisplayList(Gap::Attrs::igDisplayListAttr *displayList);
    void shareDefaultAttrs(igCompileTraversal *traversal);
    void recordMatrixSlots(igCompileTraversal *traversal);
    int buildBlendPalettes(igCompileTraversal *traversal);
};
}
}

#endif
