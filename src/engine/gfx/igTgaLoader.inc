/* A TGA file's header. The 16-bit fields are little-endian. */
enum {
    TGA_ID_LENGTH = 0,              /* bytes of text behind the header */
    TGA_COLOR_MAP_TYPE = 1,         /* 0: no palette */
    TGA_IMAGE_TYPE = 2,
    TGA_COLOR_MAP_START = 3,        /* 16 bits, as is the next */
    TGA_COLOR_MAP_LENGTH = 5,
    TGA_COLOR_MAP_DEPTH = 7,        /* bits of a palette entry */
    TGA_WIDTH = 12,                 /* 16 bits, as is the next */
    TGA_HEIGHT = 14,
    TGA_PIXEL_DEPTH = 16,
    TGA_DESCRIPTOR = 17,
    TGA_HEADER_BYTES = 18
};
#define TGA_TOP_DOWN 0x20           /* TGA_DESCRIPTOR: the first row is the top one */
#define TGA_RUN 0x80                /* a run-length packet: one pixel repeated, else that many different ones */
#define TGA_RUN_LENGTH 0x7F         /* one less than the pixels of a packet */
#define TGA_RLE_BUFFER_BYTES 1024   /* a run-length file is read in pieces of this size */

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
    int count = _file->fread(_tempRow, 1, TGA_RLE_BUFFER_BYTES);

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

/* The next pixel of a run-length file into `pixel`. Inside a run `pixel` still has it, and nothing is read. */
void igTgaLoader::cGetPixel(unsigned char *pixel)
{

    int remaining = _bCount - 1;
    _bCount = remaining;
    if (remaining <= 0) {
        _bCount = (signed char)getNextChar();
        int count = _bCount;
        if (count & TGA_RUN) {
            _bCount = (count & TGA_RUN_LENGTH) + 1;
            _bType = 1;
            for (int i = 0; i < _psize; i++) { pixel[i] = getNextChar(); }
        } else {
            _bCount = count + 1;
            _bType = 0;
        }
    }
    if (_bType == 0) {
        for (int i = 0; i < _psize; i++) { pixel[i] = getNextChar(); }
    }
}

/* The image format for a kind of TGA image (TGA_*), and how many bytes are read at once: a row of the file, or a
 * piece of a run-length one. */
IG_GFX_TEXTURE_FORMAT igTgaLoader::estimateImageFormat(int ftype, int w, IG_GFX_TEXTURE_FORMAT &igFmt, int &srcBpr, IG_GFX_IMAGE_ORDER &order, bool &isCompressed)
{
    srcBpr = w;
    isCompressed = false;
    order = IG_GFX_IMAGE_ORDER_DEFAULT;
    switch (ftype) {
    case TGA_MAPPED_8:
        igFmt = IG_GFX_TEXTURE_FORMAT_X_8;
        break;
    case TGA_GREY_8:
        igFmt = IG_GFX_TEXTURE_FORMAT_L_8;
        break;
    case TGA_MAPPED_16:
        igFmt = IG_GFX_TEXTURE_FORMAT_X_8;
        srcBpr *= 2;
        break;
    case TGA_COLOUR_16:
        igFmt = IG_GFX_TEXTURE_FORMAT_RGBA_5551_16;
        srcBpr *= 2;
        break;
    case TGA_COLOUR_24:
        igFmt = IG_GFX_TEXTURE_FORMAT_RGB_888_24;
        srcBpr *= 3;
        break;
    case TGA_COLOUR_32:
        igFmt = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
        srcBpr *= 4;
        break;
    case TGA_RLE_MAPPED_8:
        igFmt = IG_GFX_TEXTURE_FORMAT_X_8;
        isCompressed = true;
        srcBpr = TGA_RLE_BUFFER_BYTES;
        break;
    case TGA_RLE_MAPPED_16:
        igFmt = IG_GFX_TEXTURE_FORMAT_X_8;
        isCompressed = true;
        srcBpr = TGA_RLE_BUFFER_BYTES;
        break;
    case TGA_RLE_GREY_8:
        igFmt = IG_GFX_TEXTURE_FORMAT_L_8;
        isCompressed = true;
        srcBpr = TGA_RLE_BUFFER_BYTES;
        break;
    case TGA_RLE_COLOUR_16:
        igFmt = IG_GFX_TEXTURE_FORMAT_RGBA_5551_16;
        isCompressed = true;
        srcBpr = TGA_RLE_BUFFER_BYTES;
        break;
    case TGA_RLE_COLOUR_24:
        igFmt = IG_GFX_TEXTURE_FORMAT_RGB_888_24;
        isCompressed = true;
        srcBpr = TGA_RLE_BUFFER_BYTES;
        break;
    case TGA_RLE_COLOUR_32:
        igFmt = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
        isCompressed = true;
        srcBpr = TGA_RLE_BUFFER_BYTES;
        break;
    default:
        igFmt = IG_GFX_TEXTURE_FORMAT_INVALID;
        srcBpr = -1;
        order = IG_GFX_IMAGE_ORDER_INVALID;
        break;
    }
    return igFmt;
}

