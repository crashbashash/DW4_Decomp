#ifndef DW4_GFX_IGCOMPONENTEDITINFO_H
#define DW4_GFX_IGCOMPONENTEDITINFO_H

#include "dw4/gfx/igGfx.h"

/* A component of a vertex, and which one where a vertex has several (texture coordinates, blend weights). */
class igVertexComponent {
public:
    igVertexComponent() : _index(0), _type(IG_GFX_POSITION) {}
    void setType(IG_GFX_VERTEX_COMPONENT type, unsigned int index = 0) {
        _type = type;
        _index = index;
    }
    IG_GFX_VERTEX_COMPONENT getType() const { return _type; }
    unsigned int getIndex() const { return _index; }

    unsigned int _index;
    IG_GFX_VERTEX_COMPONENT _type;
};

/* One component of a vertex array opened for editing (the kit's igGfx/igVertexArray.h): the caller names the component,
 * the first vertex and the number of vertices, 0 for all that follow, and igVertexArray::getEditableComponent fills in
 * the data and its stride. */
struct igComponentEditInfo {
    igComponentEditInfo();

    igVertexComponent _componentType;
    unsigned int _startIndex;
    unsigned int _numComponents;
    void *_componentData;
    unsigned int _stride;
    unsigned int _reserved;
};

#endif
