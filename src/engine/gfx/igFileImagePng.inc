igObject *g_pngMemoryOwner;

void *pngAllocate(png_structp png, png_size_t size) {
    return g_pngMemoryOwner->malloc(size);
}

void pngFree(png_structp png, void *storage) {
    g_pngMemoryOwner->free(storage);
}

void pngRead(png_structp png, png_bytep data, png_size_t length) {
    ((igFile *)png_get_io_ptr(png))->fread(data, 1, length);
}

/* libpng calls these for an error, for a warning and, by setReadTransforms, for each row it has read. None of them does anything:
 * the rows stay as they are, and nobody is told of an error. */
void pngError(png_structp png, png_const_charp message) {

}

void pngWarning(png_structp png, png_const_charp message) {

}

void pngRowTransform(png_structp png_ptr, png_row_infop row_info, png_bytep data) {
    if (png_ptr == 0 || row_info == 0) {
        return;
    }
}

namespace Gap {
namespace Gfx {

void igFileImagePng::releaseDefaults()
{
    igImage::releaseDefaults();
}

/* Copies like any other image. It asks for the source's class as well and does nothing with it. */
void igFileImagePng::copy(const igImage *src, bool copyImage)
{
    igImage::copy(src, copyImage);
    src->getMeta();
}

bool igFileImagePng::cleanup(png_structp png, png_infop info, png_infop endInfo, unsigned char **rowPointers, unsigned char *pixels, bool result, bool reading)
{
    if (rowPointers != 0) {
        free(rowPointers);
    }
    if (pixels != 0) {
        free(pixels);
    }
    if (png != 0) {
        if (reading) {
            png_destroy_read_struct(&png, &info, &endInfo);
        } else {
            png_destroy_info_struct(png, &endInfo);
            png_destroy_write_struct(&png, &info);
        }
    }
    if (_file != 0) {
        _file->fclose();
        _file->release();
    }
    _file = 0;
    return result;
}

IG_GFX_TEXTURE_FORMAT igFileImagePng::estimatePixelFormat(int bitDepth, int colorType, png_color_8p significantBits, IG_GFX_TEXTURE_FORMAT *format)
{
    IG_GFX_TEXTURE_FORMAT result = IG_GFX_TEXTURE_FORMAT_INVALID;
    *format = result;
    switch (colorType) {
    case PNG_COLOR_TYPE_GRAY:
        switch (bitDepth) {
        case 1:
        case 2:
        case 4:
        case 8:
        case 16:
            *format = IG_GFX_TEXTURE_FORMAT_L_8;
            result = *format;
            break;
        }
        break;
    case PNG_COLOR_TYPE_RGB:
        switch (bitDepth) {
        case 8:
        case 16:
            *format = IG_GFX_TEXTURE_FORMAT_RGB_888_24;
            result = *format;
            if (significantBits != 0) {
                if (significantBits->red == 3 && significantBits->green == 3 && significantBits->blue == 2) {
                    result = IG_GFX_TEXTURE_FORMAT_RGB_332_8;
                } else if (significantBits->red == 5 && significantBits->green == 6 && significantBits->blue == 5) {
                    result = IG_GFX_TEXTURE_FORMAT_RGB_565_16;
                } else if (significantBits->red == 8 && significantBits->green == 8 && significantBits->blue == 8) {
                    result = IG_GFX_TEXTURE_FORMAT_RGB_888_24;
                }
            }
        }
        break;
    case PNG_COLOR_TYPE_PALETTE:
        switch (bitDepth) {
        case 8:
            *format = IG_GFX_TEXTURE_FORMAT_X_8;
            result = *format;
            break;
        case 4:
        case 2:
        case 1:
            *format = IG_GFX_TEXTURE_FORMAT_X_8;
            result = IG_GFX_TEXTURE_FORMAT_X_4;
            break;
        }
        break;
    case PNG_COLOR_TYPE_GRAY_ALPHA:
        switch (bitDepth) {
        case 8:
        case 16:
            *format = IG_GFX_TEXTURE_FORMAT_LA_88_16;
            result = *format;
            if (significantBits != 0) {
                if (significantBits->gray == 4 && significantBits->alpha == 4) {
                    result = IG_GFX_TEXTURE_FORMAT_LA_44_8;
                } else if (significantBits->gray == 8 && significantBits->alpha == 8) {
                    result = IG_GFX_TEXTURE_FORMAT_LA_88_16;
                }
            }
        }
        break;
    case PNG_COLOR_TYPE_RGB_ALPHA:
        switch (bitDepth) {
        case 8:
        case 16:
            *format = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
            result = *format;
            if (significantBits != 0) {
                if (significantBits->red == 5 && significantBits->green == 5 && significantBits->blue == 5 && significantBits->alpha == 1) {
                    result = IG_GFX_TEXTURE_FORMAT_RGBA_5551_16;
                } else if (significantBits->red == 2 && significantBits->green == 2 && significantBits->blue == 2 && significantBits->alpha == 2) {
                    result = IG_GFX_TEXTURE_FORMAT_RGBA_2222_8;
                } else if (significantBits->red == 4 && significantBits->green == 4 && significantBits->blue == 4 && significantBits->alpha == 4) {
                    result = IG_GFX_TEXTURE_FORMAT_RGBA_4444_16;
                } else if (significantBits->red == 8 && significantBits->green == 8 && significantBits->blue == 8 && significantBits->alpha == 8) {
                    result = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
                }
            }
        }
        break;
    }
    return result;
}

/* As much of the file's eight signature bytes as is looked at before libpng gets it. */
#define PNG_SIGNATURE_BYTES 4

/* Reads a PNG file through libpng: header, palette with its transparency, then the rows, which are stored bottom up.
 * Every way out frees what has been made so far (cleanup). Interlaced files are refused. */
bool igFileImagePng::load(const char *fileName)
{
    /* matching construct: the row index is declared ahead of the png structures, which gives it s4; declared at its loop
     * the saved registers from s0 on shift */
    unsigned int y;
    /* A palette image of 4 bits or fewer keeps at most 16 entries and takes the 4-bit indexed format. */
    bool smallPalette = false;
    if (_pImage != 0 && _localImage) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_pImage);
    }
    _pImage = 0;
    _file = igFile::_instantiateFromPool(getMemoryPool());
    if (!_file->fopen(fileName, "rb")) {
        return cleanup(0, 0, 0, 0, 0, false, true);
    }
    unsigned char signature[PNG_SIGNATURE_BYTES];
    _file->fread(signature, 1, PNG_SIGNATURE_BYTES);
    bool isPng = !png_sig_cmp(signature, 0, PNG_SIGNATURE_BYTES);
    if (!isPng) {
        return cleanup(0, 0, 0, 0, 0, false, true);
    }
    g_pngMemoryOwner = this;
    png_structp png = png_create_read_struct_2("1.0.8", 0, pngError, pngWarning, 0, pngAllocate, pngFree);
    if (png == 0) {
        return cleanup(0, 0, 0, 0, 0, false, true);
    }
    png_set_sig_bytes(png, PNG_SIGNATURE_BYTES);
    g_pngMemoryOwner = this;
    png_set_mem_fn(png, 0, pngAllocate, pngFree);
    png_infop info = png_create_info_struct(png);
    if (info == 0) {
        return cleanup(png, 0, 0, 0, 0, false, true);
    }
    png_infop endInfo = png_create_info_struct(png);
    if (endInfo == 0) {
        return cleanup(png, info, 0, 0, 0, false, true);
    }
    png_set_read_fn(png, _file.p, pngRead);
    png_read_info(png, info);
    png_uint_32 width;
    png_uint_32 height;
    int bitDepth;
    int colorType;
    int interlaceType;
    int compressionType;
    int filterType;
    png_get_IHDR(png, info, &width, &height, &bitDepth, &colorType, &interlaceType, &compressionType, &filterType);
    if ((colorType & PNG_COLOR_MASK_PALETTE) && bitDepth < 5) {
        smallPalette = true;
    }
    bool transformsSet = setReadTransforms(png, info);
    if (!transformsSet) {
        return cleanup(png, info, endInfo, 0, 0, transformsSet, true);
    }
    png_read_update_info(png, info);
    /* the header again: the transforms may have changed the depth and the kind of colour */
    png_uint_32 imageWidth;
    png_uint_32 imageHeight;
    int imageDepth;
    int imageColorType;
    int imageInterlaceType;
    int imageCompressionType;
    int imageFilterType;
    png_get_IHDR(png, info, &imageWidth, &imageHeight, &imageDepth, &imageColorType, &imageInterlaceType, &imageCompressionType, &imageFilterType);
    png_color_8p significantBits = 0;
    if (png_get_valid(png, info, PNG_INFO_sBIT)) {
        png_get_sBIT(png, info, &significantBits);
    }
    if (imageInterlaceType != 0) {
        return cleanup(png, info, endInfo, 0, 0, false, true);
    }
    int paletteCount = 0;
    png_colorp palette = 0;
    png_get_PLTE(png, info, &palette, &paletteCount);
    png_bytep alpha;
    int alphaCount;
    png_color_16p transparentColor;
    png_get_tRNS(png, info, &alpha, &alphaCount, &transparentColor);
    if (paletteCount > 0 && imageColorType == PNG_COLOR_TYPE_PALETTE) {
        bool hasAlpha = png_get_valid(png, info, PNG_INFO_tRNS) != 0;
        if (smallPalette && paletteCount > 16) {
            paletteCount = 16;
        }
        unsigned char *entries = (unsigned char *)mallocAligned(paletteCount * 4, IG_IMAGE_ALIGNMENT);
        for (int i = 0, offset = 0; i < paletteCount; i++, offset += 4) {
            entries[offset] = palette[i].red;
            entries[offset + 1] = palette[i].green;
            entries[offset + 2] = palette[i].blue;
            entries[offset + 3] = 0xFF;
            if (i < alphaCount && hasAlpha) {
                entries[offset + 3] = alpha[i];
            }
        }
        _pClut = igClut::_instantiateRefFromPool(getMemoryPool());
        _pClut->load(IG_GFX_TEXTURE_FORMAT_RGBA_8888_32, paletteCount, entries);
        free(entries);
    }
    IG_GFX_TEXTURE_FORMAT format;
    _pfmt = estimatePixelFormat(imageDepth, imageColorType, significantBits, &format);
    if (_pfmt == IG_GFX_TEXTURE_FORMAT_INVALID) {
        return cleanup(png, info, endInfo, 0, 0, false, true);
    }
    if (smallPalette && isIndexed(_pfmt)) {
        _pfmt = IG_GFX_TEXTURE_FORMAT_X_4;
    }
    _px = imageWidth;
    _py = imageHeight;
    int rowBytes = png_get_rowbytes(png, info);
    int imageSize;
    int bytesPerRow;
    unsigned int components;
    estimateImageSize(_pfmt, imageWidth, imageHeight, imageSize, components, bytesPerRow);
    _imageSize = imageSize;
    _pz = components;
    _bytesPerRow = bytesPerRow;
    _pImage = (unsigned char *)mallocAligned(_imageSize, IG_IMAGE_ALIGNMENT);
    _localImage = true;
    setPlatformSpecificOrder();
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;
    estimateBitDepths(_pfmt, bitsInt, bitsIdx, bitsRed, bitsGrn, bitsBlu, bitsAlpha, bitsDepth);
    igImageConvert::conversionFn *rowConvert = 0;
    _bitsInt = bitsInt;
    _bitsIdx = bitsIdx;
    _bitsRed = bitsRed;
    _bitsGrn = bitsGrn;
    _bitsBlu = bitsBlu;
    _bitsAlpha = bitsAlpha;
    _bitsDepth = bitsDepth;
    /* a packed format is read into a plain row and packed from there */
    int plainSize;
    unsigned int plainComponents;
    int plainRowBytes = rowBytes;
    unsigned char *plainRow = 0;
    if (isPacked(_pfmt) || smallPalette) {
        igSmartPointer<igImageConvert> converter = igImageConvert::_instantiateRefFromPool(getMemoryPool());
        estimateImageSize(format, imageWidth, imageHeight, plainSize, plainComponents, plainRowBytes);
        plainRow = (unsigned char *)mallocAligned(plainRowBytes, IG_IMAGE_ALIGNMENT);
        rowConvert = converter->getPackConversionFn((IG_GFX_IMAGE_ORDER)_order, _pfmt, false);
    }
    unsigned char **rows = (unsigned char **)mallocAligned(imageHeight * 4, IG_IMAGE_ALIGNMENT);
    unsigned char *row = _pImage + _imageSize - _bytesPerRow;
    for (unsigned int i = 0; i < imageHeight; i++) {
        rows[i] = row;
        row -= _bytesPerRow;
    }
    for (y = 0; y < _py; y++) {
        if (isPacked(_pfmt)) {
            png_read_row(png, plainRow, 0);
            if (imageColorType & PNG_COLOR_MASK_ALPHA) {
                scaleAlpha(plainRow, imageWidth, format);
            }
            rowConvert(rows[y], plainRow, _px, 0);
        } else {
            png_read_row(png, rows[y], 0);
            if (imageColorType & PNG_COLOR_MASK_ALPHA) {
                scaleAlpha(rows[y], imageWidth, _pfmt);
            }
        }
    }
    png_read_end(png, endInfo);
    setName(fileName);
    return cleanup(png, info, endInfo, rows, plainRow, true, true);
}

