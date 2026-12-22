namespace Gap {
namespace Gfx {

void igImageConvert::pal_8_To_pal_4(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    int i;

    for (i = 0; i < nSample - 1; i += 2) {
        unsigned int packed = source[0] & 0xF;
        packed |= source[1] << 4;
        *dest++ = packed;
        source += 2;
    }
    if (i < nSample)
        *dest = (*source & 0xF) << 4;
}

void igImageConvert::alpha_8_To_luminance_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    if (dest != source) {
        memmove(dest, source, nSample);
    }
}

void igImageConvert::luminance_8_To_alpha_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    if (dest != source) {
        memmove(dest, source, nSample);
    }
}

void igImageConvert::pal_4_To_pal_8(unsigned char *dest, const unsigned char *source, int nSample, void *misc)
{
    dest = dest + nSample - 1;
    source = source + ((nSample + 1) >> 1) - 1;
    int i = 0;
    if (nSample & 1) {
        *dest = ((unsigned int)*source >> 4) & 0xF;
        i++;
        source--;
        dest--;
    }
    for (; i < nSample; i += 2) {
        unsigned int packed = *source;
        dest[0] = (packed >> 4) & 0xF;
        dest[-1] = packed & 0xF;
        source--;
        dest -= 2;
    }
}

/* The format with a byte for each component that a packed format unpacks to; one that is not packed stays, and an
 * unknown packed one gives -1. */
IG_GFX_TEXTURE_FORMAT igImage::estimateUnpackedFmt2(IG_GFX_TEXTURE_FORMAT packed)
{
    int format = packed;
    switch (format) {
    default:
        switch (format) {
        case IG_GFX_TEXTURE_FORMAT_LA_44_8: return IG_GFX_TEXTURE_FORMAT_LA_88_16;
        case IG_GFX_TEXTURE_FORMAT_RGB_332_8: return IG_GFX_TEXTURE_FORMAT_RGB_888_24;
        case IG_GFX_TEXTURE_FORMAT_RGBA_2222_8: return IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
        case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
        case IG_GFX_TEXTURE_FORMAT_RGBA_5553_16: return IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
        case IG_GFX_TEXTURE_FORMAT_X_4: return IG_GFX_TEXTURE_FORMAT_X_8;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_565_16: return IG_GFX_TEXTURE_FORMAT_RGB_888_24;
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16: return IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
    case IG_GFX_TEXTURE_FORMAT_RGBA_3328_16: return IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
    }
    if (isPacked((IG_GFX_TEXTURE_FORMAT)format)) {
        format = -1;
    }
    return (IG_GFX_TEXTURE_FORMAT)format;
}

void igImageLoader::setImageData(igImage *image, void *data)
{
    image->_pImage = (unsigned char *)data;
}

void igImageLoader::estimateImageSize(igImage *image, IG_GFX_TEXTURE_FORMAT format, unsigned int width, unsigned int height, int &imageSize, unsigned int &components, int &bytesPerRow)
{
    image->estimateImageSize(format, width, height, imageSize, components, bytesPerRow);
}

/* The extension of a file's name from its last dot on, 0 without one. */
const char *igImageUtils::getExt(const char *path) {
    int length = strlen(path);

    while (length > 0) {
        length--;
        if (path[length] == '.') {
            return path + length;
        }
    }
    return 0;
}
}
}
