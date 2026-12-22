#ifndef DW4_IGMORPHINSTANCE_H
#define DW4_IGMORPHINSTANCE_H

#include "dw4/support/reflected.h"

namespace Gap {
namespace Sg {

class igMorphSequence;
typedef Gap::Core::igTObjectList<Gap::Core::igTDataList<igVec3f> > igMorphDisplacementListList;
typedef Gap::Core::igTObjectList<Gap::Core::igIntList> igMorphIndexListList;

/* The kit's morphable geometry (alchemy-kit_202309 igSg/igMorphBase.h): the base vertices and, for each morph target,
 * the indices of the vertices it moves and their displacements. DW4 does not register the class, so its fields are
 * placed by the code that reads them. */
class igMorphBase : public Gap::Core::igObject {
public:
    igSmartPointer<igVertexArray> _vertexArray;
    igSmartPointer<igIndexArray> _indexArray;
    int _vertCount;
    int _coefCount;
    igSmartPointer<igMorphDisplacementListList> _posDispList;
    igSmartPointer<igMorphIndexListList> _posIndexList;
    igSmartPointer<igMorphDisplacementListList> _normDispList;
    igSmartPointer<igMorphIndexListList> _normIndexList;
};

/* An instance of an igMorphBase (alchemy-kit_202309 igSg/igMorphInstance.h): its own weight per target and its own
 * vertex array, rebuilt when a weight changes. Not registered either. */
class igMorphInstance : public Gap::Sg::igGeometry {
public:
    igSmartPointer<igMorphBase> _base;
    igSmartPointer<igFloatList> _coef;
    igSmartPointer<igFloatList> _oldCoef;
    igSmartPointer<igUnsignedCharList> _coefSource;
    igSmartPointer<igBitMask> _dirty;
    igSmartPointer<igVertexArray> _morphVa;
    igMorphSequence *_morphSeq;
    igSmartPointer<igMorphBase> _privateBase;
    igSmartPointer<igBitMask> _dirtyNormal;
    void update(long long time);
    void rebuildVA();
    bool updateCoef(int coefCount);
};

}
}

#endif
