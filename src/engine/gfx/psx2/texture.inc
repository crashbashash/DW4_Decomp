bool g_igPsx2DisableExt_textureDisabled;

/* A texture has up to six levels below the full size, and its record eight GS textures: the seven levels and the palette. */
enum { MAX_MIP_LEVELS = 6, TEXTURE_BUFFERS = 8 };

/* The upper limits of a new texture's clamp region, for the wrap modes that have one; the lower ones are 0. */
#define DEFAULT_CLAMP_LIMIT 32

void igPsx2TextureRecord::reset() {
    format = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
    minFilter = IG_GFX_TEXTURE_FILTER_LINEAR;
    magFilter = IG_GFX_TEXTURE_FILTER_LINEAR;
    wrapU = IG_GFX_TEXTURE_WRAP_REPEAT;
    wrapV = IG_GFX_TEXTURE_WRAP_REPEAT;
    clampRegion[0] = 0;
    clampRegion[1] = DEFAULT_CLAMP_LIMIT;
    clampRegion[2] = 0;
    clampRegion[3] = DEFAULT_CLAMP_LIMIT;
    source = IG_GFX_TEXTURE_SOURCE_IMAGE;
    width = -1;
    height = -1;
    depth = -1;
    sourceImage.clear();
    image.clear();
    mipImages = 0;
    mipCount = 0;
    sharedClut = -1;
    bufferIndex = 0;
    clut = -1;
    buffers = 0;
    buffer = 0;
    state = 0;
    stateChanged = 1;
    reload = 1;
    stage = -1;
}

/* Releases a texture record's images, its mip level array and its table of GS textures; the GS textures
 * themselves are the caller's. */
void igPsx2TextureRecord::releaseImages() {
    image.clear();
    sourceImage.clear();
    unsigned int i = 0;
    if (mipImages != 0) {
        for (; i < mipCount; i++) {
            mipImages[i].clear();
        }
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)mipImages);
    }
    if (buffers != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)buffers);
    }
    mipCount = 0;
}

int igPsx2TextureFormat_GetP2Format(int format) {
    if (format & IG_GFX_TEXTURE_FORMAT_X_8) {
        return g_p2IndexedTextureFormats[format & 0xFFFF];
    }
    return g_p2TextureFormats[format];
}

namespace Gap {
namespace Gfx {

/* The texture records of a context unless the registry says otherwise. */
#define DEFAULT_TEXTURE_RECORDS 64

/* Builds the texture pool, sized by the registry value IG_GFX_VC_TEXTURE_ARRAY_SIZE, and the list of loaded
 * textures, and clears the current-texture state and the stage enables. */
void igPsx2VisualContext::initializeTextures() {
    int textureArraySize = DEFAULT_TEXTURE_RECORDS;
    igGetRegistryValue(ArkCore->getRegistry(), igRegistry::SECTION_GFX, "IG_GFX_VC_TEXTURE_ARRAY_SIZE",
                       textureArraySize, DEFAULT_TEXTURE_RECORDS);
    igPsx2TexturePool *pool = new (this->getListMemoryPool()) igPsx2TexturePool(textureArraySize, "IG_GFX_VC_TEXTURE_ARRAY_SIZE");
    _pTexList = pool;
    _currentTex = -1;
    _iNextFreeTexID = 1;
    for (int i = 0; i < TEXTURE_STAGES; i++) {
        _texEnable[i] = false;
    }
    _pTexLoadedList = igIntList::_instantiateFromPool(this->getListMemoryPool());
    _pTexLoadedList->release();
}

void igPsx2VisualContext::uninitializeTextures(int keepLists) {
    int index = _pTexList->capacity - 1;
    for (; index > -1; index--) {
        if (_pTexList->isIndexAllocated(index)) {
            deleteTexture(index);
        }
    }
    if (keepLists != 0) {
        _pTexLoadedList->_count = 0;
        if ((_pTexLoadedList->_count > 0) == false) {
            ((igDataList *)_pTexLoadedList.p)->setCapacity(0, 4);
        }
    } else {
        igPsx2TexturePool *pool = _pTexList;
        delete pool;
        _pTexList = 0;
        _pTexLoadedList = 0;
    }
    if (_iCLUT_A8 != -1) deleteClut(_iCLUT_A8);
    if (_iCLUT_I8 != -1) deleteClut(_iCLUT_I8);
    if (_iCLUT_IA16 != -1) deleteClut(_iCLUT_IA16);
    if (_pCLUT_I8 != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_pCLUT_I8);
        _pCLUT_I8 = 0;
    }
    if (_pCLUT_A8 != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_pCLUT_A8);
        _pCLUT_A8 = 0;
    }
    if (_pCLUT_IA16 != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_pCLUT_IA16);
        _pCLUT_IA16 = 0;
    }
    freeFrameBufferTextures(keepLists);
}

