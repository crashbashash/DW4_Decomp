#ifndef DW4_IGCOMPONENTEDITINFO_H
#define DW4_IGCOMPONENTEDITINFO_H

/* The vertex components (alchemy-kit_202309 igGfx/igGfx.h). */
enum IG_GFX_VERTEX_COMPONENT {
    IG_GFX_POSITION,
    IG_GFX_NORMAL,
    IG_GFX_COLOR,
    IG_GFX_TEXTURE_COORD,
    IG_GFX_BLEND_WEIGHT,
    IG_GFX_BLEND_INDEX,
    IG_GFX_POINT_SPRITE_SIZE,
    IG_GFX_BINORMAL,
    IG_GFX_TANGENT,
    IG_GFX_POINT_SPRITE_RADIAN
};

/* How a component is opened for editing and how the edits are given back (alchemy-kit_202309 igGfx/igGfx.h). */
enum IG_GFX_EDIT_FLAGS {
    IG_GFX_EDIT_DISCARD_CONTENTS = 1
};
enum IG_GFX_COMMIT_FLAGS {
    IG_GFX_COMMIT_UNCHANGED = 1,
    IG_GFX_COMMIT_NO_OVERWRITE = 2
};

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
