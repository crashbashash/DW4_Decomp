#ifndef DW4_GFX_IGVERTEXCOMPONENTFILTER_H
#define DW4_GFX_IGVERTEXCOMPONENTFILTER_H

#ifdef __cplusplus
#include "dw4/gfx/igVertexFormat.h"

/* The kit's vertex component mask (alchemy-kit_202309 include/igGfx/igVertexArray.h): a vertex format's flags,
 * all set by default. igGeometryMaskAttr keeps it as its _mask word; igVisualContext's getVertexMask returns it. */
class igVertexComponentFilter {
public:
    igVertexComponentFilter() { _vertexFormat._flags = 0xFFFFFFFF; }
    igVertexComponentFilter(unsigned int flags) { _vertexFormat._flags = flags; }
    inline operator unsigned int() { return _vertexFormat._flags; }

protected:
    igVertexFormat _vertexFormat;
};
#endif

#endif