void igPsx2VisualContext::createFrameBufferTextures() {
    int displayWidth;
    int displayHeight;
    int colorFormat;
    int depthFormat;

    freeFrameBufferTextures(0);
    p2GetDisplaySize(&displayWidth, &displayHeight, &colorFormat, &depthFormat);
    _frameBufferTexture[0] = p2LoadTexture(0, displayWidth, displayHeight, colorFormat, P2_TEXTURE_SOURCE_FRONT);
    _frameBufferTexture[1] = p2LoadTexture(0, displayWidth, displayHeight, colorFormat, P2_TEXTURE_SOURCE_BACK);
    _frameBufferTexture[2] = p2LoadTexture(0, displayWidth, displayHeight, depthFormat, P2_TEXTURE_SOURCE_DEPTH);
}

void igPsx2VisualContext::freeFrameBufferTextures(int keepTextures) {
    if (keepTextures == 0) {
        P2Texture *front = _frameBufferTexture[0];
        if (front != 0) {
            p2FreeTexture(front);
            _frameBufferTexture[0] = 0;
        }
        P2Texture *back = _frameBufferTexture[1];
        if (back != 0) {
            p2FreeTexture(back);
            _frameBufferTexture[1] = 0;
        }
        P2Texture *depth = _frameBufferTexture[2];
        if (depth != 0) {
            p2FreeTexture(depth);
            _frameBufferTexture[2] = 0;
        }
    }
}

int igPsx2VisualContext::getAvailableTextureMemory(IG_GFX_TEXTURE_MEMORY which) const {
    return 0;
}

void igPsx2VisualContext::setTextureStageState(int stage, bool enable) {
    int index;
    if (stage < LAST_TEXTURE_STAGE) {
        index = stage;
    } else {
        index = LAST_TEXTURE_STAGE;
    }
    if (index < COUNTED_TEXTURE_STAGES) {
        if (_texEnable[index] == enable) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_0 + index) += 1;
        }
    }
    _texEnable[index] = enable;
    p2SelectProgram(index);
    if (enable) {
        p2EnableCapability(P2_CAP_TEXTURE);
    } else {
        p2DisableCapability(P2_CAP_TEXTURE);
    }
    p2SelectProgram(0);
}

bool igPsx2VisualContext::getTextureStageState(int stage) const {
    return _texEnable[stage < LAST_TEXTURE_STAGE ? stage : LAST_TEXTURE_STAGE];
}

int igPsx2VisualContext::createTexture(int width, int height, IG_GFX_TEXTURE_FORMAT format, IG_GFX_TEXTURE_SOURCE source, unsigned int textureMode) {
    return allocateTexture(width, height, format, source, textureMode, 1);
}

int igPsx2VisualContext::createTexture(int width, int height, IG_GFX_TEXTURE_FORMAT format, IG_GFX_TEXTURE_SOURCE source, unsigned int textureMode, unsigned int imageCount)
{
    return allocateTexture(width, height, format, source, textureMode, imageCount);
}

/* Makes the record of a new texture and returns its handle; the GS texture is made when an image is loaded. imageCount is the
 * number of levels, the full size among them. */
int igPsx2VisualContext::allocateTexture(int width, int height, int format, int source, unsigned int textureMode, unsigned int imageCount)
{
    igPsx2TexturePool *pool = _pTexList;
    unsigned int mipLevels;

    int index = pool->getFreeElement();
    if (imageCount == 0) {
        imageCount = 1;
    }
    igPsx2TextureRecord *entry = &_pTexList->elements[index];
    mipLevels = imageCount - 1;
    entry->reset();
    entry->width = width;
    entry->height = height;
    entry->format = format;
    entry->source = source;
    entry->mode = textureMode;
    entry->sourceImage.clear();
    entry->image.clear();
    entry->depth = -1;
    entry->mipCount = mipLevels > MAX_MIP_LEVELS ? MAX_MIP_LEVELS : mipLevels;
    entry->mipImages = 0;
    entry->buffers = (P2Texture **)getInternalMemoryPool()->malloc(TEXTURE_BUFFERS * sizeof(P2Texture *));
    for (int i = 0; i < TEXTURE_BUFFERS; i++) {
        entry->buffers[i] = 0;
    }
    /* the statistics count its bytes; an indexed pixel has one or two half bytes */
    if (format < IG_GFX_TEXTURE_FORMAT_X_8) {
        g_textureBytesAllocated += (unsigned int)(g_textureFormatBytesPerPixel[format] * (width * height));
    }
    if (format >= IG_GFX_TEXTURE_FORMAT_X_8) {
        g_textureBytesAllocated += (g_indexedTextureFormatNibblesPerPixel[format - IG_GFX_TEXTURE_FORMAT_X_8] * (width * height)) >> 1;
    }
    /* the game writes a video texture's image itself */
    if (entry->source == IG_GFX_TEXTURE_SOURCE_VIDEO) {
        entry->image = igImage::_instantiateRef();
        entry->image->setWidth(entry->width);
        entry->image->setHeight(entry->height);
        entry->image->setPixelFormat((IG_GFX_TEXTURE_FORMAT)entry->format);
        entry->image->setData(0, 0);
    }
    /* all levels down to one pixel, as far as there is room */
    if (textureMode == IG_GFX_TEXTURE_MODE_AUTO_GENERATE_MIPMAPS && mipLevels == 0) {
        int size = width < height ? width : height;
        int count = 0;

        while (size >>= 1) {
            count++;
        }
        entry->mipCount = count < MAX_MIP_LEVELS ? count : MAX_MIP_LEVELS;
    }
    if (entry->mipCount != 0) {
        entry->mipImages = (igSmartPointer<igImage> *)getInternalMemoryPool()->calloc(sizeof(igSmartPointer<igImage>), MAX_MIP_LEVELS);
        for (unsigned int mip = 0; mip < MAX_MIP_LEVELS; mip++) {
            entry->mipImages[mip].clear();
        }
    }
    entry->sharedClut = getSharedClut(format, &entry->format);
    /* A texture of 8 or 4 bits a pixel that is higher than wide is made at least 128 pixels wide. */
    if (entry->width < 128 && entry->width < entry->height) {
        if ((unsigned int)entry->format <= IG_GFX_TEXTURE_FORMAT_LA_44_8 || entry->format == IG_GFX_TEXTURE_FORMAT_RGB_332_8 ||
            entry->format == IG_GFX_TEXTURE_FORMAT_RGBA_2222_8 || entry->format == IG_GFX_TEXTURE_FORMAT_X_8 ||
            entry->format == IG_GFX_TEXTURE_FORMAT_X_4) {
            entry->width = 128;
        }
    }
    return index;
}

