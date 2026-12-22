#ifndef DW4_GFX_IGFILEIMAGEPNG_H
#define DW4_GFX_IGFILEIMAGEPNG_H

#include "dw4/gfx/igFileImage.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/gfx/png.h"

namespace Gap {
namespace Gfx {
/* An image read from a PNG file. 96 bytes. */
class igFileImagePng : public igFileImage {
public:
    igSmartPointer<igFile> _file;                  /* +92 */
    IG_OBJECT_DEFINE(igFileImagePng)
protected:
    static igMetaField *k_file;
public:
    virtual void releaseDefaults();
    virtual void copy(const igImage *src, bool copyImage = true);
    virtual bool load(const char *fileName);
    virtual bool toggleComponentOrder();
protected:
    bool cleanup(png_structp png, png_infop info, png_infop endInfo, unsigned char **rowPointers, unsigned char *pixels, bool result, bool reading);
public:
    IG_GFX_TEXTURE_FORMAT estimatePixelFormat(int bitDepth, int colorType, png_color_8p significantBits, IG_GFX_TEXTURE_FORMAT *format);
    bool setReadTransforms(png_structp png, png_infop info);
};
}
}

#endif
