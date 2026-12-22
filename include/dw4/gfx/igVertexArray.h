#ifndef DW4_IGVERTEXARRAY_H
#define DW4_IGVERTEXARRAY_H

struct igMetaObject;
struct igVertexArray;
class igVertexFormat;
struct igVec2f;
struct igVec3f;
struct igVec4f;

/* The arrays _vdata points to. A vertex array of an earlier version keeps its blend weights and indices there, one
 * array for each a vertex has. */
enum VERTEX_STREAM {
    VERTEX_STREAM_POSITION = 0,
    VERTEX_STREAM_NORMAL = 1,
    VERTEX_STREAM_COLOR = 2,
    VERTEX_STREAM_BLEND_WEIGHT = 3,
    VERTEX_STREAM_BLEND_INDEX = 7,
    VERTEX_STREAM_TEXTURE_COORD = 11,
    VERTEX_STREAM_SPRITE_SIZE = 15,
    VERTEX_STREAM_SPRITE_CENTER = 16,
    VERTEX_STREAM_BINORMAL = 17,
    VERTEX_STREAM_TANGENT = 18,
    VERTEX_STREAM_SPRITE_RADIAN = 19,
    VERTEX_STREAM_COUNT = 20
};

#ifdef __cplusplus
#include "dw4/core/igSmartPointer.h"

#endif

#endif
