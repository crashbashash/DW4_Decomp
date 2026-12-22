/* Gives a texture record its defaults: format 7, linear filters, repeat wrapping, no size, images or GS
 * textures, and no colour table. */
void igPsx2TextureRecord::reset() {
    format = 7;
    minFilter = 1;
    magFilter = 1;
    wrapU = 1;
    wrapV = 1;
    clampRegion[0] = 0;
    clampRegion[1] = 0x20;
    clampRegion[2] = 0;
    clampRegion[3] = 0x20;
    source = 0;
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
    unsigned int i;
    image.clear();
    sourceImage.clear();
    i = 0;
    if (mipImages != 0) {
        for (; i < mipCount; i++) {
            mipImages[i].clear();
        }
        Memory_FreeBuffer(mipImages);
    }
    if (buffers != 0) {
        Memory_FreeBuffer(buffers);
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

/* Builds the texture pool, sized by the registry value IG_GFX_VC_TEXTURE_ARRAY_SIZE, and the list of loaded
 * textures, and clears the current-texture state and the stage enables. */
void igPsx2VisualContext::initializeTextures() {
    int textureArraySize;
    igPsx2TexturePool *pool;
    int i;
    textureArraySize = 0x40;
    igGetRegistryValue_Int(g_objectSystem->configRegistry, 4, "IG_GFX_VC_TEXTURE_ARRAY_SIZE", &textureArraySize, 0x40, 0);
    pool = new ((igMemoryPoolView *)this->getListMemoryPool()) igPsx2TexturePool(textureArraySize, "IG_GFX_VC_TEXTURE_ARRAY_SIZE");
    _pTexList = (int)pool;
    _currentTex = -1;
    _iNextFreeTexID = 1;
    i = 0;
    do {
        _texEnable[i] = 0;
        i++;
    } while (i < 16);
    _pTexLoadedList = (Gap::Core::igIntList *)Gap::Core::igIntList::_instantiateFromPool((igMemoryPoolView *)this->getListMemoryPool());
    _pTexLoadedList->release();
}

void igPsx2VisualContext::uninitializeTextures(int keepLists) {
    int index;
    igPsx2TexturePool *pool;
    index = ((igPsx2TexturePool *)_pTexList)->capacity - 1;
    for (; index > -1; index--) {
        if (((igPsx2TexturePool *)_pTexList)->isIndexAllocated(index)) {
            deleteTexture(index);
        }
    }
    if (keepLists != 0) {
        _pTexLoadedList->_count = 0;
        if ((_pTexLoadedList->_count > 0) == false) {
            ((Gap::Core::igDataList *)_pTexLoadedList.p)->setCapacity(0, 4);
        }
    } else {
        pool = (igPsx2TexturePool *)_pTexList;
        delete pool;
        _pTexList = 0;
        _pTexLoadedList = 0;
    }
    if (_iCLUT_A8 != -1) deleteClut(_iCLUT_A8);
    if (_iCLUT_I8 != -1) deleteClut(_iCLUT_I8);
    if (_iCLUT_IA16 != -1) deleteClut(_iCLUT_IA16);
    if (_pCLUT_I8 != 0) {
        Memory_FreeBuffer((void *)_pCLUT_I8);
        _pCLUT_I8 = 0;
    }
    if (_pCLUT_A8 != 0) {
        Memory_FreeBuffer((void *)_pCLUT_A8);
        _pCLUT_A8 = 0;
    }
    if (_pCLUT_IA16 != 0) {
        Memory_FreeBuffer((void *)_pCLUT_IA16);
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
    _frameBufferTexture[0] = (int)p2LoadTexture(0, displayWidth, displayHeight, colorFormat, 1);
    _frameBufferTexture[1] = (int)p2LoadTexture(0, displayWidth, displayHeight, colorFormat, 2);
    _frameBufferTexture[2] = (int)p2LoadTexture(0, displayWidth, displayHeight, depthFormat, 3);
}

void igPsx2VisualContext::freeFrameBufferTextures(int keepTextures) {
    int texture;
    int texture2;
    int texture3;

    if (keepTextures == 0) {
        texture = _frameBufferTexture[0];
        if (texture != 0) {
            p2FreeTexture((P2Texture *)texture);
            _frameBufferTexture[0] = 0;
        }
        texture2 = _frameBufferTexture[1];
        if (texture2 != 0) {
            p2FreeTexture((P2Texture *)texture2);
            _frameBufferTexture[1] = 0;
        }
        texture3 = _frameBufferTexture[2];
        if (texture3 != 0) {
            p2FreeTexture((P2Texture *)texture3);
            _frameBufferTexture[2] = 0;
        }
    }
}

int igPsx2VisualContext::getAvailableTextureMemory(int which) const {
    return 0;
}

void igPsx2VisualContext::setTextureStageState(int stage, bool enable) {
    int n;
    int j;
    if (stage < 15) {
        n = stage;
    } else {
        n = 15;
    }
    if (n < 8) {
        if (_texEnable[n] == enable) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_ENABLE_0 + n) += 1;
        }
    }
    _texEnable[n] = enable;
    if (n > 1) {
        j = n - 1;
    } else {
        j = 0;
    }
    p2CurrentProgram = n;
    p2CurrentGsRegisters = &p2GsRegisterSets[j];
    if (enable) {
        p2EnableCapability(P2_CAP_TEXTURE);
    } else {
        p2DisableCapability(P2_CAP_TEXTURE);
    }
    p2CurrentProgram = 0;
    p2CurrentGsRegisters = p2GsRegisterSets;
}

bool igPsx2VisualContext::getTextureStageState(int stage) const {
    return _texEnable[stage < 15 ? stage : 15];
}

int igPsx2VisualContext::createTexture(int width, int height, IG_GFX_TEXTURE_FORMAT format, IG_GFX_TEXTURE_SOURCE source, unsigned int textureMode) {
    return allocateTexture(width, height, format, source, textureMode, 1);
}

int igPsx2VisualContext::createTexture(int width, int height, IG_GFX_TEXTURE_FORMAT format, IG_GFX_TEXTURE_SOURCE source, unsigned int textureMode, unsigned int imageCount)
{
    return allocateTexture(width, height, format, source, textureMode, imageCount);
}

int igPsx2VisualContext::allocateTexture(int width, int height, int format, int source, unsigned int textureMode, unsigned int imageCount)
{
    igPsx2TexturePool *pool = ((igPsx2TexturePool *)_pTexList);
    int index;
    unsigned int mipLevels;
    igPsx2TextureRecord *entry;
    int i;

    index = pool->getFreeElement();
    if (imageCount == 0) {
        imageCount = 1;
    }
    entry = &((igPsx2TexturePool *)_pTexList)->elements[index];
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
    entry->mipCount = mipLevels > 6 ? 6 : mipLevels;
    entry->mipImages = 0;
    entry->buffers = (int *)((igMemoryPoolView *)getInternalMemoryPool())->malloc(32);
    for (i = 0; i < 8; i++) {
        entry->buffers[i] = 0;
    }
    if (format < 0x10000) {
        g_textureBytesAllocated += (unsigned int)(g_textureFormatBytesPerPixel[format] * (width * height));
    }
    if (format >= 0x10000) {
        g_textureBytesAllocated += (g_indexedTextureFormatNibblesPerPixel[format - 0x10000] * (width * height)) >> 1;
    }
    if (entry->source == 2) {
        entry->image = igImage::_instantiateRef();
        entry->image->setWidth(entry->width);
        entry->image->setHeight(entry->height);
        entry->image->setPixelFormat((IG_GFX_TEXTURE_FORMAT)entry->format);
        entry->image->setData(0, 0);
    }
    if (textureMode == 1 && mipLevels == 0) {
        int size = width < height ? width : height;
        int count = 0;

        while (size >>= 1) {
            count++;
        }
        entry->mipCount = count < 6 ? count : 6;
    }
    if (entry->mipCount != 0) {
        unsigned int mip;

        entry->mipImages = (igSmartPointer<Gap::Gfx::igImage> *)((igMemoryPoolView *)getInternalMemoryPool())->calloc(4, 6);
        for (mip = 0; mip < 6; mip++) {
            entry->mipImages[mip].clear();
        }
    }
    entry->sharedClut = getSharedClut(format, &entry->format);
    if (entry->width < 128 && entry->width < entry->height) {
        if ((unsigned int)entry->format <= 2 || entry->format == 4 || entry->format == 6 || entry->format == 0x10000 ||
            entry->format == 0x10001) {
            entry->width = 128;
        }
    }
    return index;
}

bool igPsx2VisualContext::setTextureComponentSizeIntensityAlpha(int handle, int intensityBits, int alphaBits) {
    return 0;
}
}
}

