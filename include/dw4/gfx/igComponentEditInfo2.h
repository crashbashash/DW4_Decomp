#ifndef DW4_GFX_IGCOMPONENTEDITINFO2_H
#define DW4_GFX_IGCOMPONENTEDITINFO2_H

#include "dw4/gfx/igVertexData.h"

#include "dw4/maths/igMath.h"

/* One component of a vertex stream locked for editing (alchemy-kit_202309 igGfx/igVertexArray2.h, igVertexStream's
 * getEditableComponent): the caller names the component type, the first vertex, the component index and the vertex
 * count, and the stream fills in the data pointer and stride. DW4's record is the kit's first seven fields. */
struct igComponentEditInfo2 {
    igVertexData::IG_VERTEX_COMPONENT_TYPE _componentType;
    unsigned int _startIndex;
    unsigned int _numComponents;
    unsigned int _componentIndex;
    void *_componentData;
    unsigned int _stride;
    IG_MATH_COLORSPACE_FORMAT _colorFormat;
};

#endif
