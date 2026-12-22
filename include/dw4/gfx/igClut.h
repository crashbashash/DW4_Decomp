#ifndef DW4_GFX_IGCLUT_H
#define DW4_GFX_IGCLUT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Gfx {
/* The colour table of a paletted image. 32 bytes. */
class igClut : public igObject {
public:
    IG_GFX_TEXTURE_FORMAT _fmt;                    /* +8 */
    unsigned int _numEntries;                      /* +12 */
    int _stride;                                   /* +16 */
    unsigned char *_pData;                         /* +20 */
    int _clutSize;                                 /* +24 */
    bool _clutDirty;                               /* +28 */
    bool _isAlphaScaled;                           /* +29 */
    char _pad30[2];
    IG_OBJECT_DEFINE(igClut)
protected:
    static igMetaField *k_fmt;
    static igMetaField *k_numEntries;
    static igMetaField *k_stride;
    static igMetaField *k_pData;
    static igMetaField *k_clutSize;
    static igMetaField *k_clutDirty;
    static igMetaField *k_isAlphaScaled;
public:
    inline void setClutDirty(bool clutDirtyParam) { _clutDirty = clutDirtyParam; }
    inline bool getClutDirty() const { return _clutDirty; }
    inline void setIsAlphaScaled(bool isAlphaScaledParam) { _isAlphaScaled = isAlphaScaledParam; }
    inline bool getIsAlphaScaled() const { return _isAlphaScaled; }
    inline int getSize() const { return _clutSize; }
    inline unsigned char *getData() { setClutDirty(true); return _pData; }
    inline const unsigned char *getData() const { return _pData; }
    inline int getNumEntries() const { return (int)_numEntries; }
    inline IG_GFX_TEXTURE_FORMAT getPixelFormat() const { return (IG_GFX_TEXTURE_FORMAT)(igEnum)_fmt; }
    inline int getStride() const { return _stride; }
    virtual bool load(const char *fileName);
    bool loadAct(const char *fileName);
    virtual bool load(IG_GFX_TEXTURE_FORMAT fmt, unsigned int numEntries, unsigned char *clutData);
    virtual bool loadBuffer(IG_GFX_TEXTURE_FORMAT fmt, unsigned int numEntries, unsigned char *clutData);
    void copy(const igClut *src, bool copy = true);
    void resize(int numClutEntries);
    virtual void releaseDefaults();
    bool scaleAlpha();
    bool unScaleAlpha();
protected:
    bool scaleAlphaWork();
    bool unScaleAlphaWork();
private:
    static int estimateClutSizeAndStride(IG_GFX_TEXTURE_FORMAT pfmt, unsigned int nEntries, int &clutSize, int &stride);
};
}
}

#endif