/* Reads a TGA file into `image`: colour-mapped, true-colour and grey, raw or run-length encoded. Palettes become an
 * igClut and pixels are swapped to RGBA order; the rows of a file stored top-down are flipped. */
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
    unsigned char header[TGA_HEADER_BYTES];
    bool bottomUp;
    int kind;
    int kindFlags;
    int y;
    unsigned char *row;

    _file = igFile::_instantiateFromPool(getMemoryPool());
    /* The field holds its own reference; drop the one the pool handed out. */
    _file->release();
    igClut *clut = 0;
    bool opaque = true;     /* no 16-bit pixel had its topmost bit set yet; nothing uses it */
    if (!_file->fopen(fileName->getBuffer(), "rb")) {
        return cleanup(false);
    }
    _file->fread(header, 1, TGA_HEADER_BYTES);
    ((unsigned char *)&width)[0] = header[TGA_WIDTH];
    ((unsigned char *)&width)[1] = header[TGA_WIDTH + 1];
    ((unsigned char *)&height)[0] = header[TGA_HEIGHT];
    ((unsigned char *)&height)[1] = header[TGA_HEIGHT + 1];
    bottomUp = (header[TGA_DESCRIPTOR] & TGA_TOP_DOWN) == 0;
    int idLength = header[TGA_ID_LENGTH];
    int colorMapType = header[TGA_COLOR_MAP_TYPE];
    ((unsigned char *)&value)[0] = header[TGA_COLOR_MAP_START];
    ((unsigned char *)&value)[1] = header[TGA_COLOR_MAP_START + 1];
    int paletteStart = value;
    ((unsigned char *)&value)[0] = header[TGA_COLOR_MAP_LENGTH];
    ((unsigned char *)&value)[1] = header[TGA_COLOR_MAP_LENGTH + 1];
    int paletteLength = value;
    int paletteBytes = header[TGA_COLOR_MAP_DEPTH] >> 3;
    if (header[TGA_PIXEL_DEPTH] == 15) {    /* 15 bits take two bytes as well */
        header[TGA_PIXEL_DEPTH]++;
    }
    _psize = header[TGA_PIXEL_DEPTH] >> 3;
    kind = g_tgaImageKinds[header[TGA_IMAGE_TYPE]][_psize - 1];
    if (kind == TGA_NONE) {
        return cleanup(false);
    }
    kindFlags = g_tgaKindFlags[kind];
    if (kind > TGA_GREY_8) {
        _bCount = 0;
        _bType = 0;
    }
    _file->fseek(idLength + TGA_HEADER_BYTES, 0);
    /* the palette, whose entries are blue first, as the pixels are */
    if (colorMapType != 0 && paletteLength > 0) {
        _palette = (unsigned char *)mallocAligned(paletteLength * 4, IG_IMAGE_ALIGNMENT);
        int rawSize = paletteLength * paletteBytes;
        _tempMap = (unsigned char *)mallocAligned(rawSize, IG_IMAGE_ALIGNMENT);
        if (paletteStart > 0) {
            _file->fseek(paletteStart, 1);
        }
        _file->fread(_tempMap, 1, rawSize);
        unsigned char *raw = _tempMap;
        unsigned char *entry = _palette;
        if (kindFlags & TGA_HAS_PALETTE) {
            switch (paletteBytes) {
            case 2:     /* five bits a colour, blue the lowest; the topmost bit is not used */
                for (int i = 0; i < paletteLength; i++) {
                    unsigned short texel = *(unsigned short *)raw;
                    raw += 2;
                    entry[0] = g_tgaExpand5To8[(texel & 0x7C00) >> 10];
                    entry[1] = g_tgaExpand5To8[(texel & 0x3E0) >> 5];
                    entry[2] = g_tgaExpand5To8[texel & 0x1F];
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
    _tempRow = (unsigned char *)mallocAligned(_sbpr, IG_IMAGE_ALIGNMENT);
    estimateImageSize(image, imageFormat, width, height, imageSize, components, bytesPerRow);
    unsigned char *pixels = (unsigned char *)mallocAligned(imageSize, IG_IMAGE_ALIGNMENT);
    row = pixels;
    /* The rows, each brought to red first. Of 16 bits, the topmost, the alpha, is also inverted. */
    memset(pixel, 0, 4);
    for (y = 0; y < height; y++, row += bytesPerRow) {
        int x;
        unsigned short *pixel16;
        switch (kind) {
        case TGA_MAPPED_8:
        case TGA_GREY_8:
            _file->fread(row, 1, width);
            break;
        case TGA_MAPPED_16: {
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
        case TGA_COLOUR_16:
            _file->fread(row, 1, _sbpr);
            pixel16 = (unsigned short *)row;
            for (x = 0; x < width; x++) {
                unsigned int texel = *pixel16;
                if (texel & 0x8000) {
                    if (opaque) {
                        opaque = false;
                    }
                    texel &= 0x7FFF;
                } else {
                    texel |= 0x8000;
                }
                *pixel16++ = (texel & 0x8000) | ((texel & 0x1F) << 10) | ((texel & 0x7C00) >> 10) | (texel & 0x3E0);
            }
            break;
        case TGA_COLOUR_24: {
            _file->fread(row, 1, _sbpr);
            unsigned char *dst = row;
            for (x = 0; x < width; x++) {
                unsigned char blue = dst[0];
                dst[0] = dst[2];
                dst[2] = blue;
                dst += 3;
            }
            break;
        }
        case TGA_COLOUR_32: {
            _file->fread(row, 1, _sbpr);
            unsigned int *dst = (unsigned int *)row;
            for (x = 0; x < width; x++) {
                unsigned int texel = *dst;
                *dst++ = ((texel & 0xFF0000) >> 16) | ((texel & 0xFF00) | ((texel & 0xFF000000) | ((texel & 0xFF) << 16)));
            }
            break;
        }
        case TGA_RLE_MAPPED_8:
        case TGA_RLE_MAPPED_16:
        case TGA_RLE_GREY_8: {
            unsigned char *dst = row;
            for (x = 0; x < width; x++) {
                cGetPixel(pixel);
                *dst++ = pixel[0];
            }
            break;
        }
        case TGA_RLE_COLOUR_16:
            pixel16 = (unsigned short *)row;
            for (x = 0; x < width; x++) {
                cGetPixel(pixel);
                unsigned short texel = *(unsigned short *)pixel;
                if (texel & 0x8000) {
                    if (opaque) {
                        opaque = false;
                    }
                    texel &= 0x7FFF;
                } else {
                    texel |= 0x8000;
                }
                *pixel16++ = (texel & 0x8000) | ((texel & 0x1F) << 10) | ((texel & 0x7C00) >> 10) | (texel & 0x3E0);
            }
            break;
        case TGA_RLE_COLOUR_24: {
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
        case TGA_RLE_COLOUR_32: {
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
        void *swap = Gap::Core::igMemory::igMalloc(bytesPerRow);
        unsigned char *top = pixels;
        unsigned char *bottom = pixels + (height - 1) * bytesPerRow;
        for (int i = 0; i < height >> 1; i++) {
            memcpy(swap, top, bytesPerRow);
            memcpy(top, bottom, bytesPerRow);
            memcpy(bottom, swap, bytesPerRow);
            top += bytesPerRow;
            bottom -= bytesPerRow;
        }
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)swap);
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
