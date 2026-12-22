namespace Gap {
namespace Gfx {

/* The first word of an image file, and the same word read in the other byte order. */
enum {
    IMAGE_FILE_OLD = 0x1F295FF4,
    IMAGE_FILE_OLD_SWAPPED = 0xF45F291F,
    IMAGE_FILE_NEW = 0x312A57F2,
    IMAGE_FILE_NEW_SWAPPED = 0xF2572A31
};

void igImage::userRegister()
{
    igIGBResource->addAlignmentPair("ImageData", 0x10);
    ((igMemoryRefMetaField *)k_pImage)->setAlignmentType("ImageData");
}

void igImage::setName(igStringRef name)
{
    _pNameString = name;
}

void igImage::copy(const igImage *src, bool copyImage)
{
    if (src == this) {
        if (!_localImage && copyImage && _pImage != 0) {
            void *pixels = poolOf(this, kIGMemoryPoolHandleImage)->mallocAligned(_imageSize, IG_IMAGE_ALIGNMENT);
            memcpy(pixels, _pImage, _imageSize);
            _localImage = true;
            _pImage = (unsigned char *)pixels;
        }
        return;
    }
    _px = src->_px;
    _py = src->_py;
    _pz = src->_pz;
    _ps = src->_ps;
    _order = src->_order;
    _pfmt = src->_pfmt;
    _compressed = src->_compressed;
    setName(src->getName());
    _imageSize = src->_imageSize;
    _bytesPerRow = src->_bytesPerRow;
    _bitsInt = src->_bitsInt;
    _bitsRed = src->_bitsRed;
    _bitsGrn = src->_bitsGrn;
    _bitsBlu = src->_bitsBlu;
    _bitsAlpha = src->_bitsAlpha;
    _bitsIdx = src->_bitsIdx;
    _bitsDepth = src->_bitsDepth;
    freePixels();
    _pImage = 0;
    if (_pClut != 0) {
        igObject::release(_pClut.p);
        _pClut.p = 0;
    }
    if (copyImage) {
        if (src->_pImage != 0) {
            _pImage = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->mallocAligned(_imageSize, IG_IMAGE_ALIGNMENT);
            _localImage = true;
            memcpy(_pImage, src->_pImage, _imageSize);
        }
        if (src->_pClut != 0) {
            _pClut = igClut::_instantiateRefFromPool(getMemoryPool());
            _pClut->copy(src->_pClut, true);
        }
    }
}

/* Makes this image a copy of the width x height rectangle at (offX, offY) of `src`. Where a pixel has no whole bytes
 * the image is unpacked first and the piece packed again. An indexed image keeps its palette. */
void igImage::copySubImage(const igImage *src, int offX, int offY, int width, int height)
{
    igSmartPointer<igImage> converted;
    igSmartPointer<igImageConvert> spare(igImageConvert::_instantiateRefFromPool(getMemoryPool()));
    int imageSize;
    int bytesPerRow;
    unsigned int components;
    const igImage *source;
    char *dstRow;
    const char *srcRow;

    if (src->getTotalBitsPerPixel() & 7) {
        converted = igImage::_instantiateRefFromPool(getMemoryPool());
        igImage *created = converted.p;
        if (created->convert(estimateUnpackedFmt2(src->_pfmt), src) == false) {
            return;
        }
        copy(converted.p, false);
    } else {
        copy(src, false);
    }
    source = src;
    if (converted.p != 0) {
        source = converted.p;
    }
    _px = width;
    _py = height;
    estimateImageSize(_pfmt, _px, _py, imageSize, components, bytesPerRow);
    _imageSize = imageSize;
    _pz = components;
    _bytesPerRow = bytesPerRow;
    _pImage = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->mallocAligned(_imageSize, IG_IMAGE_ALIGNMENT);
    _localImage = true;
    int row = 0;
    dstRow = (char *)_pImage;
    srcRow = (const char *)source->_pImage + offY * source->_bytesPerRow + offX * (source->getTotalBitsPerPixel() >> 3);
    while (row < height) {
        memcpy(dstRow, srcRow, _bytesPerRow);
        row++;
        srcRow += source->_bytesPerRow;
        dstRow += _bytesPerRow;
    }
    if (src->_pClut != 0) {
        _pClut = igClut::_instantiateRefFromPool(getMemoryPool());
        _pClut->copy(src->_pClut, true);
    }
    if (src->getTotalBitsPerPixel() & 7) {
        convert(src->_pfmt, this);
    }
}

/* The row or column of a source `sourceSize` large that row or column `index` of a scaled image is taken from. */
static int scaleCoordinate(int index, int sourceSize, float scale) {
    int sourceIndex = (int)(0.5f + (float)index * scale);
    if (sourceIndex >= sourceSize) {
        sourceIndex = sourceSize - 1;
    }
    return sourceIndex;
}

void igImage::setClut(igClut *clut)
{
    _pClut = clut;
}

void igImage::scale(int width, int height, igImage *source)
{
    igSmartPointer<igImageConvert> convert = igImageConvert::_instantiateRefFromPool(getMemoryPool());
    if (source == 0) {
        source = this;
    } else {
        copy(source, false);
    }
    unsigned char *sourceRow;
    int sourceBytesPerRow;
    int pixelSize;
    unsigned char *sourcePixels;
    igImageConvert::conversionFn *toPlain;
    igImageConvert::conversionFn *fromPlain;
    int plainSize;
    unsigned int plainComponents;
    int plainRow;
    int scaledRow;
    int scaledSize;
    int newSize;
    int newRow;
    unsigned int newComponents;
    int y;
    IG_GFX_TEXTURE_FORMAT format = source->_pfmt;
    sourceRow = 0;
    toPlain = 0;
    sourceBytesPerRow = source->_bytesPerRow;
    fromPlain = 0;
    int sourceWidth = source->_px;
    int sourceHeight = source->_py;
    pixelSize = source->_pz;
    int order = source->_order;
    sourcePixels = source->_pImage;
    plainSize = source->_imageSize;
    plainComponents = pixelSize;
    plainRow = sourceBytesPerRow;
    unsigned char *destRow = 0;
    if (isPacked(source->_pfmt)) {
        IG_GFX_TEXTURE_FORMAT plainFormat = estimateUnpackedFmt2(format);
        estimateImageSize(plainFormat, sourceWidth, sourceHeight, plainSize, plainComponents, plainRow);
        sourceRow = (unsigned char *)poolOf(this, kIGMemoryPoolHandleTemporary)->mallocAligned(plainRow, IG_IMAGE_ALIGNMENT);
        toPlain = convert->getPackConversionFn((IG_GFX_IMAGE_ORDER)order, format, true);
        fromPlain = convert->getPackConversionFn((IG_GFX_IMAGE_ORDER)order, format, false);
        estimateImageSize(plainFormat, width, height, scaledSize, plainComponents, scaledRow);
        destRow = (unsigned char *)poolOf(this, kIGMemoryPoolHandleTemporary)->mallocAligned(scaledRow, IG_IMAGE_ALIGNMENT);
    }
    float xScale = (float)(unsigned int)sourceWidth / (float)width;
    float yScale = (float)(unsigned int)sourceHeight / (float)height;
    _px = width;
    _py = height;
    estimateImageSize(format, _px, _py, newSize, newComponents, newRow);
    _imageSize = newSize;
    _pz = newComponents;
    _bytesPerRow = newRow;
    unsigned char *pixels = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->mallocAligned(_imageSize, IG_IMAGE_ALIGNMENT);
    unsigned char *row = pixels;
    for (y = 0; y < height; y++) {
        int sourceY = scaleCoordinate(y, sourceHeight, yScale);
        /* Without a conversion the rows are read and written in place, through the same two pointers. */
        if (toPlain != 0) {
            toPlain(sourceRow, sourcePixels + sourceY * sourceBytesPerRow, sourceWidth, 0);
        } else {
            destRow = row;
            sourceRow = sourcePixels + sourceY * sourceBytesPerRow;
        }
        for (int x = 0; x < width; x++) {
            int sourceX = scaleCoordinate(x, sourceWidth, xScale);
            memcpy(destRow + x * pixelSize, sourceRow + sourceX * pixelSize, pixelSize);
        }
        if (fromPlain != 0) {
            fromPlain(row, destRow, width, 0);
        }
        row += _bytesPerRow;
    }
    if (isPacked(source->_pfmt)) {
        poolOf(this, kIGMemoryPoolHandleTemporary)->free(destRow);
        poolOf(this, kIGMemoryPoolHandleTemporary)->free(sourceRow);
    }
    freePixels();
    _pImage = pixels;
    _localImage = true;
    if (isIndexed(source->_pfmt) && source != this && source->_pClut != 0) {
        igSmartPointer<igClut> clut = igClut::_instantiateRefFromPool(getMemoryPool());
        clut->copy(source->_pClut, true);
        setClut(clut.p);
    }
}

/* What a 4-bit index reaches of a palette. */
#define COLORS_OF_4_BITS 16

/* Whether there is a function that converts this image's rows to `format`. A 4-bit index reaches only 16 palette
 * entries, so an image with a longer palette, or with none, does not become one. */
bool igImage::canConvert(IG_GFX_TEXTURE_FORMAT format, igSmartPointer<igImageConvert> convert) const
{
    bool possible = false;
    if (format == _pfmt) {
        return true;
    }
    if (convert->getConversionFn((IG_GFX_IMAGE_ORDER)_order, _pfmt, format, _px, _py) != 0) {
        possible = true;
        if (_pfmt == IG_GFX_TEXTURE_FORMAT_X_8 && format == IG_GFX_TEXTURE_FORMAT_X_4) {
            if (_pClut == 0) {
                possible = false;
            } else if (COLORS_OF_4_BITS < _pClut->getNumEntries()) {
                possible = false;
            }
        }
    }
    return possible;
}

/* Makes this image `source` (itself without one) in another format: by the platform's own way if it has one, else row
 * by row with the function igImageConvert has for the pair. Returns false, and changes nothing, if there is none. */
bool igImage::convert(IG_GFX_TEXTURE_FORMAT format, const igImage *source)
{
    igSmartPointer<igImageConvert> convert = igImageConvert::_instantiateRefFromPool(getMemoryPool());
    igClut *clut;
    if (source == 0) {
        source = this;
    }
    int sourceFormat = source->_pfmt;
    if (sourceFormat == format) {
        copy(source, true);
        return true;
    }
    /* nothing reads the two names */
    igMetaEnum *formatEnum = IG_GFX_TEXTURE_FORMAT_GetMetaEnum();
    igStringRef fromName = formatEnum->getEnumName(source->_pfmt);
    igStringRef toName = formatEnum->getEnumName(format);
    if (!source->canConvert(format, convert)) {
        return false;
    }
    bool done = platformConvert(format, source);
    if (done) {
        return done;
    }
    igImageConvert::conversionFn *rowConvert = convert->getConversionFn(source->getComponentOrder(), source->getPixelFormat(), format, _px, _py);
    if (source != this) {
        freePixels();
        _pImage = 0;
        clut = _pClut.p;
        if (clut != 0) {
            igObject::release(clut);
            _pClut.p = 0;
        }
    }
    int sourceBytesPerRow = source->_bytesPerRow;
    _px = source->_px;
    _py = source->_py;
    _order = source->_order;
    _pfmt = format;
    int size;
    int bytesPerRow;
    unsigned int components;
    estimateImageSize(format, _px, _py, size, components, bytesPerRow);
    _imageSize = size;
    _pz = components;
    _bytesPerRow = bytesPerRow;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;
    estimateBitDepths(format, bitsInt, bitsIdx, bitsRed, bitsGrn, bitsBlu, bitsAlpha, bitsDepth);
    /* the palette is kept only from one indexed format to another */
    clut = 0;
    _bitsInt = bitsInt;
    _bitsIdx = bitsIdx;
    _bitsRed = bitsRed;
    _bitsGrn = bitsGrn;
    _bitsBlu = bitsBlu;
    _bitsAlpha = bitsAlpha;
    _bitsDepth = bitsDepth;
    unsigned char *pixels = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->mallocAligned(_imageSize, IG_IMAGE_ALIGNMENT);
    if (source == this) {
        if (isIndexed(source->_pfmt) && isIndexed(format)) {
            clut = _pClut.p;
        }
    } else if (isIndexed(source->_pfmt) && isIndexed(format) && source->_pClut != 0) {
        clut = igClut::_instantiateFromPool(poolOf(this, kIGMemoryPoolHandleClut));
        clut->copy(source->_pClut, true);
    }
    void *sourceClut = source->_pClut.p;
    /* from or to a format of compressed blocks, the image goes in one call, with its width and height in one word */
    if ((unsigned int)(format - IG_GFX_TEXTURE_FORMAT_RGB_DXT1) <= IG_GFX_TEXTURE_FORMAT_RGBA_DXT5 - IG_GFX_TEXTURE_FORMAT_RGB_DXT1 ||
        format == IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE || sourceFormat == IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE ||
        (unsigned int)(sourceFormat - IG_GFX_TEXTURE_FORMAT_RGB_DXT1) <= IG_GFX_TEXTURE_FORMAT_RGBA_DXT3 - IG_GFX_TEXTURE_FORMAT_RGB_DXT1 ||
        sourceFormat == IG_GFX_TEXTURE_FORMAT_RGBA_DXT5) {
        rowConvert(pixels, source->_pImage, (unsigned short)_px | ((unsigned short)_py << 16), sourceClut);
        _compressed = true;
    } else {
        unsigned int y;
        unsigned char *to = pixels;
        const unsigned char *from = source->_pImage;
        for (y = 0; y < _py; y++) {
            rowConvert(to, from, _px, sourceClut);
            to += _bytesPerRow;
            from += sourceBytesPerRow;
        }
    }
    freePixels();
    _pImage = pixels;
    _localImage = true;
    /* the GameCube's formats store the pixels in tiles */
    if (format == IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE ||
        (unsigned int)(format - IG_GFX_TEXTURE_FORMAT_TILED_RGBA_5553_16_GAMECUBE) <=
            IG_GFX_TEXTURE_FORMAT_TILED_LA_44_8_GAMECUBE - IG_GFX_TEXTURE_FORMAT_TILED_RGBA_5553_16_GAMECUBE ||
        format == IG_GFX_TEXTURE_FORMAT_TILED_RGBA_8888_32_GAMECUBE) {
        int postSize;
        int postBytesPerRow;
        unsigned int postComponents;
        estimateImageSize(format, _px, _py, postSize, postComponents, postBytesPerRow);
        unsigned char *post = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->mallocAligned(postSize, IG_IMAGE_ALIGNMENT);
        makeTiledFormat(this, post);
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_pImage);
        _pImage = post;
    }
    /* takes the new palette over: it was made with one reference, and the second release gives that one back */
    if (_pClut.p != clut) {
        igObject::ref(clut);
        igObject::release(_pClut.p);
        _pClut.p = clut;
        igObject::release(_pClut.p);
    }
    autoSetUnfilledParameters();
    return true;
}

bool igImage::platformConvert(IG_GFX_TEXTURE_FORMAT format, const igImage *img)
{
    return false;
}

void igImage::setPixelFormat(IG_GFX_TEXTURE_FORMAT pixelFormat)
{
    int imageSize;
    int bytesPerRow;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;

    _pfmt = pixelFormat;
    if (!isUninterpreted(_pfmt)) {
        unsigned int components;
        estimateBitDepths(_pfmt, bitsInt, bitsIdx, bitsRed, bitsGrn, bitsBlu, bitsAlpha, bitsDepth);
        _bitsInt = bitsInt;
        _bitsIdx = bitsIdx;
        _bitsRed = bitsRed;
        _bitsGrn = bitsGrn;
        _bitsBlu = bitsBlu;
        _bitsAlpha = bitsAlpha;
        _bitsDepth = bitsDepth;
        estimateImageSize(_pfmt, _px, _py, imageSize, components, bytesPerRow);
        _pz = components;
    }
}

void igImage::reduce(igImage *img)
{
    if (img == 0) {
        img = this;
    }
    if (isIndexed(img->_pfmt)) {
        reduceAux(img, 1);
        return;
    }
    reduceAux(img, 0);
}

/* Halves `img`, or this image, into this image: the next mip level. Two texels, or a square of four, are averaged; with
 * reduceType 1, for the indexed formats, the first of them is taken. Packed formats go through their plain form a row
 * at a time. */
void igImage::reduceAux(igImage *img, int reduceType)
{
    igSmartPointer<igImageConvert> convert = igImageConvert::_instantiateRefFromPool(getMemoryPool());
    unsigned int y;
    unsigned char *nextRow;
    unsigned char *out;
    igImageConvert::conversionFn *toPlain;
    unsigned char *pixels;
    unsigned int x;
    unsigned int i;
    unsigned int offset;
    unsigned char *first;
    unsigned char *second;

    toPlain = 0;
    igImageConvert::conversionFn *fromPlain = 0;
    unsigned char *sourceRow = 0;
    nextRow = 0;
    unsigned char *destRow = 0;
    if (img == 0) {
        img = this;
    }
    if (img != this) {
        copy(img, false);
        pixels = 0;
    } else {
        pixels = _pImage;
    }
    unsigned char *sourcePixels = img->_pImage;
    unsigned int width = img->_px;
    unsigned int height = img->_py;
    unsigned int pixelSize = img->_pz;
    int order = img->_order;
    int sourceBytesPerRow = img->_bytesPerRow;
    IG_GFX_TEXTURE_FORMAT format = img->_pfmt;
    int plainSize = img->_imageSize;
    unsigned int plainComponents = pixelSize;
    int plainRow = sourceBytesPerRow;
    int reducedRow;
    if (isPacked(img->_pfmt)) {
        int reducedSize;
        IG_GFX_TEXTURE_FORMAT plainFormat = estimateUnpackedFmt2(format);
        estimateImageSize(plainFormat, width, height, plainSize, plainComponents, plainRow);
        sourceRow = (unsigned char *)poolOf(this, kIGMemoryPoolHandleTemporary)->mallocAligned(plainRow, IG_IMAGE_ALIGNMENT);
        nextRow = (unsigned char *)poolOf(this, kIGMemoryPoolHandleTemporary)->mallocAligned(plainRow, IG_IMAGE_ALIGNMENT);
        toPlain = convert->getPackConversionFn((IG_GFX_IMAGE_ORDER)order, format, true);
        fromPlain = convert->getPackConversionFn((IG_GFX_IMAGE_ORDER)order, format, false);
        estimateImageSize(plainFormat, width, height >> 1, reducedSize, plainComponents, reducedRow);
        destRow = (unsigned char *)poolOf(this, kIGMemoryPoolHandleTemporary)->mallocAligned(reducedRow, IG_IMAGE_ALIGNMENT);
    }
    if (width == 1 && height == 1) {
        if (img != this) {
            pixels = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->mallocAligned(sourceBytesPerRow, IG_IMAGE_ALIGNMENT);
            _localImage = true;
            memcpy(pixels, img->_pImage, sourceBytesPerRow);
        }
    } else if (width == 1 && height > 1) {
        int newSize;
        int newRow;
        unsigned int newComponents;
        _px = 1;
        _py = height >> 1;
        estimateImageSize(format, _px, _py, newSize, newComponents, newRow);
        _imageSize = newSize;
        _pz = newComponents;
        _bytesPerRow = newRow;
        if (img != this) {
            pixels = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->mallocAligned(_imageSize, IG_IMAGE_ALIGNMENT);
            _localImage = true;
        }
        out = pixels;
        for (y = 0; y < height - 1; y += 2, sourcePixels += sourceBytesPerRow * 2, out += _bytesPerRow) {
            if (toPlain != 0) {
                toPlain(sourceRow, sourcePixels, width, 0);
                toPlain(nextRow, sourcePixels + sourceBytesPerRow, width, 0);
            } else {
                sourceRow = sourcePixels;
                destRow = out;
                nextRow = sourcePixels + sourceBytesPerRow;
            }
            first = sourceRow;
            second = nextRow;
            for (i = 0; i < pixelSize; i++) {
                if (reduceType == 0) {
                    destRow[i] = (unsigned int)(first[i] + second[i]) >> 1;
                } else {
                    destRow[i] = first[i];
                }
            }
            if (fromPlain != 0) {
                fromPlain(out, destRow, width, 0);
            }
        }
    } else if (width > 1 && height == 1) {
        int newSize;
        int newRow;
        unsigned int newComponents;
        _px = width >> 1;
        _py = height;
        estimateImageSize(format, _px, _py, newSize, newComponents, newRow);
        _imageSize = newSize;
        _pz = newComponents;
        _bytesPerRow = newRow;
        if (img != this) {
            pixels = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->mallocAligned(_imageSize, IG_IMAGE_ALIGNMENT);
            _localImage = true;
        }
        if (toPlain != 0) {
            toPlain(sourceRow, sourcePixels, width, 0);
        } else {
            sourceRow = sourcePixels;
            destRow = pixels;
        }
        offset = 0;
        for (x = 0; x < width - 1; x += 2) {
            first = sourceRow + x * pixelSize;
            second = sourceRow + (x + 1) * pixelSize;
            for (i = 0; i < pixelSize; i++) {
                if (reduceType == 0) {
                    destRow[offset + i] = (unsigned int)(first[i] + second[i]) >> 1;
                } else {
                    destRow[offset + i] = first[i];
                }
            }
            offset += pixelSize;
        }
        if (fromPlain != 0) {
            fromPlain(pixels, destRow, width >> 1, 0);
        }
    } else {
        int newSize;
        int newRow;
        unsigned int newComponents;
        _px = width >> 1;
        _py = height >> 1;
        estimateImageSize(format, _px, _py, newSize, newComponents, newRow);
        _imageSize = newSize;
        _pz = newComponents;
        _bytesPerRow = newRow;
        if (img != this) {
            pixels = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->mallocAligned(_imageSize, IG_IMAGE_ALIGNMENT);
            _localImage = true;
        }
        out = pixels;
        for (y = 0; y < height - 1; y += 2, sourcePixels += sourceBytesPerRow * 2, out += _bytesPerRow) {
            if (toPlain != 0) {
                toPlain(sourceRow, sourcePixels, width, 0);
                toPlain(nextRow, sourcePixels + sourceBytesPerRow, width, 0);
            } else {
                sourceRow = sourcePixels;
                destRow = out;
                nextRow = sourcePixels + sourceBytesPerRow;
            }
            offset = 0;
            for (x = 0; x < width - 1; x += 2) {
                first = sourceRow + x * pixelSize;
                second = sourceRow + (x + 1) * pixelSize;
                unsigned char *belowSecond = nextRow + (x + 1) * pixelSize;
                unsigned char *belowFirst = nextRow + x * pixelSize;
                for (i = 0; i < pixelSize; i++) {
                    if (reduceType == 0) {
                        destRow[offset + i] = (unsigned int)(first[i] + second[i] + belowSecond[i] + belowFirst[i]) >> 2;
                    } else {
                        destRow[offset + i] = first[i];
                    }
                }
                offset += pixelSize;
            }
            if (fromPlain != 0) {
                fromPlain(out, destRow, width >> 1, 0);
            }
        }
    }
    _pImage = pixels;
    if (isPacked(img->_pfmt)) {
        poolOf(this, kIGMemoryPoolHandleTemporary)->free(sourceRow);
        poolOf(this, kIGMemoryPoolHandleTemporary)->free(destRow);
        poolOf(this, kIGMemoryPoolHandleTemporary)->free(nextRow);
    }
}

void igImage::setData(void *data, int size)
{
    freePixels();
    _pImage = (unsigned char *)data;
    _localImage = false;
    autoSetUnfilledParameters();
    _imageSize = size;
}

void igImage::setPlatformSpecificOrder()
{
    _order = IG_GFX_IMAGE_ORDER_PSX2;
}

void igImage::autoSetUnfilledParameters()
{
    unsigned int components;
    int imageSize;
    int bytesPerRow;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;

    if (!isUninterpreted(_pfmt)) {
        unsigned int bitsDepth;
        if (_pfmt < IG_GFX_TEXTURE_FORMAT_L_8) {
            unsigned int numComponents = _pz;
            if (numComponents != 0 && numComponents < 5U) {
                _pfmt = guessPixelFormatFromNumComponents(numComponents);
            }
        }
        switch (_pfmt) {
        case IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE:
        case IG_GFX_TEXTURE_FORMAT_RGB_DXT1:
        case IG_GFX_TEXTURE_FORMAT_RGBA_DXT1:
        case IG_GFX_TEXTURE_FORMAT_RGBA_DXT3:
        case IG_GFX_TEXTURE_FORMAT_RGBA_DXT5:
            _compressed = true;
            break;
        }
        IG_GFX_TEXTURE_FORMAT format = _pfmt;
        estimateImageSize(format, _px, _py, imageSize, components, bytesPerRow);
        _imageSize = imageSize;
        _bytesPerRow = bytesPerRow;
        estimateBitDepths(format, bitsInt, bitsIdx, bitsRed, bitsGrn, bitsBlu, bitsAlpha, bitsDepth);
        _bitsInt = bitsInt;
        _bitsIdx = bitsIdx;
        _bitsRed = bitsRed;
        _bitsGrn = bitsGrn;
        _bitsBlu = bitsBlu;
        _bitsAlpha = bitsAlpha;
        _bitsDepth = bitsDepth;
        _pz = components;
    }
}

void igImage::allocateImageMemory()
{
    if (_pImage != 0 && _localImage) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_pImage);
        _pImage = 0;
    }
    autoSetUnfilledParameters();
    _pImage = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->mallocAligned(_imageSize, IG_IMAGE_ALIGNMENT);
    _localImage = true;
}

