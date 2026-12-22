#ifndef DW4_ATTRS_IGGEOMETRYATTR1_5_H
#define DW4_ATTRS_IGGEOMETRYATTR1_5_H

#include "dw4/attrs/igGeometryAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/gfx/igPrimLengthArray.h"
#include "dw4/maths/igRay.h"

class igVec3f;
class igVertexFormat;
struct igMatrix44f;

namespace Gap {
namespace Attrs {
/* Geometry whose strip lengths are in an array of their own. 52 bytes. */
class igGeometryAttr1_5 : public igGeometryAttr {
public:
    igSmartPointer<igPrimLengthArray> _stripLengths; /* +48 */
    IG_OBJECT_DEFINE(igGeometryAttr1_5)
protected:
    static igMetaField *k_stripLengths;
public:
    virtual bool configurePrimitive(IG_GFX_DRAW type, unsigned int num, unsigned int offset = 0);
    inline virtual igSmartPointer<igPrimLengthArray> getPrimLengthArray() const { return _stripLengths; }
    virtual void makeConcrete(igMetaObject *meta);
    virtual unsigned int configureVertexArray(const igVertexFormat &vertexFormat, unsigned int vertexCount, unsigned int usage, igVisualContext *context);
    virtual bool intersectRay(const igRay *ray, igVec3f &intersectPoint, igVec3f &norm, int &primIndex, int &polyIndex, igRay::ISET_SIDES whichFaces = igRay::FRONT_SIDE, bool findNextIntersection = false);
    virtual void apply(igVisualContext *vc);
    virtual void transform(const igMatrix44f &m);
    virtual void computeBound(igVec3f *min, igVec3f *max);
    virtual igResult setTangents(igVec3fList *tangents);
    virtual igResult setBinormals(igVec3fList *bn);
    virtual void setPrimitiveLength(unsigned int uiPrim, unsigned int uiLength);
    inline virtual unsigned int getPrimitiveLength(unsigned int i) const { return _stripLengths->getPrimLength(i); }
    virtual void synchronizeDefault(igVisualContext *vc);
    virtual void postFileRead();
protected:
    virtual unsigned int getNumVerts() const;
    static void transformVectors(IG_GFX_VERTEX_COMPONENT component, igVertexArray *vertexArray, const igMatrix44f &matrix); /* our name */
};
}
}

#endif