bool igPsx2VisualContext::setTextureComponentSize(int handle, unsigned int intensityBits, unsigned int alphaBits, bool palletized, bool bestFit) {
    return 0;
}
}
}

/* What igPsx2TextureRecord.pixelFormat holds, by the channels and their bits. */
enum {
    TEXEL_GREY_4,
    TEXEL_GREY_8,
    TEXEL_GREY_ALPHA_44,
    TEXEL_GREY_ALPHA_62,
    TEXEL_GREY_ALPHA_71,
    TEXEL_RGB_8,
    TEXEL_RGBA_8,
    TEXEL_RGBA_5551,
    TEXEL_RGB_32,
    TEXEL_ALPHA_4,
    TEXEL_ALPHA_8
};

static inline unsigned int colourBits(unsigned int r, unsigned int g, unsigned int b) {
    if (r != 0) return r;
    if (g != 0) return g;
    return b;
}

namespace Gap {
namespace Gfx {

bool igPsx2VisualContext::setTextureComponentSize(int handle, unsigned int redBits, unsigned int greenBits, unsigned int blueBits, unsigned int alphaBits, bool palletized, bool bestFit) {
    igPsx2TextureRecord *entry = &_pTexList->elements[handle];
    enum { RGBA = 1, RGB = 2, GREY = 4, GREY_ALPHA = 8, ALPHA = 16 };
    int kind;
    unsigned int bits;

    entry->redBits = redBits;
    entry->greenBits = greenBits;
    entry->blueBits = blueBits;
    entry->alphaBits = alphaBits;
    if (redBits == 0 && greenBits == 0 && blueBits == 0 && alphaBits != 0) {
        kind = ALPHA;
        bits = alphaBits;
    } else if (alphaBits == 0) {
        if (redBits == 0 || greenBits == 0 || blueBits == 0) {
            kind = GREY;
            bits = colourBits(redBits, greenBits, blueBits);
        } else {
            kind = RGB;
            bits = redBits + greenBits + blueBits;
        }
    } else {
        if (redBits == 0 || greenBits == 0 || blueBits == 0) {
            kind = GREY_ALPHA;
            bits = colourBits(redBits, greenBits, blueBits);
            bits += alphaBits;
        } else {
            kind = RGBA;
            bits = redBits + greenBits + blueBits + alphaBits;
        }
    }
    switch (kind) {
    case RGBA:
        if (bits < 9) {
            entry->pixelFormat = TEXEL_RGBA_8;
        } else if (bits < 17 && alphaBits < 2) {
            entry->pixelFormat = TEXEL_RGBA_5551;
        }
        break;
    case RGB:
        if (bits == 8) {
            entry->pixelFormat = TEXEL_RGB_8;
        } else if (bits == 32) {
            entry->pixelFormat = TEXEL_RGB_32;
        }
        break;
    case GREY_ALPHA:
        if (bits == 8) {
            if (alphaBits == 4) {
                entry->pixelFormat = TEXEL_GREY_ALPHA_44;
            } else if (alphaBits == 2) {
                entry->pixelFormat = TEXEL_GREY_ALPHA_62;
            } else if (alphaBits == 1) {
                entry->pixelFormat = TEXEL_GREY_ALPHA_71;
            }
        }
        break;
    case GREY:
        if (bits == 8) {
            entry->pixelFormat = TEXEL_GREY_8;
        } else if (bits == 4) {
            entry->pixelFormat = TEXEL_GREY_4;
        }
        break;
    case ALPHA:
        if (bits == 8) {
            entry->pixelFormat = TEXEL_ALPHA_8;
        } else if (bits == 4) {
            entry->pixelFormat = TEXEL_ALPHA_4;
        }
        break;
    default:
        return false;
    }
    return true;
}

void igPsx2VisualContext::getTextureComponentSize(int handle, int &intensityBits, int &alphaBits, bool &palletized) const {

}

void igPsx2VisualContext::getTextureComponentSize(int handle, int &redBits, int &greenBits, int &blueBits, int &alphaBits, bool &palletized) const {
    igPsx2TextureRecord *entry = &_pTexList->elements[handle];

    redBits = entry->redBits;
    greenBits = entry->greenBits;
    blueBits = entry->blueBits;
    alphaBits = entry->alphaBits;
    palletized = 0;
}

bool igPsx2VisualContext::loadTexture(int texHandle)
{
    return setTexture(texHandle, 0);
}

bool igPsx2VisualContext::setTexture(int texHandle, int stage)
{
    bool result;
    igPsx2ClutRecord *clut;
    int clutIndex = -1;

    if (texHandle == -1) {
        p2MarkTextureStage(stage);
        return false;
    }
    igPsx2TextureRecord *entry = &_pTexList->elements[texHandle];
    result = true;
    bool clutDirty = false;
    clut = 0;
    bool enabled = result;
    if (g_igPsx2DisableExt_textureDisabled) {
        enabled = false;
    }
    if (!enabled) {
        return true;
    }
    if (entry->buffers[0] == 0) {
        loadTextureBuffers(entry);
    }
    if (entry->clut >= 0 || entry->sharedClut >= 0) {
        if (entry->clut >= 0) {
            clut = &_pClutList->elements[entry->clut];
            clutIndex = entry->clut;
        } else if (entry->sharedClut >= 0) {
            clut = &_pClutList->elements[entry->sharedClut];
            clutIndex = entry->sharedClut;
        }
        if (clut->clut->_clutDirty) {
            clutDirty = true;
        }
    }
    int isVideo = entry != 0;
    if (isVideo) {
        isVideo = entry->source == IG_GFX_TEXTURE_SOURCE_VIDEO;
    }
    bool reload = false;
    if (isVideo && entry->reload) {
        reload = true;
    }
    if (_currentTex != texHandle || entry->stage != stage || clutDirty || reload) {
        if (reload) {
            entry->reload = false;
            p2SetTextureImage(entry->buffers[0], (void *)entry->image->_pImage);
        }
        applyTextureState(entry, stage, clut, clutIndex);
        entry->stage = stage;
        _currentTex = texHandle;
        result = p2BindTexture(entry->buffers, stage, (unsigned char)!_texPageEnable) != 0;
    }
    return result;
}

/* Applies the wrap modes and filters of a texture record to the p2 stage and uploads its colour table, chaining the
 * palette texture into the record's buffers. Returns whether the upload succeeded. */
/* matching construct: the two records come in untyped; as igPsx2TextureRecord * and igPsx2ClutRecord * parameters 28 words
 * differ */
bool igPsx2VisualContext::applyTextureState(void *texture, int stage, void *palette, int clutHandle)
{
    bool result = true;
    igPsx2TextureRecord *record = (igPsx2TextureRecord *)texture;
    igPsx2ClutRecord *clut = (igPsx2ClutRecord *)palette;
    p2SelectProgram(stage);
    if (_currentTextureClampU[stage] != record->wrapU || _currentTextureClampV[stage] != record->wrapV) {
        _currentTextureClampU[stage] = record->wrapU;
        _currentTextureClampV[stage] = record->wrapV;
        if (!_globalWrapState) {
            p2SetTextureClamp(g_p2TextureWraps[record->wrapU], g_p2TextureWraps[record->wrapV], record->clampRegion[0], record->clampRegion[1], record->clampRegion[2], record->clampRegion[3], _bTextureColorComponent);
        }
    }
    if (!_textureStateFilter) {
        int filter = (record->magFilter << 16) | record->minFilter;
        if (_currentTextureFilter[stage] != filter) {
            _currentTextureFilter[stage] = filter;
            p2SetTextureFilter(g_p2TextureFilters[record->magFilter], g_p2TextureFilters[record->minFilter]);
        }
    }
    if (clut != 0) {
        clut->state = CLUT_BOUND_WITH_TEXTURE;
        result = uploadClut(clutHandle);
        if (result) {
            record->buffers[record->bufferIndex] = p2GetImageTexture(clut->image);
            p2SetTexturePalette(record->buffers[0], record->buffers[record->bufferIndex]);
        }
    }
    p2SelectProgram(0);
    return result;
}

/* Makes the GS textures of a record that has none: level 0 from its image, then each mip level, generated from the
 * level above when the record asked for generated levels and taken from mipImages otherwise. */
void igPsx2VisualContext::loadTextureBuffers(igPsx2TextureRecord *entry)
{
    int level = 0;
    int format;

    if (igImage::isIndexed((IG_GFX_TEXTURE_FORMAT)entry->format)) {
        format = g_p2IndexedTextureFormats[entry->format - IG_GFX_TEXTURE_FORMAT_X_8];
    } else {
        format = g_p2TextureFormats[entry->format];
    }
    entry->buffers[0] = p2LoadTexture((void *)(entry->image != 0 ? entry->image->_pImage : 0), entry->width, entry->height, format, P2_TEXTURE_SOURCE_IMAGE);
    level++;
    int count = entry->mipCount;
    if (count != 0) {
        if (entry->mode & IG_GFX_TEXTURE_MODE_AUTO_GENERATE_MIPMAPS) {
            int width = entry->width;
            int height = entry->height;
            igSmartPointer<igImage> previous(entry->image);

            for (int i = 0; i < count; i++) {
                igSmartPointer<igImage> mip = igImage::_instantiateRefFromPool(this->getImageMemoryPool());
                int mipFormat;

                mip->reduce(previous);
                entry->mipImages[i] = mip;
                if (igImage::isIndexed((IG_GFX_TEXTURE_FORMAT)entry->format)) {
                    mipFormat = g_p2IndexedTextureFormats[entry->format - IG_GFX_TEXTURE_FORMAT_X_8];
                } else {
                    mipFormat = g_p2TextureFormats[entry->format];
                }
                entry->buffers[level] = p2LoadTexture((void *)mip->_pImage, mip->_px, mip->_py, mipFormat, P2_TEXTURE_SOURCE_IMAGE);
                p2ChainTexture(entry->buffers[0], entry->buffers[level]);
                level++;
                width >>= 1;
                height >>= 1;
                previous = mip;
                if (width <= 0) {
                    width = 1;
                }
                if (height <= 0) {
                    height = 1;
                }
            }
            entry->mode &= ~IG_GFX_TEXTURE_MODE_AUTO_GENERATE_MIPMAPS;
        } else {

            for (unsigned int i = 0; i < entry->mipCount; i++) {
                int mipFormat;

                if (igImage::isIndexed((IG_GFX_TEXTURE_FORMAT)entry->format)) {
                    mipFormat = g_p2IndexedTextureFormats[entry->format - IG_GFX_TEXTURE_FORMAT_X_8];
                } else {
                    mipFormat = g_p2TextureFormats[entry->format];
                }
                igImage *mip = entry->mipImages[i];
                entry->buffers[level] = p2LoadTexture((void *)mip->_pImage, mip->_px, mip->_py, mipFormat, P2_TEXTURE_SOURCE_IMAGE);
                p2ChainTexture(entry->buffers[0], entry->buffers[level]);
                level++;
            }
        }
    }
    if (entry->clut >= 0 || entry->sharedClut >= 0) {
        entry->bufferIndex = level;
    }
}

int igPsx2VisualContext::getCurrentTexture(int stage) const {
    return _currentTex;
}

/* Frees a texture's GS textures but keeps its record. The palette's belongs to the colour table and goes with that. Those of a
 * render destination are only fenced, for they are not freed here; the others are freed once their upload has ended. */
void igPsx2VisualContext::unloadTexture(int texHandle) {
    igPsx2TextureRecord *entry = &_pTexList->elements[texHandle];

    _currentTex = -1;
    if (entry->clut >= 0) {
        if (entry->image->_pClut.p != 0) {
            freeClutImage(entry->clut);
        }
        entry->buffers[entry->bufferIndex] = 0;
    } else if (entry->sharedClut >= 0) {
        freeClutImage(entry->sharedClut);
        entry->buffers[entry->bufferIndex] = 0;
    }
    if (entry->source == IG_GFX_TEXTURE_SOURCE_BUFFER) {
        if (entry->buffers[0] != 0) {
            p2FenceUsedTexture(entry->buffers[0]);
            if (entry->buffer != 0) {
                p2FenceUsedTexture(entry->buffer);
            }
        }
    } else if (entry->buffers != 0) {
        for (int i = 0; i < TEXTURE_BUFFERS; i++) {
            if (entry->buffers[i] != 0) {
                p2WaitDmaSequence(P2_DMA_GIF, p2GetTextureUploadSequence(entry->buffers[i]));
                p2FreeTexture(entry->buffers[i]);
                entry->buffers[i] = 0;
            }
        }
    }
}

void igPsx2VisualContext::deleteTexture(int texHandle)
{
    igPsx2TextureRecord *entry = &_pTexList->elements[texHandle];

    unloadTexture(texHandle);
    if (entry->clut >= 0) {
        igPsx2Clut *clut = (igPsx2Clut *)entry->image->_pClut.p;
        if (clut != 0 && clut->_refCount_ == 0) {
            deleteClut(entry->clut);
            clut->_id = -1;
        }
    }
    if (entry->source == IG_GFX_TEXTURE_SOURCE_BUFFER && entry->buffers[0] != 0) {
        p2FreeTexture(entry->buffers[0]);
        if (entry->buffer != 0) {
            p2FreeTexture(entry->buffer);
        }
    }
    if (entry->format < IG_GFX_TEXTURE_FORMAT_X_8) {
        g_textureBytesAllocated += -(g_textureFormatBytesPerPixel[entry->format] * (entry->width * entry->height));
    }
    if (entry->format >= IG_GFX_TEXTURE_FORMAT_X_8) {
        g_textureBytesAllocated += (int)-((g_indexedTextureFormatNibblesPerPixel[entry->format - IG_GFX_TEXTURE_FORMAT_X_8] * (entry->width * entry->height)) >> 1);
    }
    entry->releaseImages();
    igPsx2TexturePool *pool = _pTexList;
    pool->freeElement(texHandle);
}

bool igPsx2VisualContext::setTextureSource(int handle, igImage *image)
{
    return setTextureSource(handle, image, 0);
}

bool igPsx2VisualContext::setTextureSource(int handle, void *buffer) {
    igPsx2TextureRecord *record = &_pTexList->elements[handle];
    if (record->source != IG_GFX_TEXTURE_SOURCE_VIDEO || record->buffers == 0) {
        return 0;
    }
    int format = record->format;
    int bytesPerPixel = 1;
    int pixelsPerByte = 1;
    if (format < IG_GFX_TEXTURE_FORMAT_X_8) {
        bytesPerPixel = g_textureFormatBytesPerPixel[format];
    } else if (format == IG_GFX_TEXTURE_FORMAT_X_4) {
        pixelsPerByte = 2;
    }
    record->image->setData(buffer, bytesPerPixel * (record->width * record->height) / pixelsPerByte);
    record->reload = 1;
    return 1;
}

/* Gives a texture record its image for one mip level: the image itself, or a copy converted to the record's pixel
 * format, the PS2 component order and the record's size where it differs. Level 0 also takes the image's colour
 * table. */
bool igPsx2VisualContext::setTextureSource(int handle, igImage *image, unsigned int level)
{
    igPsx2TextureRecord *entry = _pTexList->getElement(handle);
    igSmartPointer<igImage> converted(0);

    if (level > MAX_MIP_LEVELS) {
        return false;
    }
    if (entry->buffers[0] != 0) {
        unloadTexture(handle);
    }
    if (level == 0) {
        entry->image = image;
    }
    if (entry->width < 0) {
        entry->width = image->_px;
    }
    if (entry->height < 0) {
        entry->height = image->_py;
    }
    if (entry->depth < 0) {
        entry->depth = image->_pz;
    }
    if (image->_order != IG_GFX_IMAGE_ORDER_PSX2) {
        converted = igImage::_instantiateRef();
        converted->copy(image, true);
        converted->swapComponentOrder();
    }
    if (entry->format != image->_pfmt) {
        if (converted == 0) {
            converted = igImage::_instantiateRefFromPool(getImageMemoryPool());
            converted->copy(image, true);
        }
        if (image->_pfmt == IG_GFX_TEXTURE_FORMAT_RGB_565_16) {
            converted->convert(IG_GFX_TEXTURE_FORMAT_RGB_888_24, converted);
        }
        converted->convert((IG_GFX_TEXTURE_FORMAT)entry->format, converted);
    }
    bool resize = false;
    if (level == 0) {
        if (entry->width != image->_px || entry->height != image->_py) {
            resize = true;
        }
    }
    if ((entry->width & (entry->width - 1)) != 0 || (entry->height & (entry->height - 1)) != 0) {
        return false;
    }
    if (resize) {
        if (converted == 0) {
            converted = igImage::_instantiateRefFromPool(getImageMemoryPool());
            converted->copy(image, true);
        }
        converted->scale(entry->width, entry->height, converted);
    }
    if (level != 0) {
        if (converted != 0) {
            entry->mipImages[level - 1] = converted;
        } else {
            entry->mipImages[level - 1] = image;
        }
    } else {
        if (converted != 0) {
            entry->image = converted;
        }
        entry->sourceImage = image;
    }
    entry->state = TEXTURE_FROM_IMAGE;
    igPsx2Clut *clut = (igPsx2Clut *)entry->image->_pClut.p;
    if (clut != 0) {
        int id = clut->_id;
        if (id == -1) {
            int entryCount = clut->_numEntries;
            int layout = CLUT_LAYOUT_256;
            if (entry->format == IG_GFX_TEXTURE_FORMAT_X_4) {
                layout = CLUT_LAYOUT_16;
            }
            entry->clut = createClut(entryCount, layout);
            clut->_id = entry->clut;
        } else if (entry->clut == -1) {
            entry->clut = id;
        }
        if (entry->clut == -1) {
            return false;
        }
        setClut(entry->clut, clut);
    } else if (entry->sharedClut == -1) {
        entry->clut = -1;
    }
    return true;
}

igImage *igPsx2VisualContext::getTextureImage(int handle) const {
    return textureAt(_pTexList, handle)->sourceImage;
}

bool igPsx2VisualContext::setTextureSource(int handle, int srcHandle) {
    return 0;
}

void igPsx2VisualContext::setTextureMinificationFilter(int handle, IG_GFX_TEXTURE_FILTER filter) {
    if (filter == textureAt(_pTexList, handle)->minFilter) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MINIFICATION_FILTER) += 1;
    }
    textureAt(_pTexList, handle)->minFilter = filter;
    textureAt(_pTexList, handle)->stateChanged = 1;
}

