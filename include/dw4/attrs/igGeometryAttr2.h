#ifndef DW4_ATTRS_IGGEOMETRYATTR2_H
#define DW4_ATTRS_IGGEOMETRYATTR2_H

#include "dw4/support/gap_classes.h"
#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/gfx/igIndexArray.h"
#include "dw4/gfx/igPrimLengthArray.h"
#include "dw4/gfx/igVertexArray2.h"

namespace Gap {
namespace Attrs {

/* The geometry attribute that keeps its vertices in an igVertexArray2 (alchemy-kit_202309 igAttrs/igGeometryAttr2.h). The game has
 * none and does not register the class; its traversals ask for it. */
class igGeometryAttr2 : public igVisualAttribute {
public:
    igSmartPointer<igVertexArray2> _vertexArray;  /* +12 */
    igSmartPointer<igIndexArray> _indexArray;     /* +16 */
    igSmartPointer<igPrimLengthArray> _stripLengths; /* +20 */
    int _primType;                                /* +24 */
    unsigned int _numPrims;                       /* +28 */
    unsigned int _offset;                         /* +32 */
    IG_OBJECT_DEFINE(igGeometryAttr2)
    inline igSmartPointer<igVertexArray2> getVertexArray() { return _vertexArray; }
    inline igSmartPointer<igIndexArray> getIndexArray() { return _indexArray; }
    virtual void setVertexArray(igSmartPointer<igVertexArray2> vertexArray);
    virtual void setPrimLengthArray(igSmartPointer<igPrimLengthArray> stripLengths);
    virtual igSmartPointer<igPrimLengthArray> getPrimLengthArray() const;
    virtual bool configurePrimitive(IG_GFX_DRAW type, unsigned int num, unsigned int offset = 0);
    virtual unsigned int getNumVerts() const;
    virtual void reset();
};
}
namespace Sg {
using Gap::Attrs::igGeometryAttr2;
}
}

#endif