bool igFileImagePng::setReadTransforms(png_structp png, png_infop info)
{
    png_uint_32 width;
    png_uint_32 height;
    int bitDepth;
    int colorType;
    int interlaceType;
    int compressionType;
    int filterType;

    png_get_IHDR(png, info, &width, &height, &bitDepth, &colorType, &interlaceType, &compressionType, &filterType);
    png_set_strip_16(png);
    if (bitDepth < 8 && colorType == PNG_COLOR_TYPE_PALETTE) {
        png_set_packing(png);
    }
    if (bitDepth < 8) {
        if (colorType == PNG_COLOR_TYPE_GRAY) {
            png_set_gray_1_2_4_to_8(png);
        }
    }
    if (png_get_valid(png, info, PNG_INFO_tRNS) != 0 && !(colorType & PNG_COLOR_MASK_ALPHA) && !(colorType & PNG_COLOR_MASK_PALETTE)) {
        png_set_tRNS_to_alpha(png);
    }
    png_set_read_user_transform_fn(png, pngRowTransform);
    return true;
}

/* igImage::swapComponentOrder ends with this for a platform's own part of the work. The reader of PNG files has none and reports
 * success; the images that are drawn have igPsx2Image's. */
bool igFileImagePng::toggleComponentOrder()
{
    return true;
}
}
}