void igPsx2VisualContext::setTextureMagnificationFilter(int handle, IG_GFX_TEXTURE_FILTER filter) {
    if (filter == textureAt(_pTexList, handle)->magFilter) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MAGNIFICATION_FILTER) += 1;
    }
    textureAt(_pTexList, handle)->magFilter = filter;
    textureAt(_pTexList, handle)->stateChanged = 1;
}

IG_GFX_TEXTURE_FILTER igPsx2VisualContext::getTextureMinificationFilter(int handle) const {
    return (IG_GFX_TEXTURE_FILTER)textureAt(_pTexList, handle)->minFilter;
}

IG_GFX_TEXTURE_FILTER igPsx2VisualContext::getTextureMagnificationFilter(int handle) const {
    return (IG_GFX_TEXTURE_FILTER)textureAt(_pTexList, handle)->magFilter;
}

void igPsx2VisualContext::setTextureAddressingMode(int handle, IG_GFX_TEXTURE_WRAP wrapU, IG_GFX_TEXTURE_WRAP wrapV) {
    if (wrapU == textureAt(_pTexList, handle)->wrapU) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_CLAMP_U) += 1;
    }
    if (wrapV == textureAt(_pTexList, handle)->wrapV) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_CLAMP_V) += 1;
    }
    textureAt(_pTexList, handle)->wrapU = wrapU;
    textureAt(_pTexList, handle)->wrapV = wrapV;
    textureAt(_pTexList, handle)->stateChanged = 1;
}