static inline unsigned int colourBits(unsigned int r, unsigned int g, unsigned int b) {
    if (r != 0) return r;
    if (g != 0) return g;
    return b;
}

namespace Gap {
namespace Gfx {

bool igPsx2VisualContext::setTextureComponentSize(int handle, unsigned int redBits, unsigned int greenBits, unsigned int blueBits, unsigned int alphaBits) {
    igPsx2TextureRecord *entry = &((igPsx2TexturePool *)_pTexList)->elements[handle];
    int kind;
    unsigned int bits;

    entry->redBits = redBits;
    entry->greenBits = greenBits;
    entry->blueBits = blueBits;
    entry->alphaBits = alphaBits;
    if (redBits == 0 && greenBits == 0 && blueBits == 0 && alphaBits != 0) {
        kind = 16;
        bits = alphaBits;
    } else if (alphaBits == 0) {
        if (redBits == 0 || greenBits == 0 || blueBits == 0) {
            kind = 4;
            bits = colourBits(redBits, greenBits, blueBits);
        } else {
            kind = 2;
            bits = redBits + greenBits + blueBits;
        }
    } else {
        if (redBits == 0 || greenBits == 0 || blueBits == 0) {
            kind = 8;
            bits = colourBits(redBits, greenBits, blueBits);
            bits += alphaBits;
        } else {
            kind = 1;
            bits = redBits + greenBits + blueBits + alphaBits;
        }
    }
    switch (kind) {
    case 1:
        if (bits < 9) {
            entry->pixelFormat = 6;
        } else if (bits < 17 && alphaBits < 2) {
            entry->pixelFormat = 7;
        }
        break;
    case 2:
        if (bits == 8) {
            entry->pixelFormat = 5;
        } else if (bits == 32) {
            entry->pixelFormat = 8;
        }
        break;
    case 8:
        if (bits == 8) {
            if (alphaBits == 4) {
                entry->pixelFormat = 2;
            } else if (alphaBits == 2) {
                entry->pixelFormat = 3;
            } else if (alphaBits == 1) {
                entry->pixelFormat = 4;
            }
        }
        break;
    case 4:
        if (bits == 8) {
            entry->pixelFormat = 1;
        } else if (bits == 4) {
            entry->pixelFormat = 0;
        }
        break;
    case 16:
        if (bits == 8) {
            entry->pixelFormat = 10;
        } else if (bits == 4) {
            entry->pixelFormat = 9;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void igPsx2VisualContext::getTextureComponentSizeIntensityAlpha(int handle, int &intensityBits, int &alphaBits, bool &palletized) const {

}

void igPsx2VisualContext::getTextureComponentSize(int handle, int &redBits, int &greenBits, int &blueBits, int &alphaBits, bool &palletized) const {
    igPsx2TextureRecord *entry = &((igPsx2TexturePool *)_pTexList)->elements[handle];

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
    bool clutDirty;
    igPsx2ClutRecord *clut;
    int clutIndex = -1;
    igPsx2TextureRecord *entry;
    bool enabled;
    bool reload;
    int isTarget;

    if (texHandle == -1) {
        p2MarkTextureStage(stage);
        return false;
    }
    entry = &((igPsx2TexturePool *)_pTexList)->elements[texHandle];
    result = true;
    clutDirty = false;
    clut = 0;
    enabled = result;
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
            clut = &((igPsx2ClutPool *)_pClutList)->elements[entry->clut];
            clutIndex = entry->clut;
        } else if (entry->sharedClut >= 0) {
            clut = &((igPsx2ClutPool *)_pClutList)->elements[entry->sharedClut];
            clutIndex = entry->sharedClut;
        }
        if (clut->clut->_clutDirty) {
            clutDirty = true;
        }
    }
    isTarget = entry != 0;
    if (isTarget) {
        isTarget = entry->source == 2;
    }
    reload = false;
    if (isTarget && entry->reload) {
        reload = true;
    }
    if (_currentTex != texHandle || entry->stage != stage || clutDirty || reload) {
        if (reload) {
            entry->reload = false;
            p2SetTextureImage((P2Texture *)entry->buffers[0], (void *)entry->image->_pImage);
        }
        applyTextureState(entry, stage, clut, clutIndex);
        entry->stage = stage;
        _currentTex = texHandle;
        result = p2BindTexture((P2Texture **)entry->buffers, stage, (unsigned char)!_texPageEnable) != 0;
    }
    return result;
}

/* Applies the wrap modes and filters of a texture record to the p2 stage and uploads its colour table, chaining the
 * palette texture into the record's buffers. Returns whether the upload succeeded. */
bool igPsx2VisualContext::applyTextureState(void *texture, int stage, void *palette, int clutHandle)
{
    bool result = true;
    igPsx2TextureRecord *record = (igPsx2TextureRecord *)texture;
    igPsx2ClutRecord *clut = (igPsx2ClutRecord *)palette;
    int registers = stage > 1 ? stage - 1 : 0;

    p2CurrentProgram = stage;
    p2CurrentGsRegisters = &p2GsRegisterSets[registers];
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
        clut->state = 5;
        result = uploadClut(clutHandle);
        if (result) {
            record->buffers[record->bufferIndex] = (int)p2GetImageTexture((p2Image *)clut->image);
            p2SetTexturePalette((P2Texture *)record->buffers[0], (P2Texture *)record->buffers[record->bufferIndex]);
        }
    }
    p2CurrentProgram = 0;
    p2CurrentGsRegisters = &p2GsRegisterSets[0];
    return result;
}

/* Makes the GS textures of a record that has none: level 0 from its image, then each mip level, generated from the
 * level above when the record asked for generated levels (mode bit 0) and taken from mipImages otherwise. */
void igPsx2VisualContext::loadTextureBuffers(igPsx2TextureRecord *entry)
{
    int level = 0;
    int format;
    int count;

    if (Gap::Gfx::igImage::isIndexed((IG_GFX_TEXTURE_FORMAT)entry->format)) {
        format = g_p2IndexedTextureFormats[entry->format - 0x10000];
    } else {
        format = g_p2TextureFormats[entry->format];
    }
    entry->buffers[0] = (int)p2LoadTexture((void *)(entry->image != 0 ? entry->image->_pImage : 0), entry->width, entry->height, format, 0);
    level++;
    count = entry->mipCount;
    if (count != 0) {
        if (entry->mode & 1) {
            int width = entry->width;
            int height = entry->height;
            igSmartPointer<Gap::Gfx::igImage> previous(entry->image, kRetainReference);
            int i;

            for (i = 0; i < count; i++) {
                igSmartPointer<Gap::Gfx::igImage> mip(Gap::Gfx::igImage::_instantiateFromPool((igMemoryPoolView *)this->getImageMemoryPool()));
                int mipFormat;

                mip->reduce(previous);
                entry->mipImages[i] = mip;
                if (Gap::Gfx::igImage::isIndexed((IG_GFX_TEXTURE_FORMAT)entry->format)) {
                    mipFormat = g_p2IndexedTextureFormats[entry->format - 0x10000];
                } else {
                    mipFormat = g_p2TextureFormats[entry->format];
                }
                entry->buffers[level] = (int)p2LoadTexture((void *)mip->_pImage, mip->_px, mip->_py, mipFormat, 0);
                p2ChainTexture((P2Texture *)entry->buffers[0], (P2Texture *)entry->buffers[level]);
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
            entry->mode &= ~1;
        } else {
            unsigned int i;

            for (i = 0; i < entry->mipCount; i++) {
                int mipFormat;
                Gap::Gfx::igImage *mip;

                if (Gap::Gfx::igImage::isIndexed((IG_GFX_TEXTURE_FORMAT)entry->format)) {
                    mipFormat = g_p2IndexedTextureFormats[entry->format - 0x10000];
                } else {
                    mipFormat = g_p2TextureFormats[entry->format];
                }
                mip = entry->mipImages[i];
                entry->buffers[level] = (int)p2LoadTexture((void *)mip->_pImage, mip->_px, mip->_py, mipFormat, 0);
                p2ChainTexture((P2Texture *)entry->buffers[0], (P2Texture *)entry->buffers[level]);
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

void igPsx2VisualContext::unloadTexture(int texHandle) {
    igPsx2TextureRecord *entry = &((igPsx2TexturePool *)_pTexList)->elements[texHandle];
    int i;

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
    if (entry->source == 3) {
        if (entry->buffers[0] != 0) {
            p2FenceUsedTexture((P2Texture *)entry->buffers[0]);
            if (entry->buffer != 0) {
                p2FenceUsedTexture((P2Texture *)entry->buffer);
            }
        }
    } else if (entry->buffers != 0) {
        for (i = 0; i < 8; i++) {
            if (entry->buffers[i] != 0) {
                p2WaitDmaSequence(2, p2GetTextureUploadSequence((P2Texture *)entry->buffers[i]));
                p2FreeTexture((P2Texture *)entry->buffers[i]);
                entry->buffers[i] = 0;
            }
        }
    }
}

void igPsx2VisualContext::deleteTexture(int texHandle)
{
    igPsx2TextureRecord *entry = &((igPsx2TexturePool *)_pTexList)->elements[texHandle];
    igPsx2TexturePool *pool;

    unloadTexture(texHandle);
    if (entry->clut >= 0) {
        igPsx2Clut *clut = (igPsx2Clut *)entry->image->_pClut.p;
        if (clut != 0 && clut->_refCount_ == 0) {
            deleteClut(entry->clut);
            clut->_id = -1;
        }
    }
    if (entry->source == 3 && entry->buffers[0] != 0) {
        p2FreeTexture((P2Texture *)entry->buffers[0]);
        if (entry->buffer != 0) {
            p2FreeTexture((P2Texture *)entry->buffer);
        }
    }
    if (entry->format < 0x10000) {
        g_textureBytesAllocated += -(g_textureFormatBytesPerPixel[entry->format] * (entry->width * entry->height));
    }
    if (entry->format >= 0x10000) {
        g_textureBytesAllocated += (int)-((g_indexedTextureFormatNibblesPerPixel[entry->format - 0x10000] * (entry->width * entry->height)) >> 1);
    }
    entry->releaseImages();
    pool = (igPsx2TexturePool *)_pTexList;
    pool->freeElement(texHandle);
}

bool igPsx2VisualContext::setTextureSource(int handle, igImage *image)
{
    return setTextureSource(handle, image, 0);
}

bool igPsx2VisualContext::setTextureSource(int handle, void *buffer) {
    int format;
    int bytesPerPixel;
    int pixelsPerByte;
    igPsx2TextureRecord *record;

    record = &((igPsx2TexturePool *)_pTexList)->elements[handle];
    if (record->source != 2 || record->buffers == 0) {
        return 0;
    }
    format = record->format;
    bytesPerPixel = 1;
    pixelsPerByte = 1;
    if (format < IG_GFX_TEXTURE_FORMAT_X_8) {
        bytesPerPixel = g_textureFormatBytesPerPixel[format];
    } else if (format == IG_GFX_TEXTURE_FORMAT_X_4) {
        pixelsPerByte = 2;
    }
    record->image->setData(buffer, (bytesPerPixel * (record->width * record->height)) / pixelsPerByte);
    record->reload = 1;
    return 1;
}

/* Gives a texture record its image for one mip level: the image itself, or a copy converted to the record's pixel
 * format, the PS2 component order and the record's size where it differs. Level 0 also takes the image's colour
 * table. */
bool igPsx2VisualContext::setTextureSource(int handle, igImage *image, unsigned int level)
{
    igPsx2TextureRecord *entry = ((igPsx2TexturePool *)_pTexList)->getElement(handle);
    igSmartPointer<igImage> converted((igImage *)0, kRetainReference);

    if (level > 6) {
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
            converted = igImage::_instantiateRefFromPool((igMemoryPoolView *)getImageMemoryPool());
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
            converted = igImage::_instantiateRefFromPool((igMemoryPoolView *)getImageMemoryPool());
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
    entry->state = 0;
    igPsx2Clut *clut = (igPsx2Clut *)entry->image->_pClut.p;
    if (clut != 0) {
        int id = clut->_id;
        if (id == -1) {
            int entryCount = clut->_numEntries;
            int layout = 1;
            if (entry->format == IG_GFX_TEXTURE_FORMAT_X_4) {
                layout = 0;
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
    return textureAt((igPsx2TexturePool *)_pTexList, handle)->sourceImage;
}

bool igPsx2VisualContext::setTextureSource(int handle, int srcHandle) {
    return 0;
}

void igPsx2VisualContext::setTextureMinificationFilter(int handle, IG_GFX_TEXTURE_FILTER filter) {
    if (filter == textureAt((igPsx2TexturePool *)_pTexList, handle)->minFilter) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MINIFICATION_FILTER) += 1;
    }
    textureAt((igPsx2TexturePool *)_pTexList, handle)->minFilter = filter;
    textureAt((igPsx2TexturePool *)_pTexList, handle)->stateChanged = 1;
}

void igPsx2VisualContext::setTextureMagnificationFilter(int handle, IG_GFX_TEXTURE_FILTER filter) {
    if (filter == textureAt((igPsx2TexturePool *)_pTexList, handle)->magFilter) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MAGNIFICATION_FILTER) += 1;
    }
    textureAt((igPsx2TexturePool *)_pTexList, handle)->magFilter = filter;
    textureAt((igPsx2TexturePool *)_pTexList, handle)->stateChanged = 1;
}

IG_GFX_TEXTURE_FILTER igPsx2VisualContext::getTextureMinificationFilter(int handle) const {
    return (IG_GFX_TEXTURE_FILTER)textureAt((igPsx2TexturePool *)_pTexList, handle)->minFilter;
}

IG_GFX_TEXTURE_FILTER igPsx2VisualContext::getTextureMagnificationFilter(int handle) const {
    return (IG_GFX_TEXTURE_FILTER)textureAt((igPsx2TexturePool *)_pTexList, handle)->magFilter;
}

void igPsx2VisualContext::setTextureAddressingMode(int handle, IG_GFX_TEXTURE_WRAP wrapU, IG_GFX_TEXTURE_WRAP wrapV) {
    if (wrapU == textureAt((igPsx2TexturePool *)_pTexList, handle)->wrapU) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_CLAMP_U) += 1;
    }
    if (wrapV == textureAt((igPsx2TexturePool *)_pTexList, handle)->wrapV) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_CLAMP_V) += 1;
    }
    textureAt((igPsx2TexturePool *)_pTexList, handle)->wrapU = wrapU;
    textureAt((igPsx2TexturePool *)_pTexList, handle)->wrapV = wrapV;
    textureAt((igPsx2TexturePool *)_pTexList, handle)->stateChanged = 1;
}

void igPsx2VisualContext::getTextureAddressingMode(int handle, IG_GFX_TEXTURE_WRAP &wrapU, IG_GFX_TEXTURE_WRAP &wrapV) const {
    wrapU = (IG_GFX_TEXTURE_WRAP)textureAt((igPsx2TexturePool *)_pTexList, handle)->wrapU;
    wrapV = (IG_GFX_TEXTURE_WRAP)textureAt((igPsx2TexturePool *)_pTexList, handle)->wrapV;
}

/* Gives every stage the default function (1) and coordinate source (0). */
void igPsx2VisualContext::resetTextureStages() {
    for (int i = 0; i < 16; i++) {
        _texStageFunc[i] = 1;
        _texCoordSource[i] = 0;
    }
}

void igPsx2VisualContext::setTextureMatrixProjectiveState(int stage, unsigned char enable) {
    if (stage < 8) {
        if (_currentTextureProjectiveState[stage] == enable) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_0 + stage) = redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_PROJECTIVE_STATE_0 + stage) + 1;
        }
    }
    _currentTextureProjectiveState[stage] = enable;
    if (stage == 0) {
        if (enable) {
            p2EnableCapability(0x1A);
            return;
        }
        p2DisableCapability(0x1A);
    }
}

