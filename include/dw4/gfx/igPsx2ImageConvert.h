#ifndef DW4_GFX_IGPSX2IMAGECONVERT_H
#define DW4_GFX_IGPSX2IMAGECONVERT_H

#include "dw4/gfx/igImageConvert.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Gfx {
/* 8 bytes */
class igPsx2ImageConvert : public igImageConvert {
public:
    IG_OBJECT_DEFINE(igPsx2ImageConvert)
    virtual conversionFn *getPackConversionFn(IG_GFX_IMAGE_ORDER order, IG_GFX_TEXTURE_FORMAT packedFormat, bool isUnpack);
    virtual conversionFn *getConversionFn(IG_GFX_IMAGE_ORDER order, IG_GFX_TEXTURE_FORMAT sFmt, IG_GFX_TEXTURE_FORMAT tFmt, int xSize = 0, int ySize = 0);
    virtual void swapRGBA8888(unsigned char *pixels, int count, unsigned int *order);
    virtual void swapRGB888(unsigned char *pixels, int count, unsigned int *order);
    virtual void swapRGBA5551(unsigned char *pixels, int count, unsigned int *order);
    virtual void swapRGBA4444(unsigned char *pixels, int count, unsigned int *order);
    virtual void swapRGB565(unsigned char *pixels, int count, unsigned int *order);
    virtual void swapRGB332(unsigned char *pixels, int count, unsigned int *order);
    virtual void swapLA88(unsigned char *pixels, int count, unsigned int *order);
    virtual void swapRGBA2222(unsigned char *pixels, int count, unsigned int *order);
    virtual void swapLA44(unsigned char *pixels, int count, unsigned int *order);
    virtual void swapRGBA3328(unsigned char *pixels, int count, unsigned int *order);
    static void pal_8_To_rgba_8888(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void rgba_5551_To_rgba_8888(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void rgb_565_To_rgb_888(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void rgba_4444_To_rgba_8888(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void rgb_888_To_rgba_8888(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void rgb_888_To_rgba_5551(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void rgb_888_To_rgb_565(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void rgba_8888_To_rgb_888(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void rgba_8888_To_rgba_5551(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void rgba_8888_To_rgba_4444(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void la_44_To_la_88(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void la_88_To_la_44(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void la_88_To_rgba_8888(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void la_88_To_pal_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void la_88_To_pal_4(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void la_44_To_pal_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void la_44_To_pal_4(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void luminance_8_To_pal_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void alpha_8_To_pal_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
    static void alpha_8_To_pal_4(unsigned char *dest, const unsigned char *source, int nSample, void *misc);
};
}
}

#endif
