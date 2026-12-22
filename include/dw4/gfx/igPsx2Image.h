#ifndef DW4_GFX_IGPSX2IMAGE_H
#define DW4_GFX_IGPSX2IMAGE_H

#include "dw4/gfx/igMemoryImage.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Gfx {
/* An image that can be turned into the PlayStation 2's pixel formats. 92 bytes. */
class igPsx2Image : public igMemoryImage {
public:
    IG_OBJECT_DEFINE(igPsx2Image)
    virtual void initDefaults();
    virtual void releaseDefaults();
    virtual void makeAbstract(igMetaObject *meta);
    virtual void makeConcrete(igMetaObject *meta);
    virtual void copy(const igImage *src, bool copyImage = true);
    virtual void load(void *data, IG_GFX_TEXTURE_FORMAT pixelFormat, IG_GFX_IMAGE_ORDER order, int width, int height);
    virtual bool platformLoad(const char *fileName);
    virtual bool platformLoad(igFile *file);
    virtual bool platformSave(igFile *file);
    virtual bool platformConvert(IG_GFX_TEXTURE_FORMAT format, const igImage *img);
    virtual bool oldLoad(igFile *file);
    virtual bool toggleComponentOrder();
};
}
}

#endif
