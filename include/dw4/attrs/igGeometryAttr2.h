#ifndef DW4_IGGEOMETRYATTR2_H
#define DW4_IGGEOMETRYATTR2_H

#include "dw4/support/reflected.h"

extern "C" igMetaObject *g_igGeometryAttr2_metaObject;

namespace Gap {
namespace Attrs {

/* The geometry attribute that keeps its vertices in an igVertexArray2 (alchemy-kit_202309 igAttrs/igGeometryAttr2.h); this build
 * has no reflected record for it, and nothing reads the word at +20. */
class igGeometryAttr2 : public igVisualAttribute {
public:
    igSmartPointer<Gap::Gfx::igVertexArray2> _vertexArray;  /* +12 */
    igSmartPointer<Gap::Gfx::igIndexArray> _indexArray;     /* +16 */
    igSmartPointer<Gap::Gfx::igPrimLengthArray> _stripLengths; /* +20 */
    int _primType;                                /* +24 */
    unsigned int _numPrims;                       /* +28 */
    unsigned int _offset;                         /* +32 */
    inline igSmartPointer<Gap::Gfx::igVertexArray2> getVertexArray() { return _vertexArray; }
    inline igSmartPointer<Gap::Gfx::igIndexArray> getIndexArray() { return _indexArray; }
    virtual void setVertexArray(igSmartPointer<Gap::Gfx::igVertexArray2> vertexArray);
    virtual void setPrimLengthArray(igSmartPointer<Gap::Gfx::igPrimLengthArray> stripLengths);
    virtual igSmartPointer<Gap::Gfx::igPrimLengthArray> getPrimLengthArray() const;
    virtual bool configurePrimitive(IG_GFX_DRAW type, unsigned int num, unsigned int offset = 0);
    virtual unsigned int getNumVerts() const;
    static igMetaObject *getClassMeta() { return g_igGeometryAttr2_metaObject; }
};
}
namespace Sg {
using Gap::Attrs::igGeometryAttr2;
}
}

#endif
