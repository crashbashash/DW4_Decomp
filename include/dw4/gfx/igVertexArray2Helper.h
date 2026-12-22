#ifndef DW4_GFX_IGVERTEXARRAY2HELPER_H
#define DW4_GFX_IGVERTEXARRAY2HELPER_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igVertexArray2.h"
#include "dw4/gfx/igVertexData.h"

class igVec2f;
class igVec3f;
class igVec4f;
class igVertexFormat;

namespace Gap {
namespace Gfx {
/* Reads and writes the vertices of an igVertexArray2 one by one, whatever their types are. 16 bytes. */
class igVertexArray2Helper : public igNamedObject {
public:
    igSmartPointer<igVertexArray2> _vertexArray;   /* +12 */
    IG_OBJECT_DEFINE(igVertexArray2Helper)
protected:
    static igMetaField *k_vertexArray;
public:
    inline void setVertexArray(igVertexArray2 *vertexArrayParam) { _vertexArray = vertexArrayParam; }
    inline igVertexArray2 *getVertexArray() const { return _vertexArray; }
    virtual unsigned int configure(const igVertexFormat &vertexFormat, unsigned int vertexCount);
    virtual unsigned int getWeightCount();
    virtual unsigned int getIndexCount();
    virtual void setUsageFlags(unsigned int flags);
    virtual unsigned int getUsageFlags() const;
    virtual void setPosition(unsigned int idx, const igVec3f &pos);
    virtual void getPosition(unsigned int idx, igVec3f &pos) const;
    virtual const igVec3f *getPosition(unsigned int idx) const;
    virtual void setNormal(unsigned int idx, const igVec3f &normal);
    virtual void getNormal(unsigned int idx, igVec3f &normal) const;
    virtual const igVec3f *getNormal(unsigned int idx) const;
    virtual void setBinormal(unsigned int idx, const igVec3f &binormal);
    virtual void getBinormal(unsigned int idx, igVec3f &binormal) const;
    virtual const igVec3f *getBinormal(unsigned int idx) const;
    virtual void setTangent(unsigned int idx, const igVec3f &tangent);
    virtual void getTangent(unsigned int idx, igVec3f &tangent) const;
    virtual const igVec3f *getTangent(unsigned int idx) const;
    virtual void setColor(unsigned int idx, unsigned int abgr);
    virtual void setColor(unsigned int idx, const igVec4f &rgba);
    virtual unsigned int getColor(unsigned int idx) const;
    virtual void getColor(unsigned int idx, igVec4f &rgba) const;
    virtual void setWeight(unsigned int which, unsigned int idx, float weight);
    virtual float getWeight(unsigned int which, unsigned int idx) const;
    virtual void setBlendMatrixIndex(unsigned int which, unsigned int vertexIndex, unsigned char matrixIndex);
    virtual unsigned char getBlendMatrixIndex(unsigned int which, unsigned int idx) const;
    virtual void setTextureCoord(unsigned int which, unsigned int idx, const igVec2f &coord);
    virtual void getTextureCoord(unsigned int which, unsigned int idx, igVec2f &coord) const;
    virtual const igVec2f *getTextureCoord(unsigned int which, unsigned int idx) const;
    virtual void setPointSpriteSize(unsigned int idx, float size);
    virtual float getPointSpriteSize(unsigned int idx) const;
    virtual void setPointSpriteSize(unsigned int idx, igVec2f &size);
    virtual void getPointSpriteSize(unsigned int idx, igVec2f &size) const;
    inline virtual void reset() { setVertexArray(0); }
    virtual void copyVertex(const unsigned int destIndex, const igVertexArray *sourceVertexArray, const unsigned int sourceIndex, const igVertexFormat &fieldMask);
    virtual unsigned int reconfigure(const igVertexFormat &vertexFormat, unsigned int vertexCount, unsigned int usageFlags, igVisualContext *context);
    virtual void getVertexFormat(igVertexFormat *vertexFormat);
    virtual void getMinValue(igVertexData::IG_VERTEX_COMPONENT_TYPE type, float &minNum, int index = 0);
    virtual void getMaxValue(igVertexData::IG_VERTEX_COMPONENT_TYPE type, float &maxNum, int index = 0);
    virtual float compressVertexData(igVertexData::IG_VERTEX_COMPONENT_TYPE type, int byteCount, bool useFixedPoint, bool isSigned, int fraction, int index = 0);
    static unsigned int getWeightCount(igVertexData *weightVertexData);
    static unsigned int getIndexCount(const igVertexData *indexVertexData);
};
}
}

#endif
