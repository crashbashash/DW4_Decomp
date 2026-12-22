#ifndef DW4_SCENEGRAPH_IGMORPHINSTANCE_H
#define DW4_SCENEGRAPH_IGMORPHINSTANCE_H

#include "dw4/core/igBitMask.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igIntListList.h"
#include "dw4/core/igUnsignedCharList.h"
#include "dw4/core/igUnsignedShortList.h"
#include "dw4/gfx/igIndexArray.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/scenegraph/igGeometry.h"

namespace Gap {
namespace Sg {

class igMorphInstance;
typedef Gap::Core::igTObjectList<Gap::Core::igTDataList<igVec3f> > igMorphDisplacementListList;

/* The kit's morphable geometry (alchemy-kit_202309 igSg/igMorphBase.h): the base vertices and, for each morph target,
 * the indices of the vertices it moves and their displacements. DW4 does not register the class, so its fields are
 * placed by the code that reads them. */
class igMorphBase : public igObject {
public:
    IG_OBJECT_DEFINE(igMorphBase)
    igSmartPointer<igVertexArray> _vertexArray;
    igSmartPointer<igIndexArray> _indexArray;
    int _vertCount;
    int _coefCount;
    igSmartPointer<igMorphDisplacementListList> _posDispList;
    igSmartPointer<igIntListList> _posIndexList;
    igSmartPointer<igMorphDisplacementListList> _normDispList;
    igSmartPointer<igIntListList> _normIndexList;
};

/* The weights of one morph target over time: its own key times when it has any, the value at each key and, for the
 * Bezier interpolation, the two control points of each key (alchemy-kit_202309 igSg/igMorphSequence.h). */
class igMorphSequenceData : public igObject {
public:
    int _keyCount;
    igSmartPointer<igUnsignedIntList> _timeList;
    igSmartPointer<igFloatList> _dataList;
    igSmartPointer<igFloatList> _interpList;
};
typedef Gap::Core::igTObjectList<igMorphSequenceData> igMorphSequenceDataList;

/* Key-framed weights for every target of a morph (alchemy-kit_202309 igSg/igMorphSequence.h). Key times and the duration
 * are in units of IG_UTILS_LONG_TIME_DROPPED_UNIT. */
class igMorphSequence : public igObject {
public:
    int _keyCount;
    igSmartPointer<igUnsignedIntList> _timeList;
    int _lastKey;
    bool _unifTime;
    int _playMode;
    int _interpolationMethod;
    int _coefCount;
    igSmartPointer<igMorphSequenceDataList> _coefList;
    float _startTime;
    long long _keyFrameTimeOffset;
    unsigned int _animationDuration;
    void update(igMorphInstance *instance, long long time);
    void update(igFloatList *coefficients, long long time);
private:
    void clampAll(igFloatList *coefficients, int last);
    void getKeyPoint(int &key, int &nextKey, float &ratio, const igUnsignedIntList *timeList, int keyCount, unsigned int keyTime);
};

/* An instance of an igMorphBase (alchemy-kit_202309 igSg/igMorphInstance.h): its own weight per target and its own
 * vertex array, rebuilt when a weight changes. Not registered either. */
class igMorphInstance : public igGeometry {
public:
    IG_OBJECT_DEFINE(igMorphInstance)
    igSmartPointer<igMorphBase> _base;
    igSmartPointer<igFloatList> _coef;
    igSmartPointer<igFloatList> _oldCoef;
    igSmartPointer<igUnsignedCharList> _coefSource;
    igSmartPointer<igBitMask> _dirty;
    igSmartPointer<igVertexArray> _morphVa;
    igSmartPointer<igMorphSequence> _morphSeq;
    igSmartPointer<igMorphBase> _privateBase;
    igSmartPointer<igBitMask> _dirtyNormal;
    void update(long long time);
    void rebuildVA();
    bool updateCoef(int coefCount);
};

/* What draws an igMorphInstance2: it blends the targets given it by slot, each with its weight. The functions stand in
 * the order of the kit's igMorphedGeometryAttr2 (alchemy-kit_202309 igAttrs/igMorphedGeometryAttr2.h). The names of this class,
 * of igMorphedGeometryAttr and of igMorphInstance2's fields are from the game's GameCube version, which registers them. */
class igMorphData : public igObject {
public:
    virtual void prepare() = 0; /* never called here: the name is only a place in the table */
    virtual void setTargetCount(int targetCount) = 0;
    virtual int getTargetCount() const = 0;
    virtual void setCoefficient(int slot, float weight) = 0;
    virtual float getCoefficient(int slot) const = 0;
    virtual void setTarget(int slot, int target) = 0;
};
typedef Gap::Core::igTObjectList<igMorphData> igMorphDataList;

/* The geometry of an igMorphInstance2; only the list of its data is read here. */
class igMorphedGeometryAttr : public Attrs::igVisualAttribute {
public:
    igObject *_geometry; /* its class is not known */
    igSmartPointer<igMorphDataList> _morphList;
};

/* The later morph instance (alchemy-kit_202309 igSg/igMorphInstance2.h): only the targets with a weight are blended.
 * Not registered. */
class igMorphInstance2 : public igGeometry {
public:
    IG_OBJECT_DEFINE(igMorphInstance2)
    igSmartPointer<igFloatList> _coefficient;
    igSmartPointer<igIntList> _nonNullCoefficientIndex;
    igSmartPointer<igMorphSequence> _morphSequence;
    igSmartPointer<igMorphedGeometryAttr> _morphGeometry;
    void update(long long time);
    void updateCoefficientList();
};

/* A mesh whose triangles are ordered so that the first n of them draw it with n triangles: the top vertex each count
 * needs, and for each vertex the lower one it collapses into. Neither it nor its instance is registered here; their
 * names are from the game's GameCube version, which registers them. */
class igMultiResolutionMeshCore : public igObject {
public:
    igSmartPointer<igVertexArray> _vertexArray;
    igSmartPointer<igIndexArray> _indexArray;
    igSmartPointer<igUnsignedShortList> _proxyArray;  /* the vertex each one collapses into */
    igSmartPointer<igUnsignedShortList> _folderArray; /* the top vertex of each number of triangles */
    unsigned int _minimumPolygonCount;
    unsigned int _maximumPolygonCount;
    unsigned short _minimumVertexCount;
};

/* A geometry drawn with fewer triangles the farther it is. */
class igMultiResolutionMeshInstance : public igGeometry {
public:
    IG_OBJECT_DEFINE(igMultiResolutionMeshInstance)
    /* how the resolution falls between the near and the far distance */
    enum DETAIL_EVALUATION_POLICY { EVALUATION_LINEAR, EVALUATION_SQUARED, EVALUATION_SQUARE_ROOT, EVALUATION_NONE };
    igSmartPointer<igMultiResolutionMeshCore> _mrmCore;
    igSmartPointer<igIndexArray> _instanceArray;  /* the indices drawn, brought down to _currentVertexCount */
    igObject *_terminalArray;                     /* its class is not known; nothing reads it here */
    igSmartPointer<igBitMask> _terminalArrayBits; /* the vertices that come back when there are more triangles */
    unsigned int _lastPolygonCount;               /* what is drawn, and what is asked for */
    unsigned int _currentPolygonCount;
    unsigned short _lastVertexCount;              /* the top vertices of the two */
    unsigned short _currentVertexCount;
    int _evaluationPolicy;
    igVec3f _evaluationCenter;
    float _nearEvaluationDistance;
    float _farEvaluationDistance;
    void setResolution(float resolution);
};

}
}

#endif
