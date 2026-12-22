#ifndef DW4_ATTRS_IGGEOMETRYATTR_H
#define DW4_ATTRS_IGGEOMETRYATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igUnsignedIntList.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/gfx/igIndexArray.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/maths/igRay.h"
#include "dw4/maths/igVec3fList.h"

class igVec3f;
class igVertexFormat;
struct igMatrix44f;

namespace Gap {
namespace Attrs {
/* Something to draw: vertices, their indices, and the kind and number of the primitives. 48 bytes. */
class igGeometryAttr : public igVisualAttribute {
public:
    igSmartPointer<igVertexArray> _vertexArray;    /* +12 */
    igSmartPointer<igIndexArray> _indexArray;      /* +16 */
    IG_GFX_DRAW _primType;                         /* +20 */
    unsigned int _numPrims;                        /* +24 */
    unsigned int _offset;                          /* +28 */
    igSmartPointer<igUnsignedIntList> _primLengths; /* +32 */
    int _handle;                                   /* +36 */
    igSmartPointer<igVec3fList> _dPds;             /* +40 */
    igSmartPointer<igVec3fList> _dPdt;             /* +44 */
    IG_ABSTRACT_OBJECT_DEFINE(igGeometryAttr)
    static igMetaField *k_vertexArray;
    static igMetaField *k_indexArray;
    static igMetaField *k_primType;
    static igMetaField *k_numPrims;
    static igMetaField *k_offset;
    static igMetaField *k_primLengths;
    static igMetaField *k_handle;
    static igMetaField *k_dPds;
    static igMetaField *k_dPdt;
    virtual void apply(igVisualContext *vc) = 0;
    virtual unsigned int configureVertexArray(const igVertexFormat &vertexFormat, unsigned int vertexCount, unsigned int usage, igVisualContext *context) = 0;
    inline void configureVertexArray(igVertexArray *va) { _vertexArray = va; }
    inline igVertexArray *getVertexArray() { return _vertexArray; }
    virtual void transform(const igMatrix44f &m) = 0;
    virtual void computeBound(igVec3f *min, igVec3f *max) = 0;
    virtual bool intersectRay(const igRay *ray, igVec3f &intersectPoint, igVec3f &norm, igRay::ISET_SIDES whichFaces = igRay::FRONT_SIDE);
    virtual bool intersectRay(const igRay *ray, igVec3f &intersectPoint, igVec3f &norm, int &primIndex, int &polyIndex, igRay::ISET_SIDES whichFaces = igRay::FRONT_SIDE, bool findNextIntersection = false) = 0;
    virtual igResult setTangents(igVec3fList *tangents) = 0;
    virtual igResult setBinormals(igVec3fList *bn) = 0;
    virtual bool configurePrimitive(IG_GFX_DRAW type, unsigned int num, unsigned int offset = 0) = 0;
    virtual void setPrimitiveLength(unsigned int uiPrim, unsigned int uiLength) = 0;
    virtual unsigned int getPrimitiveLength(unsigned int i) const;
protected:
    virtual unsigned int getNumVerts() const = 0;
public:
    virtual igSmartPointer<igPrimLengthArray> getPrimLengthArray() const = 0;
    virtual void synchronizeDefault(igVisualContext *vc);
    virtual void reset();
};
}
}

#endif