void igPsx2VisualContext::getTextureAddressingMode(int handle, IG_GFX_TEXTURE_WRAP &wrapU, IG_GFX_TEXTURE_WRAP &wrapV) const {
    wrapU = (IG_GFX_TEXTURE_WRAP)textureAt(_pTexList, handle)->wrapU;
    wrapV = (IG_GFX_TEXTURE_WRAP)textureAt(_pTexList, handle)->wrapV;
}

void igPsx2VisualContext::resetTextureStages() {
    for (int i = 0; i < 16; i++) {
        _texStageFunc[i] = IG_GFX_TEXTURE_FUNCTION_MODULATE;
        _texCoordSource[i] = IG_GFX_TEXTURE_COORD_SOURCE_VERTEX;
    }
}

void igPsx2VisualContext::setTextureMatrixProjectiveState(int stage, bool enable) {
    if (stage < COUNTED_TEXTURE_STAGES) {
        if (_currentTextureProjectiveState[stage] == enable) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_0 + stage) += 1;
        }
    }
    _currentTextureProjectiveState[stage] = enable;
    if (stage == 0) {
        if (enable) {
            p2EnableCapability(P2_CAP_PROJECTIVE_TEXTURE);
            return;
        }
        p2DisableCapability(P2_CAP_PROJECTIVE_TEXTURE);
    }
}

