#ifndef DW4_GFX_IGPOINTSPRITEEXT_H
#define DW4_GFX_IGPOINTSPRITEEXT_H

#include "dw4/core/igContextExt.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igVec2f.h"

class igVec3f;
class igVec4f;
class igVertexFormat;

namespace Gap {
namespace Gfx {
/* Squares that face the camera, one for each vertex. 392 bytes. */
class igPointSpriteExt : public igContextExt {
public:
    igVisualContext *_context;                     /* +20 */
    igSmartPointer<igVertexArray> _vertexArray;    /* +24 */
    float _spriteSize;                             /* +28 */
    bool _inSpriteMode;                            /* +32 */
    char _pad33[3];
    IG_GFX_SPRITE_SIZE_SPACE _spriteSizeSpace;     /* +36 */
    igMatrix44f _previousModelview;                /* +40 */
    igMatrix44f _previousProjection;               /* +104 */
    igMatrix44f _orthoMatrix;                      /* +168 */
    igMatrix44f _modelviewMatrix;                  /* +232 */
    igMatrix44f _modelviewMatrixFrustum;           /* +296 */
    int _currentWindowWidth;                       /* +360 */
    int _currentWindowHeight;                      /* +364 */
    float _frustumLeft;                            /* +368 */
    float _frustumRight;                           /* +372 */
    float _frustumBottom;                          /* +376 */
    float _frustumTop;                             /* +380 */
    float _frustumNear;                            /* +384 */
    float _frustumFar;                             /* +388 */
    IG_OBJECT_DEFINE(igPointSpriteExt)
protected:
    static igMetaField *k_context;
    static igMetaField *k_vertexArray;
    static igMetaField *k_spriteSize;
    static igMetaField *k_inSpriteMode;
    static igMetaField *k_spriteSizeSpace;
    static igMetaField *k_previousModelview;
    static igMetaField *k_previousProjection;
    static igMetaField *k_orthoMatrix;
    static igMetaField *k_modelviewMatrix;
    static igMetaField *k_modelviewMatrixFrustum;
    static igMetaField *k_currentWindowWidth;
    static igMetaField *k_currentWindowHeight;
    static igMetaField *k_frustumLeft;
    static igMetaField *k_frustumRight;
    static igMetaField *k_frustumBottom;
    static igMetaField *k_frustumTop;
    static igMetaField *k_frustumNear;
    static igMetaField *k_frustumFar;
public:
    virtual void setContext(igContext *context);
    virtual void beginSprites();
    virtual void endSprites();
    virtual void draw(int count, int first);
    inline virtual void setSpriteSize(float size) { _spriteSize = size; }
    inline virtual void setSpriteSizeSpace(IG_GFX_SPRITE_SIZE_SPACE space) { _spriteSizeSpace = space; }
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
    inline virtual bool useHardwareSprites(const igVertexFormat &format) const { return 0; }
    igVertexArray *getVertexArray() const { return _vertexArray; }
    void setVertexArray(igVertexArray *vertexArray) { _vertexArray = vertexArray; }
    void setPointSpriteSize(unsigned int index, float size);
    void setPointSpriteSize(unsigned int index, igVec2f size);
protected:
    void updateScreenMatrices();
public:
    void getUniformHalfSize(unsigned int index, igVec2f &half);
    void getArrayHalfSize(unsigned int index, igVec2f &half);
    void getArrayHalfExtents(unsigned int index, igVec2f &half);
};
}
}

#endif