unsigned char igPsx2VisualContext::getTextureMatrixProjectiveState(int stage) {
    return _currentTextureProjectiveState[stage];
}

void igPsx2VisualContext::setTextureStageFunc(int stage, int func) {
    int registers;
    stage = stage < 15 ? stage : 15;
    if (stage < 8) {
        if (_texStageFunc[stage] == func) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_0 + stage) += 1;
        }
    }
    _texStageFunc[stage] = func;
    registers = stage > 1 ? stage - 1 : 0;
    p2CurrentProgram = stage;
    p2CurrentGsRegisters = &p2GsRegisterSets[registers];
    p2SetTextureFunction(g_p2TextureFunctions[func]);
    p2CurrentProgram = 0;
    p2CurrentGsRegisters = p2GsRegisterSets;
}

void igPsx2VisualContext::setTextureFuncAndColorComponent(int function, unsigned char colorComponent) {
    setTextureStageFuncAndColorComponent(0, function, colorComponent);
}

void igPsx2VisualContext::setTextureStageFuncAndColorComponent(int stage, int function, unsigned char colorComponent) {
    int n;
    int j;

    if (stage < 15) {
        n = stage;
    } else {
        n = 15;
    }
    if (n < 8) {
        if (_texStageFunc[n] == function) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_STAGE_FUNCTION_0 + n) += 1;
        }
    }
    _texStageFunc[n] = function;
    if (n > 1) {
        j = n - 1;
    } else {
        j = 0;
    }
    p2CurrentProgram = n;
    p2CurrentGsRegisters = &p2GsRegisterSets[j];
    _bTextureColorComponent = colorComponent;
    p2SetTextureFunctionAndAlpha(g_p2TextureFunctions[function], colorComponent);
    p2CurrentProgram = 0;
    p2CurrentGsRegisters = p2GsRegisterSets;
}

