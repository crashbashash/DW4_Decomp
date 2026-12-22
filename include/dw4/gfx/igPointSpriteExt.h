#include "dw4/support/reflected.h"
#ifndef DW4_IGPOINTSPRITEEXT_H
#define DW4_IGPOINTSPRITEEXT_H

/* igPointSpriteExt: the point-sprite extension, which writes sprites into a vertex array and draws them. */
#include "dw4/core/igObjectDispatchView.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igMath.h"
#include "dw4/maths/igVec4f.h"

struct igPointSpriteExt;

/* igPointSpriteExt's virtual functions and the fields its users read.
 * ABI view only: never instantiated. */
class igPointSpriteExtDispatchView : public igObjectDispatchView {
public:
    virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26();
    virtual void d27();
    virtual void beginSprites();
    virtual void endSprites();
    virtual void draw(unsigned int count, unsigned int first);
    virtual void setSpriteSize(float size);
    virtual void setSpriteSizeSpace(IG_GFX_SPRITE_SIZE_SPACE space);
    virtual int configureVertexArray(Gap::Gfx::igVertexArray *vertexArray, igVertexFormat *format, unsigned int maxNum, int usageFlags);
    virtual void setPosition(unsigned int index, const igVec3f &position);
    virtual void getPosition(unsigned int index, igVec3f &position);
    virtual void setColor(unsigned int index, unsigned int abgr);
    virtual void setColor(unsigned int index, const igVec4f &rgba);
    virtual void d38(); virtual void d39();
    virtual void setTextureCoord(int which, unsigned int index, const igVec2f &coord);
    virtual void d41(); virtual void d42();
    virtual void setRadian(unsigned int index, float radian);
    igObject *_pExtList;
    int _iNumExts;
    igObject *_pExtInstances;
    igObject *_context;
    igSmartPointer<Gap::Gfx::igVertexArray> _vertexArray;
    Gap::Gfx::igVertexArray *getVertexArray() const { return _vertexArray; }
    /* The array the setters write into and the draw reads; 0 lets it go. */
    void setVertexArray(Gap::Gfx::igVertexArray *vertexArray) { _vertexArray = vertexArray; }
    void setPointSpriteSize(unsigned int index, float size);
    void setPointSpriteSize(unsigned int index, igVec2f size);
};

#endif
