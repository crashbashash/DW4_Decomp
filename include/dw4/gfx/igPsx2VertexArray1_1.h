#ifndef DW4_GFX_IGPSX2VERTEXARRAY1_1_H
#define DW4_GFX_IGPSX2VERTEXARRAY1_1_H

#include "dw4/gfx/igVertexArray1_1.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igPointerList.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igPsx2LongList.h"

class igVec2f;
class igVec3f;
class igVec4f;
class igVertexFormat;
struct igComponentEditInfo;
struct igMatrix44f;

namespace Gap {
namespace Gfx {
/* Vertices for the PlayStation 2, with the results of blending on the CPU. 144 bytes. */
class igPsx2VertexArray1_1 : public igVertexArray1_1 {
public:
    igSmartPointer<igPointerList> _pBlendedVertsList; /* +48 */
    igSmartPointer<igPointerList> _pBlendedNormsList; /* +52 */
    igSmartPointer<igPsx2LongList> _pWaitSeqList;  /* +56 */
    int _lastArrayUsed;                            /* +60 */
    long long _lSequence;                          /* +64 */
    int _textureCoordCompiled[16];                 /* +72 */
    int _multipassCompiled;                        /* +136 */
    char _pad140[4];
    IG_OBJECT_DEFINE(igPsx2VertexArray1_1)
private:
    static igMetaField *k_pBlendedVertsList;
    static igMetaField *k_pBlendedNormsList;
    static igMetaField *k_pWaitSeqList;
    static igMetaField *k_lastArrayUsed;
    static igMetaField *k_lSequence;
    static igMetaField *k_textureCoordCompiled;
    static igMetaField *k_multipassCompiled;
public:
    virtual void initDefaults();
    virtual void releaseDefaults();
    virtual void makeAbstract(igMetaObject *meta);
    virtual void makeConcrete(igMetaObject *meta);
    virtual unsigned int configure(const igVertexFormat &vertexFormat, unsigned int vertexCount, unsigned int usageFlags, igVisualContext *context);
    virtual void getEditableComponent(igComponentEditInfo *componentInfo, unsigned int editFlags);
    virtual void commitComponentEdits(const igComponentEditInfo &componentInfo, unsigned int commitFlags);
    virtual void setPosition(unsigned int idx, const igVec3f &position);
    virtual void getPosition(unsigned int idx, igVec3f &position) const;
    virtual const igVec3f *getPosition(unsigned int idx) const;
    virtual void setNormal(unsigned int idx, const igVec3f &normal);
    virtual void getNormal(unsigned int idx, igVec3f &normal) const;
    virtual const igVec3f *getNormal(unsigned int idx) const;
    virtual void setColor(unsigned int idx, unsigned int abgr);
    virtual void setColor(unsigned int idx, const igVec4f &rgba);
    virtual unsigned int getColor(unsigned int idx) const;
    virtual void getColor(unsigned int idx, igVec4f &rgba) const;
    virtual void setTextureCoord(unsigned int which, unsigned int idx, const igVec2f &coord);
    virtual void getTextureCoord(unsigned int which, unsigned int idx, igVec2f &coord) const;
    virtual const igVec2f *getTextureCoord(unsigned int which, unsigned int idx) const;
    virtual void setPointSpriteRadian(unsigned int idx, float radian);
    virtual float getPointSpriteRadian(unsigned int idx) const;
    virtual void reset();
protected:
    void allocateBlendedVertexLists();
    void freeBlendedVertexLists();
public:
    void blendVertices(unsigned int blendIndex, const igMatrix44f *blendMatrices, const igMatrix44f *inverseTranspose, void **blendedPositions, void **blendedNormals, unsigned int matrixCount);
    void setWaitSequence(int sequence);
};
}
}

#endif