bool igPsx2VisualContext::getTextureMatrixProjectiveState(int stage) {
    return _currentTextureProjectiveState[stage];
}

void igPsx2VisualContext::setTextureStageFunc(int stage, IG_GFX_TEXTURE_FUNCTION func) {
    stage = stage < LAST_TEXTURE_STAGE ? stage : LAST_TEXTURE_STAGE;
    if (stage < COUNTED_TEXTURE_STAGES) {
        if (_texStageFunc[stage] == func) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_0 + stage) += 1;
        }
    }
    _texStageFunc[stage] = func;
    p2SelectProgram(stage);
    p2SetTextureFunction(g_p2TextureFunctions[func]);
    p2SelectProgram(0);
}

void igPsx2VisualContext::setTextureFuncAndColorComponent(IG_GFX_TEXTURE_FUNCTION function, bool colorComponent) {
    setTextureStageFuncAndColorComponent(0, function, colorComponent);
}

void igPsx2VisualContext::setTextureStageFuncAndColorComponent(int stage, IG_GFX_TEXTURE_FUNCTION function, bool colorComponent) {
    int index;

    if (stage < LAST_TEXTURE_STAGE) {
        index = stage;
    } else {
        index = LAST_TEXTURE_STAGE;
    }
    if (index < COUNTED_TEXTURE_STAGES) {
        if (_texStageFunc[index] == function) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_0 + index) += 1;
        }
    }
    _texStageFunc[index] = function;
    p2SelectProgram(index);
    _bTextureColorComponent = colorComponent;
    p2SetTextureFunctionAndAlpha(g_p2TextureFunctions[function], colorComponent);
    p2SelectProgram(0);
}

