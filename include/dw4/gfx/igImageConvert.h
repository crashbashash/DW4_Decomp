#ifndef DW4_GFX_IGIMAGECONVERT_H
#define DW4_GFX_IGIMAGECONVERT_H

#include "dw4/gfx/igImageUtils.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Gfx {
/* The functions that turn one pixel format into another. 8 bytes. */
class igImageConvert : public igImageUtils {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igImageConvert)
    typedef void (conversionFn)(unsigned char *dest, const unsigned char *source, int nSample, void *miscData);
    virtual conversionFn *getPackConversionFn(IG_GFX_IMAGE_ORDER order, IG_GFX_TEXTURE_FORMAT packedFormat, bool isUnpack) = 0;
    virtual conversionFn *getConversionFn(IG_GFX_IMAGE_ORDER order, IG_GFX_TEXTURE_FORMAT sFmt, IG_GFX_TEXTURE_FORMAT tFmt, int xSize = 0, int ySize = 0) = 0;
    virtual void swapRGBA8888(unsigned char *pixels, int count, unsigned int *order) = 0; /* our name */
    virtual void swapRGB888(unsigned char *pixels, int count, unsigned int *order) = 0; /* our name */
    virtual void swapRGBA5551(unsigned char *pixels, int count, unsigned int *order) = 0; /* our name */
    virtual void swapRGBA4444(unsigned char *pixels, int count, unsigned int *order) = 0; /* our name */
    virtual void swapRGB565(unsigned char *pixels, int count, unsigned int *order) = 0; /* our name */
    virtual void swapRGB332(unsigned char *pixels, int count, unsigned int *order) = 0; /* our name */
    virtual void swapLA88(unsigned char *pixels, int count, unsigned int *order) = 0; /* our name */
    virtual void swapRGBA2222(unsigned char *pixels, int count, unsigned int *order) = 0; /* our name */
    virtual void swapLA44(unsigned char *pixels, int count, unsigned int *order) = 0; /* our name */
    virtual void swapRGBA3328(unsigned char *pixels, int count, unsigned int *order) = 0; /* our name */
    static void pal_4_To_pal_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void luminance_8_To_alpha_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void alpha_8_To_luminance_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void pal_8_To_pal_4(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
};
}
}

#endif
