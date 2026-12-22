#ifndef DW4_ATTRS_IGTEXTUREATTR_H
#define DW4_ATTRS_IGTEXTUREATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/attrs/igImageMipMapList.h"
#include "dw4/attrs/igTextureUnloadAttr.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/gfx/igImage.h"
#include "dw4/gfx/igVisualContext.h"

namespace Gap {
namespace Attrs {
/* A texture: its image and mipmaps, its filters and what lies beyond its edges. 72 bytes. */
class igTextureAttr : public igVisualAttribute {
public:
    igSmartPointer<igVisualContext> _vc;           /* +12 */
    unsigned int _bColor;                          /* +16 */
    IG_GFX_TEXTURE_FILTER _magFilter;              /* +20 */
    IG_GFX_TEXTURE_FILTER _minFilter;              /* +24 */
    IG_GFX_TEXTURE_WRAP _wrapS;                    /* +28 */
    IG_GFX_TEXTURE_WRAP _wrapT;                    /* +32 */
    int _texId;                                    /* +36 */
    IG_GFX_TEXTURE_MODE _mipmapMode;               /* +40 */
    IG_GFX_TEXTURE_SOURCE _source;                 /* +44 */
    igSmartPointer<igImage> _image;                /* +48 */
    bool _paging;                                  /* +52 */
    char _pad53[3];
    igSmartPointer<igTextureUnloadAttr> _tu;       /* +56 */
    int _imageCount;                               /* +60 */
    igSmartPointer<igImageMipMapList> _imageMipMaps; /* +64 */
    void *_videoBuffer;                            /* +68 */
    IG_OBJECT_DEFINE(igTextureAttr)
protected:
    static igMetaField *k_bColor;
    static igMetaField *k_magFilter;
    static igMetaField *k_minFilter;
    static igMetaField *k_wrapS;
    static igMetaField *k_wrapT;
    static igMetaField *k_texId;
    static igMetaField *k_mipmapMode;
    static igMetaField *k_source;
    static igMetaField *k_image;
    static igMetaField *k_paging;
    static igMetaField *k_tu;
    static igMetaField *k_imageCount;
    static igMetaField *k_imageMipMaps;
    static igMetaField *k_vc;
    static igMetaField *k_videoBuffer;
public:
    virtual void releaseDefaults();
    virtual void postFileRead();
    virtual void apply(igVisualContext *vc);
    virtual void synchronizeDefault(igVisualContext *vc);
    virtual void reset();
    inline virtual void setMagnificationFilter(IG_GFX_TEXTURE_FILTER mag) { _magFilter = mag; }
    inline virtual void setMinificationFilter(IG_GFX_TEXTURE_FILTER min) { _minFilter = min; }
    inline IG_GFX_TEXTURE_FILTER getMagnificationFilter() const { return (IG_GFX_TEXTURE_FILTER)(igEnum)_magFilter; }
    inline IG_GFX_TEXTURE_FILTER getMinificationFilter() const { return (IG_GFX_TEXTURE_FILTER)(igEnum)_minFilter; }
    inline virtual void setWrapS(IG_GFX_TEXTURE_WRAP wrap) { _wrapS = wrap; }
    inline virtual void setWrapT(IG_GFX_TEXTURE_WRAP wrap) { _wrapT = wrap; }
    inline IG_GFX_TEXTURE_WRAP getWrapS() const { return (IG_GFX_TEXTURE_WRAP)(igEnum)_wrapS; }
    inline IG_GFX_TEXTURE_WRAP getWrapT() const { return (IG_GFX_TEXTURE_WRAP)(igEnum)_wrapT; }
    inline void setVideoBuffer(void *videoBufferParam) { _videoBuffer = videoBufferParam; }
    inline const void *getVideoBuffer() const { return _videoBuffer; }
    inline void setSource(IG_GFX_TEXTURE_SOURCE source) { _source = source; }
    inline IG_GFX_TEXTURE_SOURCE getSource() { return (IG_GFX_TEXTURE_SOURCE)(igEnum)_source; }
    void setImage(igImage *img, int level);
    igImage *getImage(int level) const;
    inline void setHandle(int id) { _texId = id; }
    inline int getHandle() { return _texId; }
    inline virtual void setVisualContext(igVisualContext *vc) { _vc = vc; }
    inline igVisualContext *getVisualContext() { return _vc; }
    virtual char *generateKey(bool stripPath, igMemoryPool *mp);
    virtual bool isKeyForAttr(char *key);
};
}
}

#endif