IG_GFX_TEXTURE_FUNCTION igPsx2VisualContext::getTextureStageFunc(int stage) const {
    return _texStageFunc[stage < LAST_TEXTURE_STAGE ? stage : LAST_TEXTURE_STAGE];
}

void igPsx2VisualContext::setTextureStageCoordSource(int stage, IG_GFX_TEXTURE_COORD_SOURCE source, int coordIndex) {
    stage = stage < LAST_TEXTURE_STAGE ? stage : LAST_TEXTURE_STAGE;
    if (stage < COUNTED_TEXTURE_STAGES) {
        if (_texCoordSource[stage] == source) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_0 + stage) += 1;
        }
        if (_texCoordIndex[stage] == coordIndex) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_0 + stage) += 1;
        }
    }
    _texCoordSource[stage] = source;
    _texCoordIndex[stage] = coordIndex;
    p2SelectProgram(stage);
    switch (source) {
    case IG_GFX_TEXTURE_COORD_SOURCE_VERTEX:
        p2DisableCapability(P2_CAP_TEXGEN);
        break;
    case IG_GFX_TEXTURE_COORD_SOURCE_SPHERE_MAP:
        p2EnableCapability(P2_CAP_TEXGEN);
        p2SetTexgenMode(P2_TEXGEN_SPHERICAL);
        break;
    case IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_POSITION:
        p2EnableCapability(P2_CAP_TEXGEN);
        p2SetTexgenMode(P2_TEXGEN_LINEAR);
        break;
    case IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_NORMAL:
        p2EnableCapability(P2_CAP_TEXGEN);
        p2SetTexgenMode(P2_TEXGEN_EYE_NORMAL);
        break;
    case IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_POSITION_WITH_COLOR_PS2:
        p2EnableCapability(P2_CAP_TEXGEN);
        p2SetTexgenMode(P2_TEXGEN_EYE_MTC);
        break;
    }
    p2SelectProgram(0);
}

