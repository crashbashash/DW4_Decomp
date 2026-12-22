namespace Gap {
namespace Gfx {

bool igClut::loadBuffer(IG_GFX_TEXTURE_FORMAT fmt, unsigned int numEntries, unsigned char *clutData)
{
    int clutSize;
    int stride;

    if (clutData != 0 && _pData == clutData && fmt == _fmt && fmt != IG_GFX_TEXTURE_FORMAT_INVALID) {
        resize(numEntries);
        return true;
    }
    if (_pData != 0) {
        free(_pData);
    }
    _fmt = fmt;
    _numEntries = numEntries;
    estimateClutSizeAndStride(fmt, numEntries, clutSize, stride);
    _clutSize = clutSize;
    _stride = stride;
    _pData = (unsigned char *)mallocAligned(_clutSize, IG_IMAGE_ALIGNMENT);
    if (clutData != 0) {
        memcpy(_pData, clutData, getSize());
    } else {
        memset(_pData, 0, getSize());
    }
    return true;
}

bool igClut::load(IG_GFX_TEXTURE_FORMAT fmt, unsigned int numEntries, unsigned char *clutData)
{
    bool result = loadBuffer(fmt, numEntries, clutData);
    scaleAlpha();
    return result;
}

/* Undoes scaleAlphaWork: from the GS's alpha, where 0x80 is opaque, back to 0 to 255. Below 0x80 the alpha is doubled; 0x80
 * gives 0xFE, and what is above falls again from there. True when the colours have an alpha that was changed; the ones without
 * alpha and with another format than 32 bits are left. */
bool igClut::unScaleAlphaWork()
{
    unsigned int i;
    bool done = false;

    if (_fmt == IG_GFX_TEXTURE_FORMAT_RGBA_8888_32) {
        unsigned char *entry = _pData;
        for (i = 0; i < _numEntries; i++) {
            entry[3] = (entry[3] & 0x80) ? ~(entry[3] & 0xFF) << 1 : entry[3] << 1;
            entry += 4;
        }
        done = true;
    } else if (_fmt != IG_GFX_TEXTURE_FORMAT_RGB_888_24) {
        return false;
    }
    return done;
}

bool igClut::unScaleAlpha()
{
    if (_isAlphaScaled) {
        bool result = unScaleAlphaWork();
        _isAlphaScaled = false;
        return result;
    }
    return true;
}

int igClut::estimateClutSizeAndStride(IG_GFX_TEXTURE_FORMAT pfmt, unsigned int nEntries, int &clutSize, int &stride)
{
    switch (pfmt) {
    case IG_GFX_TEXTURE_FORMAT_L_8: stride = 1; break;
    case IG_GFX_TEXTURE_FORMAT_A_8: stride = 1; break;
    case IG_GFX_TEXTURE_FORMAT_LA_44_8: stride = 1; break;
    case IG_GFX_TEXTURE_FORMAT_LA_88_16: stride = 2; break;
    case IG_GFX_TEXTURE_FORMAT_RGB_332_8: stride = 1; break;
    case IG_GFX_TEXTURE_FORMAT_RGB_888_24: stride = 3; break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_2222_8: stride = 1; break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_8888_32: stride = 4; break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_5551_16: stride = 2; break;
    case IG_GFX_TEXTURE_FORMAT_X_8: stride = 1; break;
    case IG_GFX_TEXTURE_FORMAT_X_4: stride = 1; break;
    default:
        clutSize = -2;
        stride = -2;
        return clutSize;
    }
    clutSize = nEntries * stride;
    return clutSize;
}

void igClut::copy(const igClut *src, bool copy)
{
    if (this != src) {
        if (_pData != 0) {
            free(_pData);
            _pData = 0;
        }
        _fmt = src->_fmt;
        _numEntries = src->_numEntries;
        _stride = src->_stride;
        _clutSize = src->_clutSize;
        _isAlphaScaled = src->_isAlphaScaled;
        if (copy) {
            _pData = (unsigned char *)mallocAligned(_clutSize, IG_IMAGE_ALIGNMENT);
            memcpy(_pData, src->_pData, (unsigned int)_clutSize);
        }
    }
}

bool igClut::scaleAlpha()
{
    if (!_isAlphaScaled) {
        bool result = scaleAlphaWork();
        _isAlphaScaled = true;
        return result;
    }
    return true;
}

/* Halves the alpha of the colours for the GS, for which 0x80 is opaque. Only 32-bit colours have one to change. */
bool igClut::scaleAlphaWork()
{
    unsigned int i;
    bool done = false;

    if (_fmt == IG_GFX_TEXTURE_FORMAT_RGBA_8888_32) {
        unsigned char *entry = _pData;
        for (i = 0; i < _numEntries; i++) {
            entry[3] = (entry[3] >> 1) + (entry[3] & 1);
            entry += 4;
        }
        done = true;
    } else if (_fmt != IG_GFX_TEXTURE_FORMAT_RGB_888_24) {
        return false;
    }
    return done;
}

void igClut::releaseDefaults()
{
    if (_pData != 0) {
        free(_pData);
        _pData = 0;
    }
}

void igClut::resize(int numClutEntries)
{
    if (numClutEntries != _numEntries) {
        _pData = (unsigned char *)reallocAligned(_pData, numClutEntries * _stride, IG_IMAGE_ALIGNMENT);
        _numEntries = numClutEntries;
        _clutSize = numClutEntries * _stride;
    }
}

bool igClut::load(const char *fileName)
{
    const char *extension = igImageUtils::getExt(fileName);
    if (extension != 0 && (strcmp(extension, ".act") == 0 || strcmp(extension, ".ACT") == 0)) {
        return loadAct(fileName);
    }
    return false;
}

/* An Adobe colour table file: 256 colours of three bytes. */
#define ACT_COLORS 256

bool igClut::loadAct(const char *fileName)
{
    int i;

    /* matching construct: _instantiateRefFromPool, which takes the new object without a second reference, gives 68
     * bytes less */
    igSmartPointer<igFile> file(igFile::_instantiateFromPool(poolOf(this, kIGMemoryPoolHandleTemporary)));
    file->release();
    if (_pData != 0) free(_pData);
    _pData = 0;
    if (file->fopen(fileName, "rb") == 0) {
        return false;
    }
    _pData = (unsigned char *)mallocAligned(ACT_COLORS * 4, IG_IMAGE_ALIGNMENT);
    unsigned char *entry = _pData;
    i = 0;
    do {
        file->fread(entry, 1, 3);
        i++;
        entry[3] = 0xff;
        entry += 4;
    } while ((unsigned)i < ACT_COLORS);
    if ((unsigned)i < ACT_COLORS) memset(entry, 0, (ACT_COLORS - i) * 4);
    _clutSize = ACT_COLORS * 4;
    _stride = 4;
    _numEntries = ACT_COLORS;
    _fmt = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
    file->fclose();
    return true;
}
}
}