int igPsx2VisualContext::getTextureStageFunc(int stage) const {
    return _texStageFunc[stage < 15 ? stage : 15];
}

void igPsx2VisualContext::setTextureStageCoordSource(int stage, IG_GFX_TEXTURE_COORD_SOURCE source, int coordIndex) {
    int i;
    stage = stage < 15 ? stage : 15;
    if (stage < 8) {
        if (_texCoordSource[stage] == source) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_SOURCE_0 + stage) += 1;
        }
        if (_texCoordIndex[stage] == coordIndex) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_COORD_INDEX_0 + stage) += 1;
        }
    }
    _texCoordSource[stage] = source;
    _texCoordIndex[stage] = coordIndex;
    if (stage > 1) {
        i = stage - 1;
    } else {
        i = 0;
    }
    p2CurrentProgram = stage;
    p2CurrentGsRegisters = &p2GsRegisterSets[i];
    switch (source) {
    case 0:
        p2DisableCapability(P2_CAP_TEXTURE_COMBINE);
        break;
    case 2:
        p2EnableCapability(P2_CAP_TEXTURE_COMBINE);
        p2SetTextureCombineMode(1);
        break;
    case 1:
        p2EnableCapability(P2_CAP_TEXTURE_COMBINE);
        p2SetTextureCombineMode(0);
        break;
    case 3:
        p2EnableCapability(P2_CAP_TEXTURE_COMBINE);
        p2SetTextureCombineMode(3);
        break;
    case 5:
        p2EnableCapability(P2_CAP_TEXTURE_COMBINE);
        p2SetTextureCombineMode(2);
        break;
    }
    p2CurrentProgram = 0;
    p2CurrentGsRegisters = &p2GsRegisterSets[0];
}