/* The base is kept in its own local rather than written back into the parameter; otherwise the add
 * is emitted with the operands swapped. */
void igPsx2VisualContext::getTextureStageCoordSource(int stage, IG_GFX_TEXTURE_COORD_SOURCE &source, int &coordIndex) const {
    int i = stage < LAST_TEXTURE_STAGE ? stage : LAST_TEXTURE_STAGE;
    source = (IG_GFX_TEXTURE_COORD_SOURCE)_texCoordSource[i];
    coordIndex = _texCoordIndex[i];
}

/* The shared colour table of an 8-bit intensity or alpha format: made on first use, its handle returned and the
 * palette kept in the context; *uploadFormat receives the format the texture is uploaded as. */
int igPsx2VisualContext::getSharedClut(int format, int *uploadFormat) {
    int *palette = 0;
    int handle = -1;
    switch (format) {
    case IG_GFX_TEXTURE_FORMAT_L_8:
        if (_iCLUT_I8 == -1) {
            _iCLUT_I8 = createSharedClut(0, 8, &palette);
            _pCLUT_I8 = palette;
        }
        handle = _iCLUT_I8;
        *uploadFormat = IG_GFX_TEXTURE_FORMAT_X_8;
        break;
    case IG_GFX_TEXTURE_FORMAT_A_8:
        if (_iCLUT_A8 == -1) {
            _iCLUT_A8 = createSharedClut(8, 0, &palette);
            _pCLUT_A8 = palette;
        }
        handle = _iCLUT_A8;
        *uploadFormat = IG_GFX_TEXTURE_FORMAT_X_8;
        break;
    case IG_GFX_TEXTURE_FORMAT_LA_88_16:
    case IG_GFX_TEXTURE_FORMAT_LA_44_8:
        if (_iCLUT_IA16 == -1) {
            _iCLUT_IA16 = createSharedClut(4, 4, &palette);
            _pCLUT_IA16 = palette;
        }
        *uploadFormat = IG_GFX_TEXTURE_FORMAT_X_8;
        handle = _iCLUT_IA16;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGBA_4444_16:
        *uploadFormat = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
        break;
    case IG_GFX_TEXTURE_FORMAT_RGB_565_16:
        *uploadFormat = IG_GFX_TEXTURE_FORMAT_RGBA_5551_16;
        break;
    }
    return handle;
}

/* A channel of `bits` bits as a byte: the low bits a shorter channel leaves are filled with ones. */
static inline int expandTo8Bits(int value, int bits) {
    if (bits > 8) {
        return value >> (bits - 8);
    }
    int scaled = value << (8 - bits);
    return scaled | ((1 << (8 - bits)) - 1);
}

/* The GS's alpha, 0x80 for opaque, from a byte. */
static inline int toGsAlpha(int alpha) {
    int halved = (alpha >> 1) & 0x7F;
    halved += alpha & 1;
    return halved;
}

static inline int packColor(int red, int green, int blue, int alpha) {
    int color = red | (green << 8);
    color |= blue << 16;
    return (alpha << 24) | color;
}

/* Makes the colour table an intensity and alpha format of the given bit counts indexes: every intensity for each
 * alpha in turn. Returns its handle and gives back its colours. */
/* matching construct: const on intensityBits sets the constant it shifts before the loop's others; without it they take
 * other registers */
int igPsx2VisualContext::createSharedClut(int alphaBits, const int intensityBits, int **palette) {
    int entryCount;
    int layout;
    if (alphaBits + intensityBits >= 8) {
        entryCount = 256;
        layout = CLUT_LAYOUT_256;
    } else {
        entryCount = 16;
        layout = CLUT_LAYOUT_16;
    }
    int *colors = (int *)getDriverDataMemoryPool()->mallocAligned(entryCount * 4, 16);
    getColorBitsPerPixel(_currentBuf);
    getAlphaBitsPerPixel(_currentBuf);
    int alpha = 0;
    int intensity = 0;
    int maxIntensity = (1 << intensityBits) - 1;
    for (int i = 0; i < entryCount; i++, intensity++) {
        if (intensity > maxIntensity) {
            intensity = 0;
            alpha++;
        }
        int gray = expandTo8Bits(intensity, intensityBits);
        colors[i] = packColor(gray, gray, gray, toGsAlpha(expandTo8Bits(alpha, alphaBits)));
    }
    /* entry 0 is black: opaque, or transparent where the format has an alpha */
    if (alphaBits == 0) {
        colors[0] = 0x80000000;
    } else {
        colors[0] = 0;
    }
    int handle = createClut(entryCount, layout);
    igSmartPointer<igClut> clut = igClut::_instantiateRef();
    clut->loadBuffer(IG_GFX_TEXTURE_FORMAT_RGBA_8888_32, entryCount, (unsigned char *)colors);
    setClut(handle, clut);
    *palette = colors;
    return handle;
}

void igPsx2VisualContext::setTextureRegion(int handle, int iLevel, int offsetX, int offsetY, int width, int height, igImage *image) {

}
}
}