void igImage::setPixel(int x, int y, const void *src)
{
    int bpp = getTotalBitsPerPixel() >> 3;
    memcpy(_pImage + (y * _bytesPerRow + bpp * x), src, bpp);
}

bool igImage::swapComponentOrder()
{
    bool result = true;
    igSmartPointer<igImageConvert> convert = igImageConvert::_instantiateRefFromPool(getMemoryPool());
    switch (_pfmt) {
    case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
        convert->swapRGBA8888(_pImage, _px * _py, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_888_24: {
        unsigned char *row = _pImage;
        int rows = _py;
        while (rows != 0) {
            convert->swapRGB888(row, _px, &_order);
            rows--;
            row += _bytesPerRow;
        }
        break;
    }
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
        convert->swapRGBA5551(_pImage, (_bytesPerRow >> 1) * _py, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
        convert->swapRGBA4444(_pImage, (_bytesPerRow >> 1) * _py, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_332_8:
        convert->swapRGB332(_pImage, _imageSize, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_3328_16:
        convert->swapRGBA3328(_pImage, (_bytesPerRow >> 1) * _py, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_565_16:
        convert->swapRGB565(_pImage, (_bytesPerRow >> 1) * _py, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
        convert->swapLA88(_pImage, (_bytesPerRow >> 1) * _py, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_2222_8:
        convert->swapRGBA2222(_pImage, _imageSize, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
        convert->swapLA44(_pImage, _imageSize, &_order);
        break;
    case IG_GFX_TEXTURE_FORMAT_L_8:
    case IG_GFX_TEXTURE_FORMAT_A_8:
    case IG_GFX_TEXTURE_FORMAT_X_8:
    case IG_GFX_TEXTURE_FORMAT_X_4:
    case IG_GFX_TEXTURE_FORMAT_DDS:
    case IG_GFX_TEXTURE_FORMAT_RGB_DXT1:
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT1:
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT3:
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT5:
        break;
    case IG_GFX_TEXTURE_FORMAT_TILED_RGB_565_16_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_TILED_RGBA_5553_16_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_RGBA_5553_16:
    case IG_GFX_TEXTURE_FORMAT_TILED_L_8_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_TILED_LA_88_16_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_TILED_LA_44_8_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_TILED_RGBA_8888_32_GAMECUBE:
        setPlatformSpecificOrder();
        return true;
    default:
        result = false;
        break;
    }
    if (result) {
        result = toggleComponentOrder();
    }
    return result;
}

bool igImage::oldLoad(igFile *file)
{
    int imageSize;
    unsigned int components;
    int bytesPerRow;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;

    file->fread(&_imageSize, 4, 1);
    file->fread(&_pz, 4, 1);
    file->fread(&_px, 4, 1);
    file->fread(&_py, 4, 1);
    _ps = 1;
    _pImage = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->mallocAligned(_imageSize, IG_IMAGE_ALIGNMENT);
    _localImage = true;
    file->fread(_pImage, 1, _imageSize);
    file->fclose();
    switch (_pz) {
    case 1:
        _pfmt = IG_GFX_TEXTURE_FORMAT_L_8;
        break;
    case 2:
        _pfmt = IG_GFX_TEXTURE_FORMAT_LA_88_16;
        break;
    case 3:
        _pfmt = IG_GFX_TEXTURE_FORMAT_RGB_888_24;
        break;
    case 4:
        _pfmt = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
        break;
    default:
        _pfmt = IG_GFX_TEXTURE_FORMAT_RGB_888_24;
        _pz = 3;
        break;
    }
    IG_GFX_TEXTURE_FORMAT format = _pfmt;
    estimateImageSize(format, _px, _py, imageSize, components, bytesPerRow);
    _bytesPerRow = bytesPerRow;
    estimateBitDepths(format, bitsInt, bitsIdx, bitsRed, bitsGrn, bitsBlu, bitsAlpha, bitsDepth);
    _bitsInt = bitsInt;
    _bitsIdx = bitsIdx;
    _bitsRed = bitsRed;
    _bitsGrn = bitsGrn;
    _bitsBlu = bitsBlu;
    _bitsAlpha = bitsAlpha;
    _bitsDepth = bitsDepth;
    _order = IG_GFX_IMAGE_ORDER_DEFAULT;
    return true;
}

bool igImage::newLoad(igFile *file)
{
    unsigned int unused;
    unsigned int bitDepths;
    int imageSize;
    unsigned int components;
    int bytesPerRow;
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;
    unsigned int bitsDepth;

    if (platformLoad(file) == false) {
        file->fread(&_imageSize, 4, 1);
        file->fread(&_px, 4, 1);
        file->fread(&_py, 4, 1);
        file->fread(&_pz, 4, 1);
        file->fread(&_ps, 4, 1);
        file->fread(&bitDepths, 4, 1);
        _bitsRed = (bitDepths >> 24) & 0xFF;
        _bitsGrn = (bitDepths >> 16) & 0xFF;
        _bitsBlu = (bitDepths >> 8) & 0xFF;
        _bitsAlpha = (unsigned char)bitDepths;
        _bitsDepth = 0;
        _bitsIdx = 0;
        _bitsInt = 0;
        file->fread(&unused, 4, 1);
        file->fread(&unused, 4, 1);
        _pImage = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->mallocAligned(_imageSize, IG_IMAGE_ALIGNMENT);
        _localImage = true;
        file->fread(_pImage, 1, _imageSize);
        file->fclose();
        _pfmt = guessPixelFormatFromNumComponents(_pz);
    }
    IG_GFX_TEXTURE_FORMAT format = _pfmt;
    estimateImageSize(format, _px, _py, imageSize, components, bytesPerRow);
    _bytesPerRow = bytesPerRow;
    estimateBitDepths(format, bitsInt, bitsIdx, bitsRed, bitsGrn, bitsBlu, bitsAlpha, bitsDepth);
    _bitsInt = bitsInt;
    _bitsIdx = bitsIdx;
    _bitsRed = bitsRed;
    _bitsGrn = bitsGrn;
    _bitsBlu = bitsBlu;
    _bitsAlpha = bitsAlpha;
    _bitsDepth = bitsDepth;
    _order = IG_GFX_IMAGE_ORDER_DEFAULT;
    return true;
}

/* Slot 40, a constant-false platform hook (see platformConvert). */
bool igImage::platformLoad(igFile *file)
{
    return false;
}

bool igImage::load(const char *fileName)
{
    unsigned int bitsInt;
    unsigned int bitsIdx;
    unsigned int bitsRed;
    unsigned int bitsGrn;
    unsigned int bitsBlu;
    unsigned int bitsAlpha;

    freePixels();
    _pImage = 0;
    _bitsInt = 0;
    _bitsIdx = 0;
    _bitsRed = 0;
    _bitsGrn = 0;
    _bitsBlu = 0;
    _bitsAlpha = 0;
    _bitsDepth = 0;
    setName(fileName);
    if (platformLoad(fileName) == true) {
        if (_pfmt < IG_GFX_TEXTURE_FORMAT_L_8) {
            unsigned int bitsDepth;
            _pfmt = guessPixelFormatFromNumComponents(_pz);
            estimateBitDepths(_pfmt, bitsInt, bitsIdx, bitsRed, bitsGrn, bitsBlu, bitsAlpha, bitsDepth);
            _bitsInt = bitsInt;
            _bitsIdx = bitsIdx;
            _bitsRed = bitsRed;
            _bitsGrn = bitsGrn;
            _bitsBlu = bitsBlu;
            _bitsAlpha = bitsAlpha;
            _bitsDepth = bitsDepth;
        }
        return true;
    }
    igSmartPointer<igFile> file = igFile::_instantiateRefFromPool(getMemoryPool());
    int signature;
    if (file->fopen(fileName, "rb") == 0) {
        return false;
    }
    file->fread(&signature, 4, 1);
    switch (signature) {
    case IMAGE_FILE_OLD:
    case IMAGE_FILE_OLD_SWAPPED:
        return oldLoad(file);
    case IMAGE_FILE_NEW:
    case IMAGE_FILE_NEW_SWAPPED:
        return newLoad(file);
    default:
        file->fclose();
        return false;
    }
}

/* Slot 39, a constant-false platform hook (see platformConvert). */
bool igImage::platformLoad(const char *fileName)
{
    return false;
}

/* Slot 41, a constant-false platform hook (see platformConvert). */
bool igImage::platformSave(igFile *file)
{
    return false;
}

void igImage::releaseDefaults()
{
    if (_pName != 0) {
        free(_pName);
    }
    if (_pImage != 0 && _localImage) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_pImage);
        _pImage = 0;
    }
}

/* The size in bytes of a w x h image in format `pfmt`. `components` receives those of a pixel and `pitch` the
 * bytes of a row of pixels, in the compressed formats of a row of blocks: 8 or 16 bytes for 4 x 4 pixels. The
 * GameCube's formats store tiles of 32 bytes, 64 with 8 and 32 bits of depth; there `pitch` is one row of pixels
 * across the tiles. An image smaller than a block or a tile takes one. Returns the size too; -1 for the
 * format that is not interpreted, and for one it does not know what `imageSize` was before. */
int igImage::estimateImageSize(IG_GFX_TEXTURE_FORMAT pfmt, unsigned int w, unsigned int h, int &imageSize, unsigned int &components, int &pitch)
{
    if (pfmt == IG_GFX_TEXTURE_FORMAT_UNINTERPRETED) {
        return -1;
    }
    switch (pfmt) {
    case IG_GFX_TEXTURE_FORMAT_L_8:
        components = 1;
        pitch = w;
        break;
    case IG_GFX_TEXTURE_FORMAT_A_8:
        components = 1;
        pitch = w;
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
        components = 2;
        pitch = w;
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
        components = 2;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_332_8:
        components = 3;
        pitch = w;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_888_24:
        components = 3;
        pitch = w * 3;
        break;
    case IG_GFX_TEXTURE_FORMAT_Z_8:
        components = 1;
        pitch = w;
        break;
    case IG_GFX_TEXTURE_FORMAT_Z_16:
        components = 2;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_Z_24:
        components = 3;
        pitch = w * 3;
        break;
    case IG_GFX_TEXTURE_FORMAT_Z_32:
        components = 4;
        pitch = w * 4;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_2222_8:
        components = 4;
        pitch = w;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
    case IG_GFX_TEXTURE_FORMAT_TILED_RGBA_8888_32_GAMECUBE:
        components = 4;
        pitch = w * 4;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
        components = 4;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_565_16:
        components = 3;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
        components = 4;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_3328_16:
        components = 4;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_X_8:
        components = 1;
        pitch = w;
        break;
    case IG_GFX_TEXTURE_FORMAT_X_4:
        components = 1;
        pitch = (w + 1) >> 1;
        break;
    case IG_GFX_TEXTURE_FORMAT_XA_88_16:
        components = 2;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_5553_16:
    case IG_GFX_TEXTURE_FORMAT_TILED_RGBA_5553_16_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 2;
        components = 4;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 5;
        pitch = blocksWide * 8;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_LA_88_16_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 2;
        components = 2;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 5;
        pitch = blocksWide * 8;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_L_8_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 3;
        components = 1;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 5;
        pitch = blocksWide * 4;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_LA_44_8_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 3;
        components = 2;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 5;
        pitch = blocksWide * 4;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_RGB_565_16_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 2;
        components = 3;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 5;
        pitch = blocksWide * 8;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_Z_8_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 3;
        components = 1;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 6;
        pitch = blocksWide * 4;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_Z_16_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 2;
        components = 1;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 5;
        pitch = blocksWide * 8;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_Z_32_GAMECUBE:
    {
        int blocksWide = w >> 2;
        int blocksHigh = h >> 2;
        components = 1;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = (blocksWide * blocksHigh) << 6;
        pitch = blocksWide * 16;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE:
    case IG_GFX_TEXTURE_FORMAT_RGB_DXT1:
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT1:
    {
        int blocksWide = w >> 2;
        components = 4;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        int blocksHigh = h >> 2;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = blocksWide * blocksHigh * 8;
        pitch = blocksWide * 8;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT3:
    case IG_GFX_TEXTURE_FORMAT_RGBA_DXT5:
    {
        int blocksWide = w >> 2;
        components = 4;
        blocksWide = blocksWide > 1 ? blocksWide : 1;
        int blocksHigh = h >> 2;
        blocksHigh = blocksHigh > 1 ? blocksHigh : 1;
        imageSize = blocksWide * blocksHigh * 16;
        pitch = blocksWide * 16;
        return imageSize;
    }
    case IG_GFX_TEXTURE_FORMAT_V8U8_DX:
        components = 2;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_V16U16_DX:
        components = 2;
        pitch = w * 4;
        break;
    case IG_GFX_TEXTURE_FORMAT_L6V5U5_DX:
        components = 3;
        pitch = w * 2;
        break;
    case IG_GFX_TEXTURE_FORMAT_Q8W8V8U8_DX:
        components = 4;
        pitch = w * 4;
        break;
    case IG_GFX_TEXTURE_FORMAT_X8L8V8U8_DX:
        components = 4;
        pitch = w * 4;
        break;
    default:
        return imageSize;
    }
    correctBytesPerRow(pitch);
    imageSize = h * pitch;
    return imageSize;
}

void igImage::estimateBitDepths(IG_GFX_TEXTURE_FORMAT pfmt, unsigned int &bI, unsigned int &bIdx, unsigned int &bR, unsigned int &bG, unsigned int &bB, unsigned int &bA, unsigned int &bD)
{
    if (!isUninterpreted(pfmt)) {
        bI = 0;
        bIdx = 0;
        bR = 0;
        bG = 0;
        bB = 0;
        bA = 0;
        bD = 0;
        switch (pfmt) {
        case IG_GFX_TEXTURE_FORMAT_L_8:
        case IG_GFX_TEXTURE_FORMAT_TILED_L_8_GAMECUBE:
            bI = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_A_8:
            bA = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_LA_44_8:
        case IG_GFX_TEXTURE_FORMAT_TILED_LA_44_8_GAMECUBE:
            bI = 4;
            bA = 4;
            break;
        case IG_GFX_TEXTURE_FORMAT_LA_88_16:
        case IG_GFX_TEXTURE_FORMAT_TILED_LA_88_16_GAMECUBE:
            bI = 8;
            bA = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGB_332_8:
            bR = 3;
            bG = 3;
            bB = 2;
            bA = 0;
            break;
        case IG_GFX_TEXTURE_FORMAT_TILED_Z_8_GAMECUBE:
        case IG_GFX_TEXTURE_FORMAT_Z_8:
            bD = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_TILED_Z_16_GAMECUBE:
        case IG_GFX_TEXTURE_FORMAT_Z_16:
            bD = 16;
            break;
        case IG_GFX_TEXTURE_FORMAT_Z_24:
            bD = 24;
            break;
        case IG_GFX_TEXTURE_FORMAT_TILED_Z_32_GAMECUBE:
        case IG_GFX_TEXTURE_FORMAT_Z_32:
            bD = 32;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGB_888_24:
            bR = 8;
            bG = 8;
            bB = 8;
            bA = 0;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGBA_2222_8:
            bR = 2;
            bG = 2;
            bB = 2;
            bA = 2;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
        case IG_GFX_TEXTURE_FORMAT_TILED_RGBA_8888_32_GAMECUBE:
            bR = 8;
            bG = 8;
            bB = 8;
            bA = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
            bR = 5;
            bG = 5;
            bB = 5;
            bA = 1;
            break;
        case IG_GFX_TEXTURE_FORMAT_TILED_RGB_565_16_GAMECUBE:
        case IG_GFX_TEXTURE_FORMAT_RGB_565_16:
            bR = 5;
            bG = 6;
            bB = 5;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
            bR = 4;
            bG = 4;
            bB = 4;
            bA = 4;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGBA_3328_16:
            bR = 3;
            bG = 3;
            bB = 2;
            bA = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_X_8:
            bIdx = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_X_4:
            bIdx = 4;
            break;
        case IG_GFX_TEXTURE_FORMAT_XA_88_16:
            bIdx = 8;
            bA = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGBA_5553_16:
        case IG_GFX_TEXTURE_FORMAT_TILED_RGBA_5553_16_GAMECUBE:
            bR = 4;
            bG = 4;
            bB = 4;
            bA = 4;
            break;
        case IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE:
        case IG_GFX_TEXTURE_FORMAT_RGB_DXT1:
        case IG_GFX_TEXTURE_FORMAT_RGBA_DXT1:
            bR = 1;
            bG = 1;
            bB = 1;
            bA = 1;
            break;
        case IG_GFX_TEXTURE_FORMAT_RGBA_DXT3:
        case IG_GFX_TEXTURE_FORMAT_RGBA_DXT5:
            bR = 2;
            bG = 2;
            bB = 2;
            bA = 2;
            break;
        case IG_GFX_TEXTURE_FORMAT_V8U8_DX:
            bR = 8;
            bG = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_V16U16_DX:
            bR = 16;
            bG = 16;
            break;
        case IG_GFX_TEXTURE_FORMAT_L6V5U5_DX:
            bR = 5;
            bG = 5;
            bA = 6;
            break;
        case IG_GFX_TEXTURE_FORMAT_Q8W8V8U8_DX:
            bR = 8;
            bG = 8;
            bB = 8;
            bA = 8;
            break;
        case IG_GFX_TEXTURE_FORMAT_X8L8V8U8_DX:
            bR = 8;
            bG = 8;
            bB = 8;
            bA = 8;
            break;
        default:
            return;
        }
    }
}

IG_GFX_TEXTURE_FORMAT igImage::guessPixelFormatFromNumComponents(unsigned int numComponents)
{
    IG_GFX_TEXTURE_FORMAT format;
    switch (numComponents) {
    case 1: format = IG_GFX_TEXTURE_FORMAT_L_8; break;
    case 2: format = IG_GFX_TEXTURE_FORMAT_LA_88_16; break;
    case 3: format = IG_GFX_TEXTURE_FORMAT_RGB_888_24; break;
    case 4: format = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32; break;
    default: format = IG_GFX_TEXTURE_FORMAT_INVALID; break;
    }
    return format;
}

bool igImage::isIndexed(IG_GFX_TEXTURE_FORMAT fmt)
{
    return fmt == IG_GFX_TEXTURE_FORMAT_X_8 || fmt == IG_GFX_TEXTURE_FORMAT_X_4 || fmt == IG_GFX_TEXTURE_FORMAT_XA_88_16;
}

bool igImage::isPacked(IG_GFX_TEXTURE_FORMAT fmt)
{
    return isPackedSubByte(fmt) || fmt == IG_GFX_TEXTURE_FORMAT_LA_44_8 || fmt == IG_GFX_TEXTURE_FORMAT_RGB_332_8 ||
           fmt == IG_GFX_TEXTURE_FORMAT_RGBA_2222_8 || fmt == IG_GFX_TEXTURE_FORMAT_RGBA_5551_16 ||
           fmt == IG_GFX_TEXTURE_FORMAT_RGBA_4444_16 || fmt == IG_GFX_TEXTURE_FORMAT_RGB_565_16 ||
           fmt == IG_GFX_TEXTURE_FORMAT_RGBA_3328_16 || fmt == IG_GFX_TEXTURE_FORMAT_RGBA_5553_16 ||
           fmt == IG_GFX_TEXTURE_FORMAT_RGB_DXT1 || fmt == IG_GFX_TEXTURE_FORMAT_RGBA_DXT1 ||
           fmt == IG_GFX_TEXTURE_FORMAT_RGBA_DXT3 || fmt == IG_GFX_TEXTURE_FORMAT_RGBA_DXT5 ||
           fmt == IG_GFX_TEXTURE_FORMAT_TILED_RGBA_5553_16_GAMECUBE ||
           fmt == IG_GFX_TEXTURE_FORMAT_TILED_RGB_565_16_GAMECUBE ||
           fmt == IG_GFX_TEXTURE_FORMAT_TILED_LA_44_8_GAMECUBE || fmt == IG_GFX_TEXTURE_FORMAT_TILED_DXT1_GAMECUBE ||
           fmt == IG_GFX_TEXTURE_FORMAT_TILED_RGBA_8888_32_GAMECUBE;
}

bool igImage::isPackedSubByte(IG_GFX_TEXTURE_FORMAT fmt)
{
    return fmt == IG_GFX_TEXTURE_FORMAT_X_4;
}

void igImage::postFileRead()
{
    igObject::postFileRead();
    if (_pName != 0) {
        _pNameString = _pName;
        free(_pName);
        _pName = 0;
    }
    fixBytesPerRowAndReallocate();
}

void igImage::postRead()
{
    igObject::postRead();
}

void igImage::fixBytesPerRowAndReallocate()
{
    int sourceBytesPerRow;
    int j;
    unsigned i;
    unsigned char *src;
    int bytesPerRow = _bytesPerRow;
    if (bytesPerRow > 0) {
        sourceBytesPerRow = bytesPerRow;
    } else {
        sourceBytesPerRow = (unsigned)_imageSize / _py;
    }
    autoSetUnfilledParameters();
    if (_pImage != 0 && sourceBytesPerRow != _bytesPerRow) {
        unsigned char *buffer = (unsigned char *)poolOf(this, kIGMemoryPoolHandleImage)->mallocAligned(_imageSize, IG_IMAGE_ALIGNMENT);
        src = _pImage;
        unsigned char *dst = buffer;
        for (i = 0; i < _py; i++) {
            for (j = 0; j < sourceBytesPerRow; j++) {
                *dst = *src;
                src++;
                dst++;
            }
            dst += _bytesPerRow - sourceBytesPerRow;
        }
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_pImage);
        _pImage = buffer;
    }
}

/* One bit per format from A_8 to TILED_RGBA_8888_32_GAMECUBE. */
#define ALPHA_FORMAT(name) (1LL << (IG_GFX_TEXTURE_FORMAT_##name - IG_GFX_TEXTURE_FORMAT_A_8))
#define ALPHA_FORMATS \
    (ALPHA_FORMAT(A_8) | ALPHA_FORMAT(LA_44_8) | ALPHA_FORMAT(LA_88_16) | ALPHA_FORMAT(RGBA_2222_8) | \
     ALPHA_FORMAT(RGBA_8888_32) | ALPHA_FORMAT(RGBA_5551_16) | ALPHA_FORMAT(RGBA_4444_16) | ALPHA_FORMAT(RGBA_3328_16) | \
     ALPHA_FORMAT(RGBA_5553_16) | ALPHA_FORMAT(TILED_RGBA_5553_16_GAMECUBE) | ALPHA_FORMAT(TILED_LA_88_16_GAMECUBE) | \
     ALPHA_FORMAT(TILED_LA_44_8_GAMECUBE) | ALPHA_FORMAT(TILED_RGBA_8888_32_GAMECUBE))

bool igImage::hasAlpha(IG_GFX_TEXTURE_FORMAT fmt)
{
    bool result = false;
    unsigned int bit = fmt - IG_GFX_TEXTURE_FORMAT_A_8;
    if (bit <= IG_GFX_TEXTURE_FORMAT_TILED_RGBA_8888_32_GAMECUBE - IG_GFX_TEXTURE_FORMAT_A_8 && ((1LL << bit) & ALPHA_FORMATS)) {
        result = true;
    }
    return result;
}

bool igImage::isUninterpreted(IG_GFX_TEXTURE_FORMAT fmt)
{
    return fmt == IG_GFX_TEXTURE_FORMAT_UNINTERPRETED;
}

/* Halves the alpha of `nSample` pixels for the GS, for which 0x80 is opaque. Only 32-bit pixels are changed. */
void igImage::scaleAlpha(unsigned char *dp, int nSample, IG_GFX_TEXTURE_FORMAT fmt)
{
    int i;
    switch (fmt) {
    case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
        for (i = 0; i < nSample; i++) {
            unsigned char alpha = dp[3];
            dp[3] = (alpha >> 1) + (alpha & 1);
            dp += 4;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_A_8:
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
        break;
    }
}

/* The way back: alpha 0 to 0x7F is doubled, 0x80 gives 0xFE, and what is above falls again from there. */
void igImage::unScaleAlpha(unsigned char *dp, int nSample, IG_GFX_TEXTURE_FORMAT fmt)
{
    int i;
    switch (fmt) {
    case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32:
        for (i = 0; i < nSample; i++) {
            int alpha = dp[3];
            int scaled;
            if (alpha & 0x80) {
                scaled = ~(alpha & 0xff) << 1;
            } else {
                scaled = alpha << 1;
            }
            dp[3] = scaled;
            dp += 4;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_A_8:
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16:
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
    default:
        break;
    }
}

bool igImage::unScaleAlpha()
{
    if (!hasAlpha(_pfmt) && !isIndexed(_pfmt)) {
        return true;
    }
    if (_pImage != 0) {
        unScaleAlpha(_pImage, _px * _py, _pfmt);
    }
    if (isIndexed(_pfmt) && _pClut != 0) {
        return _pClut->unScaleAlpha();
    }
    return true;
}

void igImage::load(void *data, IG_GFX_TEXTURE_FORMAT pixelFormat, IG_GFX_IMAGE_ORDER order, int width, int height)
{
    setPixelFormat(pixelFormat);
    setWidth(width);
    setHeight(height);
    setComponentOrder(order);
    if (data != _pImage) {
        allocateImageMemory();
        memcpy(_pImage, data, _imageSize);
    } else {
        _localImage = true;
        autoSetUnfilledParameters();
    }
}

void igImage::load(void *data, IG_GFX_TEXTURE_FORMAT pixelFormat, int width, int height)
{
    setWidth(width);
    setHeight(height);
    setPlatformSpecificOrder();
    setPixelFormat(pixelFormat);
    if (data != _pImage) {
        allocateImageMemory();
        memcpy(_pImage, data, (unsigned int)_imageSize);
    } else {
        _localImage = true;
        autoSetUnfilledParameters();
    }
}

bool igImage::scaleAlpha()
{
    if (!hasAlpha(_pfmt) && !isIndexed(_pfmt)) {
        return true;
    }
    if (_pImage != 0) {
        scaleAlpha(_pImage, _px * _py, _pfmt);
    }
    if (isIndexed(_pfmt)) {
        if (_pClut != 0) {
            return _pClut->scaleAlpha();
        }
    }
    return true;
}

/* Copies the 4 x 4 blocks of a compressed image into tiles of 2 x 2 blocks. */
void igImage::makeTiledCompressedFormat(const igImage *image, void *newdata) {
    int blocksAcross;
    int blocksDown;
    ImageBlock16 *row;
    ImageBlock16 *nextRow;
    int blockX;
    long long first;
    ImageBlock16 *out = (ImageBlock16 *)newdata;
    blocksAcross = image->getWidth() >> 2;
    blocksDown = image->getHeight() >> 2;
    row = (ImageBlock16 *)image->getData();
    nextRow = row + blocksAcross;
    for (int blockY = 0; blockY < blocksDown; blockY += 2) {
        for (blockX = 0; blockX < blocksAcross; blockX += 2) {
            long long second;
            /* matching construct: the halves go through two shared temporaries (ld/ld/sd/sd), the lower row's high half first;
             * blocks copied whole, or half by half, load and store one half at a time */
            first = row[0].low; second = row[0].high; out[0].low = first; out[0].high = second;
            first = row[1].low; second = row[1].high; out[1].low = first; out[1].high = second;
            first = nextRow[0].high; second = nextRow[0].low; out[2].low = second; out[2].high = first;
            first = nextRow[1].high; second = nextRow[1].low; out[3].low = second; out[3].high = first;
            row += 2;
            nextRow += 2;
            out += 4;
        }
        row += blocksAcross;
        nextRow += blocksAcross;
    }
}

/* Copies the image's pixels into GameCube tiles: blocks of 8 x 8, 8 x 4 or 4 x 4 pixels by depth, each block's
 * pixels stored together. A 32-bit pixel's high half goes to its block, the low half to the 32 bytes after it. A
 * compressed image has a routine of its own. */
void igImage::makeTiledFormat(const igImage *image, void *newdata)
{
    int bitsPerPixel;
    unsigned int blockWidth;
    unsigned int blockHeight;
    unsigned int nibblesPerPixel;
    unsigned char *pixels;
    unsigned int blockY;
    unsigned int blockX;
    if (image->_compressed) {
        makeTiledCompressedFormat(image, newdata);
        return;
    }
    bitsPerPixel = image->getTotalBitsPerPixel();
    switch (bitsPerPixel) {
    case 4:
        blockHeight = 8;
        blockWidth = 8;
        nibblesPerPixel = 1;
        break;
    case 8:
        blockHeight = 4;
        blockWidth = 8;
        nibblesPerPixel = 2;
        break;
    case 16:
        blockHeight = 4;
        blockWidth = 4;
        nibblesPerPixel = 4;
        break;
    case 32:
        blockHeight = 4;
        blockWidth = 4;
        nibblesPerPixel = 8;
        break;
    default:
        return;
    }
    unsigned int rowPixels = image->_px;
    unsigned int columnPixels = image->_py;
    rowPixels = (rowPixels + blockWidth - 1) & ~(blockWidth - 1);
    columnPixels = (columnPixels + blockHeight - 1) & ~(blockHeight - 1);
    unsigned int blocksAcross = rowPixels / blockWidth;
    unsigned int blocksDown = columnPixels / blockHeight;
    pixels = (unsigned char *)image->_pImage;
    for (blockY = 0; blockY < blocksDown; blockY++) {
        for (blockX = 0; blockX < blocksAcross; blockX++) {
            unsigned char *block = (unsigned char *)newdata + (((blockX + blockY * blocksAcross) * blockWidth * blockHeight * nibblesPerPixel) >> 1);
            unsigned int left = blockX * blockWidth;
            unsigned int top = blockY * blockHeight;
            unsigned int y;
            unsigned int x;
            switch (bitsPerPixel) {
            case 4:
                for (y = 0; y < blockHeight; y++) {
                    for (x = 0; x < blockWidth; x += 2) {
                        block[(x + y * blockWidth) >> 1] = pixels[(left + x + rowPixels * (top + y)) >> 1];
                    }
                }
                break;
            case 8:
                for (y = 0; y < blockHeight; y++) {
                    for (x = 0; x < blockWidth; x++) {
                        block[y * blockWidth + x] = pixels[left + rowPixels * (top + y) + x];
                    }
                }
                break;
            case 16:
                for (y = 0; y < blockHeight; y++) {
                    for (x = 0; x < blockWidth; x++) {
                        *((unsigned short *)block + y * blockWidth + x) = ((unsigned short *)pixels)[left + x + rowPixels * (top + y)];
                    }
                }
                break;
            case 32:
                for (y = 0; y < blockHeight; y++) {
                    for (x = 0; x < blockWidth; x++) {
                        unsigned int pixel = ((unsigned int *)pixels)[left + x + rowPixels * (top + y)];
                        *((unsigned short *)block + y * blockWidth + x) = pixel >> 16;
                        /* matching construct: the low half is addressed through an integer; `block + 32`, or 16 pixels further, folds it into
                         * the first address (12 to 32 bytes less) */
                        *((unsigned short *)((unsigned int)block + 32) + y * blockWidth + x) = pixel;
                    }
                }
                break;
            }
        }
    }
}
}
}