/* The base is kept in its own local rather than written back into the parameter; otherwise the add
 * is emitted with the operands swapped. */
void igPsx2VisualContext::getTextureStageCoordSource(int stage, IG_GFX_TEXTURE_COORD_SOURCE &source, int &coordIndex) const {
    int i = stage < 15 ? stage : 15;
    source = (IG_GFX_TEXTURE_COORD_SOURCE)_texCoordSource[i];
    coordIndex = _texCoordIndex[i];
}

/* The shared colour table of an 8-bit intensity or alpha format: made on first use, its handle returned and the
 * palette kept in the context; *p2Format receives the GS format the texture is uploaded as. */
int igPsx2VisualContext::getSharedClut(int format, int *p2Format) {
    int palette = 0;
    int r = -1;
    switch (format) {
    case 0:
        if (_iCLUT_I8 == -1) {
            _iCLUT_I8 = createSharedClut(0, 8, &palette);
            _pCLUT_I8 = palette;
        }
        r = _iCLUT_I8;
        *p2Format = 0x10000;
        break;
    case 1:
        if (_iCLUT_A8 == -1) {
            _iCLUT_A8 = createSharedClut(8, 0, &palette);
            _pCLUT_A8 = palette;
        }
        r = _iCLUT_A8;
        *p2Format = 0x10000;
        break;
    case 3:
    case 2:
        if (_iCLUT_IA16 == -1) {
            _iCLUT_IA16 = createSharedClut(4, 4, &palette);
            _pCLUT_IA16 = palette;
        }
        *p2Format = 0x10000;
        r = _iCLUT_IA16;
        break;
    case 9:
        *p2Format = 7;
        break;
    case 10:
        *p2Format = 8;
        break;
    }
    return r;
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
int igPsx2VisualContext::createSharedClut(int alphaBits, const int intensityBits, int *palette) {
    int entryCount;
    int layout;
    if (alphaBits + intensityBits >= 8) {
        entryCount = 256;
        layout = 1;
    } else {
        entryCount = 16;
        layout = 0;
    }
    int *colors = (int *)((igMemoryPoolView *)getDriverDataMemoryPool())->mallocAligned(entryCount * 4, 16);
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
    if (alphaBits == 0) {
        colors[0] = 0x80000000;
    } else {
        colors[0] = 0;
    }
    int handle = createClut(entryCount, layout);
    igSmartPointer<igClut> clut(igClut::_instantiateFromPool(0), AdoptReference());
    clut->loadBuffer(IG_GFX_TEXTURE_FORMAT_RGBA_8888_32, entryCount, (unsigned char *)colors);
    setClut(handle, clut);
    *palette = (int)colors;
    return handle;
}

void igPsx2VisualContext::setTextureRegion(int handle, int iLevel, int offsetX, int offsetY, int width, int height, igImage *image) {

}
}
}
