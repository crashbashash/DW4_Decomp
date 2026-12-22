#ifndef DW4_GFX_IGVERTEXARRAY_H
#define DW4_GFX_IGVERTEXARRAY_H

#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igObject.h"
#include "dw4/gfx/igVertexFormat.h"
#include "dw4/maths/igVec2f.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/core/igObjectMacros.h"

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

class igVec3f;
class igVec4f;
class igVertexFormat;
struct igComponentEditInfo;
namespace Gap {
namespace Gfx {
/* Vertices, an array for each component. 24 bytes. */
class igVertexArray : public igObject {
public:
    void **_vdata;                                 /* +8 */
    unsigned int _numVerts;                        /* +12 */
    unsigned int _vtype;                           /* +16 */
    unsigned int _usageFlags;                      /* +20 */
    IG_ABSTRACT_OBJECT_DEFINE(igVertexArray)
protected:
    static igMetaField *k_vdata;
    static igMetaField *k_numVerts;
    static igMetaField *k_vtype;
    static igMetaField *k_usageFlags;
public:
    virtual unsigned int configure(unsigned int vertexFormatFlags, unsigned int vertexCount, unsigned int usageFlags, igVisualContext *context) = 0;
    virtual unsigned int configure(const igVertexFormat &vertexFormat, unsigned int vertexCount, unsigned int usageFlags, igVisualContext *context) = 0;
    virtual const igVertexFormat &getVertexFormat() const = 0;
    inline virtual void setUsageFlags(unsigned int flags) { _usageFlags = flags; }
    virtual void getEditableComponent(igComponentEditInfo *componentInfo, unsigned int editFlags) = 0;
    virtual void commitComponentEdits(const igComponentEditInfo &componentInfo, unsigned int commitFlags) = 0;
    virtual void setPosition(unsigned int idx, const igVec3f &position) = 0;
    virtual void getPosition(unsigned int idx, igVec3f &position) const = 0;
    virtual const igVec3f *getPosition(unsigned int idx) const = 0;
    virtual void setNormal(unsigned int idx, const igVec3f &normal) = 0;
    virtual void getNormal(unsigned int idx, igVec3f &normal) const = 0;
    virtual const igVec3f *getNormal(unsigned int idx) const = 0;
    virtual void setBinormal(unsigned int idx, const igVec3f &binormal) = 0;
    virtual void getBinormal(unsigned int idx, igVec3f &binormal) const = 0;
    virtual const igVec3f *getBinormal(unsigned int idx) const = 0;
    virtual void setTangent(unsigned int idx, const igVec3f &tangent) = 0;
    virtual void getTangent(unsigned int idx, igVec3f &tangent) const = 0;
    virtual const igVec3f *getTangent(unsigned int idx) const = 0;
    virtual void setColor(unsigned int idx, unsigned int abgr) = 0;
    virtual void setColor(unsigned int idx, const igVec4f &rgba) = 0;
    virtual unsigned int getColor(unsigned int idx) const = 0;
    virtual void getColor(unsigned int idx, igVec4f &rgba) const = 0;
    virtual void setWeight(unsigned int which, unsigned int idx, float weight) = 0;
    virtual float getWeight(unsigned int which, unsigned int idx) const = 0;
    virtual void validateBlendWeights() = 0;
    virtual void setBlendMatrixIndex(unsigned int which, unsigned int vertexIndex, unsigned char matrixIndex) = 0;
    virtual unsigned char getBlendMatrixIndex(unsigned int which, unsigned int idx) const = 0;
    virtual void setTextureCoord(unsigned int which, unsigned int idx, const igVec2f &coord) = 0;
    virtual void getTextureCoord(unsigned int which, unsigned int idx, igVec2f &coord) const = 0;
    virtual const igVec2f *getTextureCoord(unsigned int which, unsigned int idx) const = 0;
    virtual void setPointSpriteSize(unsigned int idx, float size) = 0;
    virtual float getPointSpriteSize(unsigned int idx) const = 0;
    virtual void setPointSpriteSize(unsigned int idx, igVec2f size) = 0;
    virtual void getPointSpriteSize(unsigned int idx, igVec2f &size) const = 0;
    virtual void setPointSpriteRadian(unsigned int idx, float radian) = 0;
    virtual float getPointSpriteRadian(unsigned int idx) const = 0;
    virtual void reset() = 0;
    virtual unsigned int reconfigure(const igVertexFormat &vertexFormat, unsigned int vertexCount, unsigned int usageFlags, igVisualContext *context) = 0;
    inline void **getRawVertexData() const { return _vdata; }
    inline unsigned int getCount() const { return _numVerts; }
    inline unsigned int getUsageFlags() const { return _usageFlags; }
    static void copyVertex(igVertexArray *destVertexArray, unsigned int destIndex, const igVertexArray *sourceVertexArray, unsigned int sourceIndex, const igVertexFormat &fieldMask);
};
}
}

#endif
