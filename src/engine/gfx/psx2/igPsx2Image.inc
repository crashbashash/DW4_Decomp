namespace Gap {
namespace Gfx {

/* Turns the image from the PS2's form into the one every platform has, before it is written to a file. */
void igPsx2Image::makeAbstract(igMetaObject *meta)
{
    unScaleAlpha();
    if (_order == IG_GFX_IMAGE_ORDER_PSX2) {
        swapComponentOrder();
    }
}

/* Turns the image a file brought into the PS2's form: the components in the order the GS reads, alpha for 0x80 as opaque. An
 * image with another order than the default is taken to be in the GS's order already. */
void igPsx2Image::makeConcrete(igMetaObject *meta)
{
    int order = _order;
    if (order == IG_GFX_IMAGE_ORDER_DEFAULT || order == 0) {
        _order = IG_GFX_IMAGE_ORDER_DEFAULT;
        swapComponentOrder();
    }
    scaleAlpha();
}

void igPsx2Image::initDefaults()
{
    igObject::initDefaults();
}

void igPsx2Image::releaseDefaults()
{
    igImage::releaseDefaults();
}

void igPsx2Image::copy(const igImage *src, bool copyImage)
{
    igImage::copy(src, copyImage);
    /* Other platforms copy the source's platform header here, which a PNG image has none of; nor has the PS2's. */
    if (src->getMeta() != igFileImagePng::getClassMeta()) {
    }
}

/* The PS2 has no intensity or alpha textures, only palettes: an 8-bit image of either kind becomes an indexed one or
 * the other kind, and one with 4 bits of each an indexed one, by name and bit counts alone: the bytes stay as they
 * are. An 8-bit image can also stay what it is. Returns false for all other pairs. */
bool igPsx2Image::platformConvert(IG_GFX_TEXTURE_FORMAT format, const igImage *source)
{
    bool supported = false;
    switch (source->_pfmt) {
    case IG_GFX_TEXTURE_FORMAT_L_8:
        switch (format) {
        case IG_GFX_TEXTURE_FORMAT_X_8:
            supported = true;
            break;
        case IG_GFX_TEXTURE_FORMAT_A_8:
        case IG_GFX_TEXTURE_FORMAT_L_8:
            supported = true;
            break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_A_8:
        switch (format) {
        case IG_GFX_TEXTURE_FORMAT_X_8:
            supported = true;
            break;
        case IG_GFX_TEXTURE_FORMAT_L_8:
        case IG_GFX_TEXTURE_FORMAT_A_8:
            supported = true;
            break;
        }
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
        switch (format) {
        case IG_GFX_TEXTURE_FORMAT_X_8:
            supported = true;
            break;
        case IG_GFX_TEXTURE_FORMAT_LA_44_8:
            break;
        }
        break;
    }
    if (supported) {
        if (this != source || !_localImage) {
            copy(source, true);
        }
        switch (source->_pfmt) {
        case IG_GFX_TEXTURE_FORMAT_L_8:
            switch (format) {
            case IG_GFX_TEXTURE_FORMAT_X_8:
                setPixelFormat(IG_GFX_TEXTURE_FORMAT_X_8);
                _bitsInt = 0;
                _bitsIdx = 8;
                supported = true;
                break;
            case IG_GFX_TEXTURE_FORMAT_A_8:
                setPixelFormat(IG_GFX_TEXTURE_FORMAT_A_8);
                _bitsInt = 0;
                _bitsAlpha = 8;
                break;
            case IG_GFX_TEXTURE_FORMAT_L_8:
                break;
            }
            break;
        case IG_GFX_TEXTURE_FORMAT_A_8:
            switch (format) {
            case IG_GFX_TEXTURE_FORMAT_X_8:
                setPixelFormat(IG_GFX_TEXTURE_FORMAT_X_8);
                _bitsAlpha = 0;
                _bitsIdx = 8;
                supported = true;
                break;
            case IG_GFX_TEXTURE_FORMAT_L_8:
                setPixelFormat(IG_GFX_TEXTURE_FORMAT_L_8);
                _bitsAlpha = 0;
                _bitsInt = 8;
                break;
            case IG_GFX_TEXTURE_FORMAT_A_8:
                break;
            }
            break;
        case IG_GFX_TEXTURE_FORMAT_LA_88_16:
            break;
        case IG_GFX_TEXTURE_FORMAT_LA_44_8:
            switch (format) {
            case IG_GFX_TEXTURE_FORMAT_X_8:
                setPixelFormat(IG_GFX_TEXTURE_FORMAT_X_8);
                _bitsInt = 0;
                _bitsAlpha = 0;
                _bitsIdx = 8;
                supported = true;
                _pz = 1;
                break;
            case IG_GFX_TEXTURE_FORMAT_LA_44_8:
                break;
            }
            break;
        }
    }
    return supported;
}

bool igPsx2Image::platformLoad(const char *fileName)
{
    bool result = false;
    const char *extension = igImageUtils::getExt(fileName);

    if (extension != 0 && (strcmp(extension, ".tga") == 0 || strcmp(extension, ".TGA") == 0)) {
        igStringObjRef name = igStringObj::_instantiateRefFromPool(getMemoryPool());
        name->set(fileName);
        igSmartPointer<igTgaLoader> loader = igTgaLoader::_instantiateRefFromPool(getMemoryPool());
        result = loader->load(name.p, this);
        setName(fileName);
        return result;
    }
    if (extension != 0 && (strcmp(extension, ".png") == 0 || strcmp(extension, ".PNG") == 0)) {
        igSmartPointer<igFileImagePng> reader = igFileImagePng::_instantiateRefFromPool(getMemoryPool());
        result = reader->load(fileName);
        if (result) {
            copy(reader, true);
        }
    }
    return result;
}

bool igPsx2Image::platformLoad(igFile *file)
{
    unsigned int unused;
    unsigned int bitDepths;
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
    _bitsIdx = 0;
    _bitsInt = 0;
    _bitsDepth = 0;
    file->fread(&unused, 4, 1);
    file->fread(&unused, 4, 1);
    _pImage = (unsigned char *)mallocAligned(_imageSize, IG_IMAGE_ALIGNMENT);
    _localImage = true;
    file->fread(_pImage, 1, _imageSize);
    file->fclose();
    _pfmt = guessPixelFormatFromNumComponents(_pz);
    _order = IG_GFX_IMAGE_ORDER_PSX2;
    scaleAlpha();
    return true;
}

/* Writes the image in the format load knows by IMAGE_FILE_NEW: nine words, which are that number, the size of the
 * pixels, the width, the height, the components, `_ps`, the bits of each component in a byte, and two zeros; then the
 * pixels, with alpha as other platforms have it, 255 for opaque. */
bool igPsx2Image::platformSave(igFile *file)
{
    igSmartPointer<igImage> converted = igImage::_instantiateRefFromPool(getMemoryPool());
    converted->copy(this, true);
    converted->unScaleAlpha();
    int word = IMAGE_FILE_NEW;
    file->fwrite(&word, 4, 1);
    file->fwrite(&_imageSize, 4, 1);
    file->fwrite(&_px, 4, 1);
    file->fwrite(&_py, 4, 1);
    file->fwrite(&_pz, 4, 1);
    file->fwrite(&_ps, 4, 1);
    int bitDepths = (_bitsRed << 24) | (_bitsGrn << 16) | (_bitsBlu << 8) | _bitsAlpha;
    file->fwrite(&bitDepths, 4, 1);
    word = 0;
    file->fwrite(&word, 4, 1);
    file->fwrite(&word, 4, 1);
    file->fwrite(converted->_pImage, 1, _imageSize);
    file->fclose();
    file->release();
    return true;
}

bool igPsx2Image::oldLoad(igFile *file)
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
    _pImage = (unsigned char *)mallocAligned(_imageSize, IG_IMAGE_ALIGNMENT);
    _localImage = true;
    file->fread(_pImage, 1, _imageSize);
    file->fclose();
    _pfmt = guessPixelFormatFromNumComponents(_pz);
    scaleAlpha();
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
    _order = IG_GFX_IMAGE_ORDER_PSX2;
    file->release();
    return true;
}

void igPsx2Image::load(void *data, IG_GFX_TEXTURE_FORMAT pixelFormat, IG_GFX_IMAGE_ORDER order, int width, int height)
{
    setPixelFormat(pixelFormat);
    setWidth(width);
    setHeight(height);
    setComponentOrder(order);
    allocateImageMemory();
    memcpy(_pImage, data, _imageSize);
}
}
}
