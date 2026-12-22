#ifndef DW4_GFX_IGPSX2POINTSPRITEEXT_H
#define DW4_GFX_IGPSX2POINTSPRITEEXT_H

#include "dw4/gfx/igPointSpriteExt.h"
#include "dw4/core/igObjectMacros.h"

class igVec2f;
class igVec3f;
class igVec4f;
class igVertexFormat;

namespace Gap {
namespace Gfx {
/* Point sprites that the p2 renderer draws by itself, where the vertex array is made for them. 396 bytes. */
class igPsx2PointSpriteExt : public igPointSpriteExt {
public:
    igPsx2VisualContext *_context_;                /* +392 */
    IG_OBJECT_DEFINE(igPsx2PointSpriteExt)
protected:
    static igMetaField *k_context;
public:
    virtual void setContext(igContext *context);
    virtual void beginSprites();
    virtual void endSprites();
    virtual void draw(int count, int first);
    virtual void setSpriteSize(float size);
    virtual int configureVertexArray(igVertexArray *vertexArray, const igVertexFormat &format, unsigned int maxNum, int usageFlags);
    virtual void setPosition(unsigned int index, const igVec3f &position);
    virtual void getPosition(unsigned int index, igVec3f &position) const;
    virtual void setColor(unsigned int index, unsigned int abgr);
    virtual void setColor(unsigned int index, const igVec4f &rgba);
    virtual unsigned int getColor(unsigned int index) const;
    virtual void getColor(unsigned int index, igVec4f &rgba) const;
    virtual void setTextureCoord(int which, unsigned int index, const igVec2f &coord);
    virtual void getTextureCoord(int which, unsigned int index, igVec2f &coord) const;
    virtual const igVec2f *getTextureCoord(int which, unsigned int index) const;
    virtual void setRadian(unsigned int index, float radian);
    virtual float getRadian(unsigned int index) const;
    virtual bool useHardwareSprites(const igVertexFormat &format) const;
};
}
}

#endif
