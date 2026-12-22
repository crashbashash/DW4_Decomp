namespace Gap {
namespace Gfx {

void igPsx2ImageConvert::swapRGBA8888(unsigned char *pixels, int count, unsigned int *order)
{
}

void igPsx2ImageConvert::swapRGB888(unsigned char *pixels, int count, unsigned int *order)
{
}

void igPsx2ImageConvert::swapRGBA5551(unsigned char *pixels, int count, unsigned int *order)
{
    unsigned int c1;
    int i;
    unsigned int r;
    unsigned int v;
    unsigned int v2;
    unsigned int r2;
    int j;
    unsigned int c0;
    if (*order == IG_GFX_IMAGE_ORDER_DEFAULT) {
        for (i = 0; i < count; i++) {
            v = pixels[0]; v |= pixels[1] << 8;
            r = ((v & 0x3E) << 9) | (((v & 0xF800) >> 11) | ((v & 0x7C0) >> 1)) | ((v & 1) ? 0x8000 : 0);
            pixels[0] = r;
            pixels[1] = (r & 0xFF00) >> 8;
            pixels += 2;
        }
        return;
    }
    for (j = 0; j < count; j++) {
        v2 = pixels[0]; v2 |= pixels[1] << 8;
        c0 = ((v2 & 0x1F) << 11) | (((v2 & 0x7C00) >> 9) | ((v2 & 0x3E0) << 1));
        c1 = (v2 & 0x8000) != 0;
        r2 = c0 | c1;
        pixels[0] = r2;
        pixels[1] = (r2 & 0xFF00) >> 8;
        pixels += 2;
    }
}

void igPsx2ImageConvert::swapRGBA4444(unsigned char *pixels, int count, unsigned int *order)
{
    int j;
    unsigned int vb;
    int i;
    unsigned int va;
    if (*order == IG_GFX_IMAGE_ORDER_DEFAULT) {
        for (j = 0; j < count; j++) {
            va=pixels[0]; va|=pixels[1]<<8;
            va = ((va & 0xf) << 12) | ((va & 0xf0) << 4) | ((va & 0xf00) >> 4) | ((va & 0xf000) >> 12);
            pixels[0] = va;
            pixels[1] = (va & 0xff00) >> 8;
            pixels += 2;
        }
    } else {
        for (i = 0; i < count; i++) {
            vb=pixels[0]; vb|=pixels[1]<<8;
            vb = ((vb & 0xf000) >> 12) | ((vb & 0xf00) >> 4) | ((vb & 0xf0) << 4) | ((vb & 0xf) << 12);
            pixels[0] = vb;
            pixels[1] = (vb & 0xff00) >> 8;
            pixels += 2;
        }
    }
}

void igPsx2ImageConvert::swapRGB565(unsigned char *pixels, int count, unsigned int *order)
{
    int i;
    unsigned int v;
    unsigned int t;
    for (i = 0; i < count; i++) {
        t=pixels[0]; t|=pixels[1]<<8;
        v = ((t & 0x1F) << 11) | (((t & 0xF800) >> 11) | (t & 0x7E0));
        pixels[0] = v;
        pixels[1] = (v & 0xFF00) >> 8;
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
    int i;
    for (i = 0; i < count; i++) {
        unsigned char t = *pixels;
        *pixels = ((int) (t & 0xF0) >> 4) | ((t & 0xF) * 0x10);
        pixels++;
    }
}

void igPsx2ImageConvert::swapRGBA3328(unsigned char *pixels, int count, unsigned int *order)
{
}

bool igPsx2Image::toggleComponentOrder()
{
    bool r = true;
    if (_order == IG_GFX_IMAGE_ORDER_DEFAULT) {
        _order = IG_GFX_IMAGE_ORDER_PSX2;
    } else if (_order == IG_GFX_IMAGE_ORDER_PSX2) {
        _order = IG_GFX_IMAGE_ORDER_DEFAULT;
    } else {
        r = false;
    }
    return r;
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
    ImagePalette *palette = (ImagePalette *)misc;
    palette->used = 1;
    unsigned int *colors = palette->colors;
    int last = palette->lastIndex;
    const unsigned char *s = source + nSample - 1;
    unsigned int *d = (unsigned int *)dest + nSample - 1;
    for (int i = 0; i < nSample; i++, s--) {
        *d-- = colors[ClampIndex(*s, last)];
    }
}

void igPsx2ImageConvert::rgba_5551_To_rgba_8888(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    unsigned int *d = (unsigned int *)dest + nSample - 1;
    const unsigned short *s = (const unsigned short *)source + nSample - 1;
    int i;

    for (i = 0; i < nSample; i++) {
        *d-- = ((((unsigned int)*s & 0x8000) >> 8) << 24) | ((*s & 0x7C00) << 9) | ((*s & 0x3E0) << 6)
             | ((*s & 0x1F) << 3);
        s--;
    }
}

void igPsx2ImageConvert::rgb_565_To_rgb_888(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    unsigned char *d = dest + nSample * 3 - 3;
    const unsigned short *s = (const unsigned short *)source + nSample - 1;

    for (int i = 0; i < nSample; i++) {
        unsigned int px = *s;
        d[0] = (px & 0x1F) << 3;
        d[1] = (px >> 3) & 0xFC;
        d[2] = (px >> 8) & 0xF8;
        s--;
        d -= 3;
    }
}

void igPsx2ImageConvert::rgba_4444_To_rgba_8888(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    unsigned int *d = (unsigned int *)dest + nSample - 1;
    const unsigned short *s = (const unsigned short *)source + nSample - 1;

    for (int i = 0; i < nSample; i++) {
        unsigned int px = *s;
        unsigned int alpha = ((px >> 8) & 0xF0) + ((px >> 12) & 0xF);
        alpha = ((alpha >> 1) + (alpha & 1)) << 24;
        unsigned int g = px & 0xF0;
        unsigned int b = px & 0xF00;
        unsigned int r = px & 0xF;
        *d-- = (r | (r << 4)) | (((g << 8) | (g << 4)) | (alpha | ((b << 12) | (b << 8))));
        s--;
    }
}

void igPsx2ImageConvert::rgb_888_To_rgba_8888(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    const unsigned char *alphaSrc = (const unsigned char *)misc;
    unsigned int *d = (unsigned int *)dest + nSample - 1;
    const unsigned char *s = source + nSample * 3 - 3;
    unsigned int alpha = 0x80000000;
    int i;

    if (alphaSrc) {
        alpha = ((unsigned int)*alphaSrc >> 1) + (*alphaSrc & 1);
        alpha <<= 24;
    }
    for (i = 0; i < nSample; i++) {
        *d-- = alpha | (s[2] << 16) | (s[1] << 8) | s[0];
        s -= 3;
    }
}

void igPsx2ImageConvert::rgb_888_To_rgba_5551(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    const unsigned char *alphaSrc = (const unsigned char *)misc;
    unsigned short *dst = (unsigned short *)dest;
    const unsigned char *src = source;
    unsigned int alpha = 0x8000;
    int i;

    if (alphaSrc) {
        alpha = (*alphaSrc & 0x80) << 8;
        alpha &= 0x8000;
    }
    for (i = 0; i < nSample; i++) {
        *dst++ = alpha | ((src[2] & 0xF8u) << 7) | ((src[1] & 0xF8u) << 2) | ((src[0] & 0xF8u) >> 3);
        src += 3;
    }
}

void igPsx2ImageConvert::rgb_888_To_rgb_565(unsigned char *dest, const unsigned char *source, int nSample, void *misc) {
    unsigned short *dst = (unsigned short *)dest;
    const unsigned char *src = source;
    int i;
    for (i = 0; i < nSample; i++) {
        *dst++ = ((src[2] & 0xF8u) << 8) | ((src[1] & 0xFCu) << 3) | ((src[0] & 0xF8u) >> 3);
        src += 3;
    }
}

void igPsx2ImageConvert::rgba_8888_To_rgb_888(unsigned char *dest, const unsigned char *source, int nSample, void *misc) {
    unsigned char *dst = dest;
    const unsigned int *src = (const unsigned int *)source;
    int i;
    for (i = 0; i < nSample; i++) {
        unsigned int pixel = *src;
        dst[0] = pixel;
        dst[1] = (pixel & 0xFF00) >> 8;
        dst[2] = (pixel & 0xFF0000) >> 16;
        dst += 3;
        src++;
    }
}

void igPsx2ImageConvert::rgba_8888_To_rgba_5551(unsigned char *dest, const unsigned char *source, int nSample, void *misc) {
    unsigned short *dst = (unsigned short *)dest;
    const unsigned int *src = (const unsigned int *)source;
    int i;
    for (i = 0; i < nSample; i++, src++) {
        unsigned int pixel = *src;
        unsigned int alpha = pixel >> 24;
        unsigned int alpha2;
        if (alpha & 0x80) {
            alpha2 = ~(alpha & 0xFF) << 1;
        } else {
            alpha2 = alpha << 1;
        }
        *dst++ = ((alpha2 & 0x80) << 8) | ((pixel & 0xF80000) >> 9) | ((pixel & 0xF800) >> 6) | ((pixel & 0xF8) >> 3);
    }
}

void igPsx2ImageConvert::rgba_8888_To_rgba_4444(unsigned char *dest, const unsigned char *source, int nSample, void *misc) {
    unsigned short *dst = (unsigned short *)dest;
    const unsigned int *src = (const unsigned int *)source;
    int i;
    for (i = 0; i < nSample; i++, src++) {
        unsigned int pixel = *src;
        unsigned int alpha = pixel >> 24;
        unsigned int alpha2;
        if (alpha & 0x80) {
            alpha2 = ~(alpha & 0xFF) << 1;
        } else {
            alpha2 = alpha << 1;
        }
        *dst++ = ((alpha2 & 0xF0) << 8) | ((pixel & 0xF00000) >> 12) | ((pixel & 0xF000) >> 8) | ((pixel & 0xF0) >> 4);
    }
}

void igPsx2ImageConvert::la_44_To_la_88(unsigned char *dest, const unsigned char *source, int nSample, void *misc) {
    unsigned short *d = (unsigned short *)dest + nSample - 1;
    const unsigned char *s = source + nSample - 1;
    int i;
    for (i = 0; i < nSample; i++) {
        unsigned int lo = *s & 0x0F;
        unsigned int hi = *s & 0xF0;
        hi |= hi >> 4;
        lo |= lo << 4;
        *d-- = (hi << 8) | lo;
        s--;
    }
}

void igPsx2ImageConvert::la_88_To_la_44(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    unsigned char *dst = dest;
    const unsigned short *src = (const unsigned short *)source;
    int i;

    for (i = 0; i < nSample; i++) {
        *dst++ = (((unsigned int)src[0] >> 8) & 0xF0) | ((src[0] & 0xF0u) >> 4);
        src++;
    }
}

void igPsx2ImageConvert::la_88_To_rgba_8888(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    unsigned int *dst = (unsigned int *)dest;
    const unsigned short *src = (const unsigned short *)source;
    int i;

    for (i = 0; i < nSample; i++) {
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
    int i;

    for (i = 0; i < nSample; i++) {
        *dst++ = (((unsigned int)src[0] >> 4) & 0xF) | (((unsigned int)src[0] >> 8) & 0xF0);
        src++;
    }
}

void igPsx2ImageConvert::la_88_To_pal_4(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    unsigned char *dst = dest;
    const unsigned short *src = (const unsigned short *)source;
    int i;

    for (i = 0; i < nSample; i += 2) {
        *dst++ = ((src[0] & 0xC0u) >> 2) | (((unsigned int)src[0] >> 8) & 0xC0u)
               | ((src[1] & 0xC0u) >> 6) | ((((unsigned int)src[1] >> 8) & 0xC0u) >> 4);
        src += 2;
    }
}

void igPsx2ImageConvert::la_44_To_pal_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    memcpy(dest, source, nSample);
}

void igPsx2ImageConvert::la_44_To_pal_4(unsigned char *dest, const unsigned char *source, int nSample, void *misc) {
    unsigned char *dst = dest;
    const unsigned char *src = source;
    int i;
    for (i = 0; i < nSample; i += 2) {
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
