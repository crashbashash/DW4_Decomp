#ifndef DW4_GFX_IGIMAGELOADER_H
#define DW4_GFX_IGIMAGELOADER_H

#include "dw4/gfx/igImageUtils.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Gfx {
/* The base of the readers of image files. 8 bytes. */
class igImageLoader : public igImageUtils {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igImageLoader)
    virtual bool load(igStringObj *fileName, igImage *image) = 0;
protected:
    void setImageData(igImage *image, void *data); /* our name */
    void estimateImageSize(igImage *image, IG_GFX_TEXTURE_FORMAT format, unsigned int width, unsigned int height, int &imageSize, unsigned int &components, int &bytesPerRow); /* our name */
};
}
}

#endif
