#ifndef DW4_GFX_IGVERTEXARRAY1_1_H
#define DW4_GFX_IGVERTEXARRAY1_1_H

#include "dw4/gfx/igVertexArray.h"
#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igVertexFormat.h"
#include "dw4/maths/igVec2f.h"

class igVec3f;

namespace Gap {
namespace Gfx {
/* Vertices whose components are fixed by an igVertexFormat. 48 bytes. */
class igVertexArray1_1 : public igVertexArray {
public:
    igSmartPointer<igMemoryPool> _memPool;         /* +24 */
    igVertexFormat _vertexFormat;                  /* +28 */
    float *_blendWeights;                          /* +32 */
    unsigned char *_blendIndices;                  /* +36 */
    unsigned int _blendIndex;                      /* +40 */
    float *_pointSpriteSize;                       /* +44 */
    IG_ABSTRACT_OBJECT_DEFINE(igVertexArray1_1)
    static igMetaField *k_memPool;
protected:
    static igMetaField *k_vertexFormat;
    static igMetaField *k_blendWeights;
    static igMetaField *k_blendIndices;
    static igMetaField *k_blendIndex;
    static igMetaField *k_pointSpriteSize;
public:
    inline const float *getBlendWeights() const { return _blendWeights; }
    inline const unsigned char *getBlendIndices() const { return _blendIndices; }
    inline void setBlendSequence(unsigned int blendSequenceParam) { _blendIndex = blendSequenceParam; }
    inline unsigned int getBlendSequence() const { return _blendIndex; }
protected:
    unsigned int allocateAbstractVertexArrayMemory();
    void freeAbstractVertexArrayMemory();
    void checkVDataSize();
public:
    virtual void userResetFields(bool resetPersistent);
    virtual void makeConcrete(igMetaObject *meta);
    static void userRegister();
private:
    static void arkRegisterUser();
public:
    using igVertexArray::configure;
    virtual unsigned int reconfigure(const igVertexFormat &vertexFormat, unsigned int vertexCount, unsigned int usageFlags, igVisualContext *context);
    virtual void cache();
    virtual unsigned int configure(unsigned int vertexFormatFlags, unsigned int vertexCount, unsigned int usageFlags, igVisualContext *context);
    virtual const igVertexFormat &getVertexFormat() const;
    virtual void setWeight(unsigned int which, unsigned int idx, float weight);
    virtual float getWeight(unsigned int which, unsigned int idx) const;
    virtual void validateBlendWeights();
    virtual void setBlendMatrixIndex(unsigned int which, unsigned int idx, unsigned char matrixIndex);
    virtual unsigned char getBlendMatrixIndex(unsigned int which, unsigned int idx) const;
    virtual void setPointSpriteSize(unsigned int idx, float size);
    virtual float getPointSpriteSize(unsigned int idx) const;
    virtual void setPointSpriteRadian(unsigned int idx, float radian);
    virtual float getPointSpriteRadian(unsigned int idx) const;
    virtual void setPointSpriteSize(unsigned int idx, igVec2f size);
    virtual void getPointSpriteSize(unsigned int idx, igVec2f &size) const;
    virtual void setBinormal(unsigned int idx, const igVec3f &binormal);
    virtual void getBinormal(unsigned int idx, igVec3f &binormal) const;
    virtual const igVec3f *getBinormal(unsigned int idx) const;
    virtual void setTangent(unsigned int idx, const igVec3f &tangent);
    virtual void getTangent(unsigned int idx, igVec3f &tangent) const;
    virtual const igVec3f *getTangent(unsigned int idx) const;
    virtual void freePointSpriteMemory();
    virtual void freeAbstractBiNormalsAndTangentsMemory();
    virtual unsigned int allocatePointSpriteMemory();
    virtual unsigned int allocateAbstractBiNormalsAndTangentsMemory();
};
}
}

#endif
