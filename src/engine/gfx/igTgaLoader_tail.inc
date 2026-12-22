namespace Gap {
namespace Gfx {

void igTgaLoader::releaseDefaults()
{
    igObject::releaseDefaults();
}

bool igTgaLoader::cleanup(bool retVal)
{
    if (_file != 0) {
        _file->fclose();
        _file = 0;
    }
    free(_palette);
    _palette = 0;
    free(_tempMap);
    _tempMap = 0;
    free(_tempRow);
    _tempRow = 0;
    _bCount = 0;
    _bType = 0;
    return retVal;
}

bool igTgaLoader::fillBuffer()
{
    int count = _file->fread(_tempRow, 1, 1024);

    if (count == 0) {
        return false;
    }
    _limitChar = count;
    _nextChar = 0;
    return true;
}

bool igTgaLoader::isBufEmpty()
{
    return _nextChar >= _limitChar;
}

unsigned char igTgaLoader::getNextChar()
{
    if (isBufEmpty() && !fillBuffer()) {
        return 0xFF;
    }
    return _tempRow[_nextChar++];
}

void igTgaLoader::cGetPixel(unsigned char *dp)
{
    int i;
    int a;
    int v;

    v = _bCount - 1;
    _bCount = v;
    if (v <= 0) {
        _bCount = (signed char)getNextChar();
        a = _bCount;
        if (a & 0x80) {
            _bCount = (a & 0x7F) + 1;
            _bType = 1;
            for (i = 0; i < _psize; i++) { dp[i] = getNextChar(); }
        } else {
            _bCount = a + 1;
            _bType = 0;
        }
    }
    if (_bType == 0) {
        for (i = 0; i < _psize; i++) { dp[i] = getNextChar(); }
    }
}

IG_GFX_TEXTURE_FORMAT igTgaLoader::estimateImageFormat(int ftype, int w, IG_GFX_TEXTURE_FORMAT &igFmt, int &srcBpr, IG_GFX_IMAGE_ORDER &order, bool &isCompressed)
{
    srcBpr = w;
    isCompressed = false;
    order = IG_GFX_IMAGE_ORDER_DEFAULT;
    switch (ftype) {
    case 1:
        igFmt = IG_GFX_TEXTURE_FORMAT_X_8;
        break;
    case 6:
        igFmt = IG_GFX_TEXTURE_FORMAT_L_8;
        break;
    case 2:
        igFmt = IG_GFX_TEXTURE_FORMAT_X_8;
        srcBpr *= 2;
        break;
    case 3:
        igFmt = IG_GFX_TEXTURE_FORMAT_RGBA_5551_16;
        srcBpr *= 2;
        break;
    case 4:
        igFmt = IG_GFX_TEXTURE_FORMAT_RGB_888_24;
        srcBpr *= 3;
        break;
    case 5:
        igFmt = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
        srcBpr *= 4;
        break;
    case 7:
        igFmt = IG_GFX_TEXTURE_FORMAT_X_8;
        isCompressed = true;
        srcBpr = 0x400;
        break;
    case 8:
        igFmt = IG_GFX_TEXTURE_FORMAT_X_8;
        isCompressed = true;
        srcBpr = 0x400;
        break;
    case 12:
        igFmt = IG_GFX_TEXTURE_FORMAT_L_8;
        isCompressed = true;
        srcBpr = 0x400;
        break;
    case 9:
        igFmt = IG_GFX_TEXTURE_FORMAT_RGBA_5551_16;
        isCompressed = true;
        srcBpr = 0x400;
        break;
    case 10:
        igFmt = IG_GFX_TEXTURE_FORMAT_RGB_888_24;
        isCompressed = true;
        srcBpr = 0x400;
        break;
    case 11:
        igFmt = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
        isCompressed = true;
        srcBpr = 0x400;
        break;
    default:
        igFmt = IG_GFX_TEXTURE_FORMAT_INVALID;
        srcBpr = -1;
        order = IG_GFX_IMAGE_ORDER_INVALID;
        break;
    }
    return igFmt;
}

/* Reads a TGA file into `image`: colour-mapped, true-colour and grey, raw or run-length encoded. `kind` classifies
 * the header's image type and bit depth: 1 and 2 colour-mapped (8- and 16-bit indices), 3 to 5 true colour
 * (16, 24 and 32 bits), 6 grey, 7 to 12 the run-length encoded forms of the same. Palettes become an igClut and
 * pixels are swapped to RGBA order; rows are flipped unless the file is stored top-down. */
bool igTgaLoader::load(igStringObj *fileName, igImage *image)
{
    bool isCompressed;
    unsigned short width;
    unsigned short height;
    unsigned short value;
    unsigned char pixel[4];
    int imageSize;
    int bytesPerRow;
    unsigned int components;
    IG_GFX_TEXTURE_FORMAT format;
    IG_GFX_IMAGE_ORDER order;
    int bufferSize;
    unsigned char header[18];
    bool bottomUp;
    int idLength;
    int colorMapType;
    int paletteStart;
    int paletteLength;
    int paletteBytes;
    int kind;
    int kindFlags;
    int y;
    unsigned char *pixels;
    unsigned char *row;

    _file = igFile::_instantiateFromPool(getMemoryPool());
    /* The field holds its own reference; drop the one the pool handed out. */
    _file->release();
    igClut *clut = 0;
    bool opaque = true;
    if (!_file->fopen(textOf(fileName), "rb")) {
        return cleanup(false);
    }
    _file->fread(header, 1, 18);
    /* The header's 16-bit fields are little-endian. */
    ((unsigned char *)&width)[0] = header[12];
    ((unsigned char *)&width)[1] = header[13];
    ((unsigned char *)&height)[0] = header[14];
    ((unsigned char *)&height)[1] = header[15];
    bottomUp = (header[17] & 0x20) == 0;
    idLength = header[0];
    colorMapType = header[1];
    ((unsigned char *)&value)[0] = header[3];
    ((unsigned char *)&value)[1] = header[4];
    paletteStart = value;
    ((unsigned char *)&value)[0] = header[5];
    ((unsigned char *)&value)[1] = header[6];
    paletteLength = value;
    paletteBytes = header[7] >> 3;
    if (header[16] == 15) {
        header[16]++;
    }
    _psize = header[16] >> 3;
    kind = g_tgaImageKinds[header[2]][_psize - 1];
    if (kind == 0) {
        return cleanup(false);
    }
    kindFlags = g_tgaKindFlags[kind];
    if (kind > 6) {
        _bCount = 0;
        _bType = 0;
    }
    _file->fseek(idLength + 18, 0);
    if (colorMapType != 0 && paletteLength > 0) {
        _palette = (unsigned char *)mallocAligned(paletteLength * 4, 0x80);
        int rawSize = paletteLength * paletteBytes;
        _tempMap = (unsigned char *)mallocAligned(rawSize, 0x80);
        if (paletteStart > 0) {
            _file->fseek(paletteStart, 1);
        }
        _file->fread(_tempMap, 1, rawSize);
        unsigned char *raw = _tempMap;
        unsigned char *entry = _palette;
        if (kindFlags & 1) {
            switch (paletteBytes) {
            case 2:
                for (int i = 0; i < paletteLength; i++) {
                    unsigned short p = *(unsigned short *)raw;
                    raw += 2;
                    entry[0] = g_tgaExpand5To8[(p & 0x7C00) >> 10];
                    entry[1] = g_tgaExpand5To8[(p & 0x3E0) >> 5];
                    entry[2] = g_tgaExpand5To8[p & 0x1F];
                    entry[3] = 0xFF;
                    entry += 4;
                }
                break;
            case 3:
                for (int i = 0; i < paletteLength; i++) {
                    entry[2] = *raw++;
                    entry[1] = *raw++;
                    entry[0] = *raw++;
                    entry[3] = 0xFF;
                    entry += 4;
                }
                break;
            case 4:
                for (int i = 0; i < paletteLength; i++) {
                    entry[2] = *raw++;
                    entry[1] = *raw++;
                    entry[0] = *raw++;
                    entry[3] = *raw++;
                    entry += 4;
                }
                break;
            default:
                return cleanup(false);
            }
        }
        free(_tempMap);
        _tempMap = 0;
        if (entry != _palette) {
            clut = igClut::_instantiateFromPool(poolOf(this, kIGMemoryPoolHandleClut));
            clut->loadBuffer(IG_GFX_TEXTURE_FORMAT_RGBA_8888_32, paletteLength, _palette);
        }
    }
    format = estimateImageFormat(kind, width, format, bufferSize, order, isCompressed);
    _sbpr = bufferSize;
    IG_GFX_TEXTURE_FORMAT imageFormat = format;
    if (imageFormat < 0) {
        return cleanup(false);
    }
    _tempRow = (unsigned char *)mallocAligned(_sbpr, 0x80);
    estimateImageSize(image, imageFormat, width, height, imageSize, components, bytesPerRow);
    pixels = (unsigned char *)mallocAligned(imageSize, 0x80);
    row = pixels;
    memset(pixel, 0, 4);
    for (y = 0; y < height; y++, row += bytesPerRow) {
        int x;
        unsigned short *pixel16;
        switch (kind) {
        case 1:
        case 6:
            _file->fread(row, 1, width);
            break;
        case 2: {
            _file->fread(_tempRow, 1, _sbpr);
            unsigned char *dst = row;
            unsigned char *src = _tempRow;
            for (x = 0; x < width; x++) {
                *dst = *src;
                src += 2;
                dst++;
            }
            break;
        }
        case 3:
            _file->fread(row, 1, _sbpr);
            pixel16 = (unsigned short *)row;
            for (x = 0; x < width; x++) {
                unsigned int p = *pixel16;
                if (p & 0x8000) {
                    if (opaque) opaque = false;
                    p &= 0x7FFF;
                } else {
                    p |= 0x8000;
                }
                *pixel16++ = (p & 0x8000) | ((p & 0x1F) << 10) | ((p & 0x7C00) >> 10) | (p & 0x3E0);
            }
            break;
        case 4: {
            _file->fread(row, 1, _sbpr);
            unsigned char *dst = row;
            for (x = 0; x < width; x++) {
                unsigned char t = dst[0];
                dst[0] = dst[2];
                dst[2] = t;
                dst += 3;
            }
            break;
        }
        case 5: {
            _file->fread(row, 1, _sbpr);
            unsigned int *dst = (unsigned int *)row;
            for (x = 0; x < width; x++) {
                unsigned int p = *dst;
                *dst++ = ((p & 0xFF0000) >> 16) | ((p & 0xFF00) | ((p & 0xFF000000) | ((p & 0xFF) << 16)));
            }
            break;
        }
        case 7:
        case 8:
        case 12: {
            unsigned char *dst = row;
            for (x = 0; x < width; x++) {
                cGetPixel(pixel);
                *dst++ = pixel[0];
            }
            break;
        }
        case 9:
            pixel16 = (unsigned short *)row;
            for (x = 0; x < width; x++) {
                cGetPixel(pixel);
                unsigned short p = *(unsigned short *)pixel;
                if (p & 0x8000) {
                    if (opaque) opaque = false;
                    p &= 0x7FFF;
                } else {
                    p |= 0x8000;
                }
                *pixel16++ = (p & 0x8000) | ((p & 0x1F) << 10) | ((p & 0x7C00) >> 10) | (p & 0x3E0);
            }
            break;
        case 10: {
            unsigned char *dst = row;
            for (x = 0; x < width; x++) {
                cGetPixel(pixel);
                dst[2] = pixel[0];
                dst[1] = pixel[1];
                dst[0] = pixel[2];
                dst += 3;
            }
            break;
        }
        case 11: {
            unsigned char *dst = row;
            for (x = 0; x < width; x++) {
                cGetPixel(pixel);
                dst[2] = pixel[0];
                dst[1] = pixel[1];
                dst[0] = pixel[2];
                dst[3] = pixel[3];
                dst += 4;
            }
            break;
        }
        }
    }
    if (!bottomUp) {
        void *swap = Memory_AllocateDefaultBuffer(bytesPerRow);
        unsigned char *top = pixels;
        unsigned char *bottom = pixels + (height - 1) * bytesPerRow;
        for (int i = 0; i < height >> 1; i++) {
            memcpy(swap, top, bytesPerRow);
            memcpy(top, bottom, bytesPerRow);
            memcpy(bottom, swap, bytesPerRow);
            top += bytesPerRow;
            bottom -= bytesPerRow;
        }
        Memory_FreeBuffer(swap);
    }
    setImageData(image, pixels);
    image->load(pixels, imageFormat, width, height);
    if (clut != 0) {
        if (igImage::isIndexed(imageFormat)) {
            image->setClut(clut);
        }
        clut->release();
    }
    image->scaleAlpha();
    return cleanup(true);
}
}
}

/* Builds the render-destination pool, sized by the registry value IG_GFX_VC_RD_ARRAY_SIZE, with no destination
 * current. */
void igPsx2VisualContext_InitializeRenderDestinations(Gap::Gfx::igPsx2VisualContext *vc) {
    int destinationCount;
    igPsx2RenderDestinationPool *pool;
    destinationCount = 4;
    igGetRegistryValue_Int(g_objectSystem->configRegistry, 4, "IG_GFX_VC_RD_ARRAY_SIZE", &destinationCount, 4, 0);
    pool = new ((igMemoryPoolView *)vc->getListMemoryPool()) igPsx2RenderDestinationPool(destinationCount, "IG_GFX_VC_RD_ARRAY_SIZE");
    vc->_pBufList = (int)pool;
    vc->_currentBuf = -1;
}

