namespace Gap {
namespace Gfx {

void igPsx2ImageConvert::swapRGBA8888(unsigned char *pixels, int count, unsigned int *order)
{
}

void igPsx2ImageConvert::swapRGB888(unsigned char *pixels, int count, unsigned int *order)
{
}

/* Exchanges the two orders of 16-bit pixels, in both directions: alpha in the lowest bit and red in the highest five,
 * and the PS2's, red in the lowest five and alpha in the highest bit. `order` says which one the pixels have. */
void igPsx2ImageConvert::swapRGBA5551(unsigned char *pixels, int count, unsigned int *order)
{
    unsigned int psx2Texel;
    if (*order == IG_GFX_IMAGE_ORDER_DEFAULT) {
        for (int i = 0; i < count; i++) {
            unsigned int texel = pixels[0]; texel |= pixels[1] << 8;
            unsigned int swapped = ((texel & 0x3E) << 9) | (((texel & 0xF800) >> 11) | ((texel & 0x7C0) >> 1)) | ((texel & 1) ? 0x8000 : 0);
            pixels[0] = swapped;
            pixels[1] = (swapped & 0xFF00) >> 8;
            pixels += 2;
        }
        return;
    }
    for (int j = 0; j < count; j++) {
        psx2Texel = pixels[0]; psx2Texel |= pixels[1] << 8;
        unsigned int colorBits = ((psx2Texel & 0x1F) << 11) | (((psx2Texel & 0x7C00) >> 9) | ((psx2Texel & 0x3E0) << 1));
        unsigned int alphaBit = (psx2Texel & 0x8000) != 0;
        unsigned int original = colorBits | alphaBit;
        pixels[0] = original;
        pixels[1] = (original & 0xFF00) >> 8;
        pixels += 2;
    }
}

void igPsx2ImageConvert::swapRGBA4444(unsigned char *pixels, int count, unsigned int *order)
{
    unsigned int psx2Texel;
    if (*order == IG_GFX_IMAGE_ORDER_DEFAULT) {
        for (int j = 0; j < count; j++) {
            unsigned int texel;
            texel=pixels[0]; texel|=pixels[1]<<8;
            texel = ((texel & 0xf) << 12) | ((texel & 0xf0) << 4) | ((texel & 0xf00) >> 4) | ((texel & 0xf000) >> 12);
            pixels[0] = texel;
            pixels[1] = (texel & 0xff00) >> 8;
            pixels += 2;
        }
    } else {
        for (int i = 0; i < count; i++) {
            psx2Texel=pixels[0]; psx2Texel|=pixels[1]<<8;
            psx2Texel = ((psx2Texel & 0xf000) >> 12) | ((psx2Texel & 0xf00) >> 4) | ((psx2Texel & 0xf0) << 4) | ((psx2Texel & 0xf) << 12);
            pixels[0] = psx2Texel;
            pixels[1] = (psx2Texel & 0xff00) >> 8;
            pixels += 2;
        }
    }
}

void igPsx2ImageConvert::swapRGB565(unsigned char *pixels, int count, unsigned int *order)
{
    for (int i = 0; i < count; i++) {
        unsigned int texel;
        texel=pixels[0]; texel|=pixels[1]<<8;
        unsigned int swapped = ((texel & 0x1F) << 11) | (((texel & 0xF800) >> 11) | (texel & 0x7E0));
        pixels[0] = swapped;
        pixels[1] = (swapped & 0xFF00) >> 8;
        pixels += 2;
    }
}

void igPsx2ImageConvert::swapRGB332(unsigned char *pixels, int count, unsigned int *order)
{
}

void igPsx2ImageConvert::swapLA88(unsigned char *pixels, int count, unsigned int *order)
{
}

void igPsx2ImageConvert::swapRGBA2222(unsigned char *pixels, int count, unsigned int *order)
{
}

void igPsx2ImageConvert::swapLA44(unsigned char *pixels, int count, unsigned int *order)
{
    for (int i = 0; i < count; i++) {
        unsigned char texel = *pixels;
        *pixels = ((texel & 0xF0) >> 4) | ((texel & 0xF) * 0x10);
        pixels++;
    }
}

void igPsx2ImageConvert::swapRGBA3328(unsigned char *pixels, int count, unsigned int *order)
{
}

bool igPsx2Image::toggleComponentOrder()
{
    bool toggled = true;
    if (_order == IG_GFX_IMAGE_ORDER_DEFAULT) {
        _order = IG_GFX_IMAGE_ORDER_PSX2;
    } else if (_order == IG_GFX_IMAGE_ORDER_PSX2) {
        _order = IG_GFX_IMAGE_ORDER_DEFAULT;
    } else {
        toggled = false;
    }
    return toggled;
}

/* The empty cases, a format converted to itself and a format with no conversion, are in retail's switch tables. */
igImageConvert::conversionFn *igPsx2ImageConvert::getConversionFn(IG_GFX_IMAGE_ORDER order, IG_GFX_TEXTURE_FORMAT sFmt, IG_GFX_TEXTURE_FORMAT tFmt, int xSize, int ySize)
{
    switch (sFmt) {
    case IG_GFX_TEXTURE_FORMAT_X_4:
        switch (tFmt) {
        case IG_GFX_TEXTURE_FORMAT_X_8: return pal_4_To_pal_8;
        case IG_GFX_TEXTURE_FORMAT_X_4: break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_X_8:
        switch (tFmt) {
        case IG_GFX_TEXTURE_FORMAT_X_4: return pal_8_To_pal_4;
        case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32: return pal_8_To_rgba_8888;
        case IG_GFX_TEXTURE_FORMAT_X_8: break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_2222_8:
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_332_8:
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
        switch (tFmt) {
        case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32: return rgba_5551_To_rgba_8888;
        case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16: break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_565_16:
        switch (tFmt) {
        case IG_GFX_TEXTURE_FORMAT_RGB_888_24: return rgb_565_To_rgb_888;
        case IG_GFX_TEXTURE_FORMAT_RGB_565_16: break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
        switch (tFmt) {
        case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32: return rgba_4444_To_rgba_8888;
        case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16: break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_3328_16:
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_888_24:
        switch (tFmt) {
        case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32: return rgb_888_To_rgba_8888;
        case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16: return rgb_888_To_rgba_5551;
        case IG_GFX_TEXTURE_FORMAT_RGB_565_16: return rgb_888_To_rgb_565;
        case IG_GFX_TEXTURE_FORMAT_RGB_888_24: break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
        switch (tFmt) {
        case IG_GFX_TEXTURE_FORMAT_RGB_888_24: return rgba_8888_To_rgb_888;
        case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16: return rgba_8888_To_rgba_5551;
        case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16: return rgba_8888_To_rgba_4444;
        case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32: break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_L_8:
        switch (tFmt) {
        case IG_GFX_TEXTURE_FORMAT_A_8: return luminance_8_To_alpha_8;
        case IG_GFX_TEXTURE_FORMAT_X_8: return luminance_8_To_pal_8;
        case IG_GFX_TEXTURE_FORMAT_L_8: break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_A_8:
        switch (tFmt) {
        case IG_GFX_TEXTURE_FORMAT_L_8: return alpha_8_To_luminance_8;
        case IG_GFX_TEXTURE_FORMAT_X_8: return alpha_8_To_pal_8;
        case IG_GFX_TEXTURE_FORMAT_X_4: return alpha_8_To_pal_4;
        case IG_GFX_TEXTURE_FORMAT_A_8: break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
        switch (tFmt) {
        case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32: return la_88_To_rgba_8888;
        case IG_GFX_TEXTURE_FORMAT_LA_44_8: return la_88_To_la_44;
        case IG_GFX_TEXTURE_FORMAT_X_8: return la_88_To_pal_8;
        case IG_GFX_TEXTURE_FORMAT_X_4: return la_88_To_pal_4;
        case IG_GFX_TEXTURE_FORMAT_LA_88_16: break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
        switch (tFmt) {
        case IG_GFX_TEXTURE_FORMAT_LA_88_16: return la_44_To_la_88;
        case IG_GFX_TEXTURE_FORMAT_X_8: return la_44_To_pal_8;
        case IG_GFX_TEXTURE_FORMAT_X_4: return la_44_To_pal_4;
        case IG_GFX_TEXTURE_FORMAT_LA_44_8: break;
        }
        break;
    }
    return 0;
}

igImageConvert::conversionFn *igPsx2ImageConvert::getPackConversionFn(IG_GFX_IMAGE_ORDER order, IG_GFX_TEXTURE_FORMAT packedFormat, bool isUnpack)
{
    switch (packedFormat) {
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
        return isUnpack ? la_44_To_la_88 : la_88_To_la_44;
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
        return isUnpack ? rgba_5551_To_rgba_8888 : rgba_8888_To_rgba_5551;
    case IG_GFX_TEXTURE_FORMAT_RGB_565_16:
        return isUnpack ? rgb_565_To_rgb_888 : rgb_888_To_rgb_565;
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
        return isUnpack ? rgba_4444_To_rgba_8888 : rgba_8888_To_rgba_4444;
    case IG_GFX_TEXTURE_FORMAT_X_4:
        return isUnpack ? pal_4_To_pal_8 : pal_8_To_pal_4;
    default:
        return 0;
    }
}

/* The functions below convert `nSample` pixels; `misc` is the palette of an indexed source, or a single alpha for a
 * source without one.
 *
 * Pixels of 16 bits have red in the lowest bits: 5551 five bits a colour and alpha on top, 565 six for green, 4444 four
 * bits each. Those of 24 and 32 bits have a byte a component, red first. The 32-bit ones have the GS's alpha, where 128
 * is 1: an alpha of 255 is halved, rounded up, and going to 5551 and 4444 it is doubled again. */
static inline int ClampIndex(int index, int last)
{
    if (index >= last) {
        return last;
    } else {
        return index;
    }
}

void igPsx2ImageConvert::pal_8_To_rgba_8888(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    igClut *clut = (igClut *)misc;
    clut->_clutDirty = true;
    unsigned int *colors = (unsigned int *)clut->_pData;
    int last = clut->_numEntries;
    const unsigned char *src = source + nSample - 1;
    unsigned int *dst = (unsigned int *)dest + nSample - 1;
    for (int i = 0; i < nSample; i++, src--) {
        *dst-- = colors[ClampIndex(*src, last)];
    }
}

/* Each colour's five bits become the highest five of its byte, and the alpha bit an alpha of 128, the GS's 1. It goes from
 * the last pixel back, so that a picture can grow in its own place. */
void igPsx2ImageConvert::rgba_5551_To_rgba_8888(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    unsigned int *dst = (unsigned int *)dest + nSample - 1;
    const unsigned short *src = (const unsigned short *)source + nSample - 1;

    for (int i = 0; i < nSample; i++) {
        *dst-- = ((((unsigned int)*src & 0x8000) >> 8) << 24) | ((*src & 0x7C00) << 9) | ((*src & 0x3E0) << 6)
             | ((*src & 0x1F) << 3);
        src--;
    }
}

void igPsx2ImageConvert::rgb_565_To_rgb_888(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    unsigned char *dst = dest + nSample * 3 - 3;
    const unsigned short *src = (const unsigned short *)source + nSample - 1;

    for (int i = 0; i < nSample; i++) {
        unsigned int texel = *src;
        dst[0] = (texel & 0x1F) << 3;
        dst[1] = (texel >> 3) & 0xFC;
        dst[2] = (texel >> 8) & 0xF8;
        src--;
        dst -= 3;
    }
}

void igPsx2ImageConvert::rgba_4444_To_rgba_8888(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    unsigned int *dst = (unsigned int *)dest + nSample - 1;
    const unsigned short *src = (const unsigned short *)source + nSample - 1;

    for (int i = 0; i < nSample; i++) {
        unsigned int texel = *src;
        unsigned int alpha = ((texel >> 8) & 0xF0) + ((texel >> 12) & 0xF);
        alpha = ((alpha >> 1) + (alpha & 1)) << 24;
        unsigned int g = texel & 0xF0;
        unsigned int b = texel & 0xF00;
        unsigned int r = texel & 0xF;
        *dst-- = r | (r << 4) | ((g << 8) | (g << 4) | (alpha | ((b << 12) | (b << 8))));
        src--;
    }
}

void igPsx2ImageConvert::rgb_888_To_rgba_8888(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    const unsigned char *alphaSrc = (const unsigned char *)misc;
    unsigned int *dst = (unsigned int *)dest + nSample - 1;
    const unsigned char *src = source + nSample * 3 - 3;
    unsigned int alpha = 0x80000000;     /* opaque */

    if (alphaSrc) {
        alpha = ((unsigned int)*alphaSrc >> 1) + (*alphaSrc & 1);
        alpha <<= 24;
    }
    for (int i = 0; i < nSample; i++) {
        *dst-- = alpha | (src[2] << 16) | (src[1] << 8) | src[0];
        src -= 3;
    }
}

void igPsx2ImageConvert::rgb_888_To_rgba_5551(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    const unsigned char *alphaSrc = (const unsigned char *)misc;
    unsigned short *dst = (unsigned short *)dest;
    const unsigned char *src = source;
    unsigned int alpha = 0x8000;

    if (alphaSrc) {
        alpha = (*alphaSrc & 0x80) << 8;
        alpha &= 0x8000;
    }
    for (int i = 0; i < nSample; i++) {
        *dst++ = alpha | ((src[2] & 0xF8u) << 7) | ((src[1] & 0xF8u) << 2) | ((src[0] & 0xF8u) >> 3);
        src += 3;
    }
}

void igPsx2ImageConvert::rgb_888_To_rgb_565(unsigned char *dest, const unsigned char *source, int nSample, void *misc) {
    unsigned short *dst = (unsigned short *)dest;
    const unsigned char *src = source;
    for (int i = 0; i < nSample; i++) {
        *dst++ = ((src[2] & 0xF8u) << 8) | ((src[1] & 0xFCu) << 3) | ((src[0] & 0xF8u) >> 3);
        src += 3;
    }
}

void igPsx2ImageConvert::rgba_8888_To_rgb_888(unsigned char *dest, const unsigned char *source, int nSample, void *misc) {
    unsigned char *dst = dest;
    const unsigned int *src = (const unsigned int *)source;
    for (int i = 0; i < nSample; i++) {
        unsigned int pixel = *src;
        dst[0] = pixel;
        dst[1] = (pixel & 0xFF00) >> 8;
        dst[2] = (pixel & 0xFF0000) >> 16;
        dst += 3;
        src++;
    }
}

/* The highest five bits of each colour, and one bit of alpha, set for an alpha of 64 (one half) to 191. The alpha is doubled
 * for that; 128, the GS's 1, would lose its only bit, so from there the complement is doubled, which makes 254 of it. From 192
 * on the bit is clear again. */
void igPsx2ImageConvert::rgba_8888_To_rgba_5551(unsigned char *dest, const unsigned char *source, int nSample, void *misc) {
    unsigned short *dst = (unsigned short *)dest;
    const unsigned int *src = (const unsigned int *)source;
    for (int i = 0; i < nSample; i++, src++) {
        unsigned int pixel = *src;
        unsigned int alpha = pixel >> 24;
        unsigned int scaledAlpha;
        if (alpha & 0x80) {
            scaledAlpha = ~(alpha & 0xFF) << 1;
        } else {
            scaledAlpha = alpha << 1;
        }
        *dst++ = ((scaledAlpha & 0x80) << 8) | ((pixel & 0xF80000) >> 9) | ((pixel & 0xF800) >> 6) | ((pixel & 0xF8) >> 3);
    }
}

void igPsx2ImageConvert::rgba_8888_To_rgba_4444(unsigned char *dest, const unsigned char *source, int nSample, void *misc) {
    unsigned short *dst = (unsigned short *)dest;
    const unsigned int *src = (const unsigned int *)source;
    for (int i = 0; i < nSample; i++, src++) {
        unsigned int pixel = *src;
        unsigned int alpha = pixel >> 24;
        unsigned int scaledAlpha;
        if (alpha & 0x80) {
            scaledAlpha = ~(alpha & 0xFF) << 1;
        } else {
            scaledAlpha = alpha << 1;
        }
        *dst++ = ((scaledAlpha & 0xF0) << 8) | ((pixel & 0xF00000) >> 12) | ((pixel & 0xF000) >> 8) | ((pixel & 0xF0) >> 4);
    }
}

void igPsx2ImageConvert::la_44_To_la_88(unsigned char *dest, const unsigned char *source, int nSample, void *misc) {
    unsigned short *dst = (unsigned short *)dest + nSample - 1;
    const unsigned char *src = source + nSample - 1;
    for (int i = 0; i < nSample; i++) {
        unsigned int lo = *src & 0x0F;
        unsigned int hi = *src & 0xF0;
        hi |= hi >> 4;
        lo |= lo << 4;
        *dst-- = (hi << 8) | lo;
        src--;
    }
}

void igPsx2ImageConvert::la_88_To_la_44(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    unsigned char *dst = dest;
    const unsigned short *src = (const unsigned short *)source;

    for (int i = 0; i < nSample; i++) {
        *dst++ = (((unsigned int)src[0] >> 8) & 0xF0) | ((src[0] & 0xF0u) >> 4);
        src++;
    }
}

void igPsx2ImageConvert::la_88_To_rgba_8888(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    unsigned int *dst = (unsigned int *)dest;
    const unsigned short *src = (const unsigned short *)source;

    for (int i = 0; i < nSample; i++) {
        unsigned int lum = *src & 0xFF;
        unsigned int hi = *src & 0xFF00;
        unsigned int alpha = (hi >> 9) + ((hi >> 8) & 1);
        *dst++ = (alpha << 24) | (lum << 16) | (lum << 8) | lum;
        src++;
    }
}

void igPsx2ImageConvert::la_88_To_pal_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    unsigned char *dst = dest;
    const unsigned short *src = (const unsigned short *)source;

    for (int i = 0; i < nSample; i++) {
        *dst++ = (((unsigned int)src[0] >> 4) & 0xF) | (((unsigned int)src[0] >> 8) & 0xF0);
        src++;
    }
}

/* An index of four bits, the two highest of the alpha above the two highest of the intensity; two pixels a byte, the
 * first one in the upper half. */
void igPsx2ImageConvert::la_88_To_pal_4(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    unsigned char *dst = dest;
    const unsigned short *src = (const unsigned short *)source;

    for (int i = 0; i < nSample; i += 2) {
        *dst++ = ((src[0] & 0xC0u) >> 2) | (((unsigned int)src[0] >> 8) & 0xC0u)
               | ((src[1] & 0xC0u) >> 6) | ((((unsigned int)src[1] >> 8) & 0xC0u) >> 4);
        src += 2;
    }
}

void igPsx2ImageConvert::la_44_To_pal_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    memcpy(dest, source, nSample);
}

/* Makes indices of four bits for a palette that holds every pair of a two-bit alpha and a two-bit intensity. A source byte is
 * one pixel, alpha in the upper half and intensity in the lower; the two highest bits of each (0xC0, 0x0C) are kept, alpha
 * above intensity. Two pixels go into a byte, the first one in its upper half. */
void igPsx2ImageConvert::la_44_To_pal_4(unsigned char *dest, const unsigned char *source, int nSample, void *misc) {
    unsigned char *dst = dest;
    const unsigned char *src = source;
    for (int i = 0; i < nSample; i += 2) {
        *dst++ = (src[0] & 0xC0u) | ((src[0] & 0x0Cu) << 2) | ((src[1] & 0xC0u) >> 4) | ((src[1] & 0x0Cu) >> 2);
        src += 2;
    }
}

void igPsx2ImageConvert::alpha_8_To_pal_4(unsigned char *dest, const unsigned char *source, int nSample, void *misc) {
    unsigned char *dst = dest;
    const unsigned char *src = source;
    int i; for (i = 0; i < nSample; i += 2) { *dst++ = (src[0] & 0xF0) | ((src[1] & 0xF0u) >> 4); src += 2; }
}

void igPsx2ImageConvert::luminance_8_To_pal_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    if (dest != source) {
        memmove(dest, source, nSample);
    }
}

void igPsx2ImageConvert::alpha_8_To_pal_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    if (dest != source) {
        memmove(dest, source, nSample);
    }
}
}
}
