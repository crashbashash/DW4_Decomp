/* The GS takes alpha 0x80 as opaque: a colour's alpha is halved for it, 0xFF up to 0x80, and doubled when it is read back. */
static inline unsigned int halveColorAlpha(unsigned int abgr) {
    return (abgr & 0xFFFFFF) | (((abgr >> 1) & 0x7F000000) + (abgr & 0x01000000));
}

static inline unsigned int doubleColorAlpha(unsigned int abgr) {
    unsigned int half = (abgr & 0x80000000) >> 7;
    return (abgr & 0xFFFFFF) | (half + ((abgr & 0xFF000000) - half) * 2);
}

namespace Gap {
namespace Gfx {

/* Builds the render-destination pool, sized by the registry value IG_GFX_VC_RD_ARRAY_SIZE, with no destination
 * current. */
void igPsx2VisualContext::initializeRenderDestinations() {
    int destinationCount = 4;
    igGetRegistryValue(ArkCore->getRegistry(), igRegistry::SECTION_GFX, "IG_GFX_VC_RD_ARRAY_SIZE", destinationCount, 4);
    igPsx2RenderDestinationPool *pool = new (getListMemoryPool()) igPsx2RenderDestinationPool(destinationCount, "IG_GFX_VC_RD_ARRAY_SIZE");
    _pBufList = pool;
    _currentBuf = -1;
}

void igPsx2VisualContext::uninitializeRenderDestinations(int keepPool) {
    int handle = _pBufList->capacity - 1;
    for (; handle > -1; handle--) {
        if (_pBufList->isIndexAllocated(handle)) {
            /* matching construct: through the word the pool's capacity is read again, as in retail; without the cast
             * the test's value is kept, 8 bytes less */
            ((igPsx2RenderDestinationPool *)(int)_pBufList)->freeElement(handle);
        }
    }
    if (keepPool == 0) {
        igPsx2RenderDestinationPool *pool = _pBufList;
        delete pool;
        _pBufList = 0;
    }
    _currentBuf = -1;
}
}
}

/* The destination a handle names, addressed in bytes from the pool's element array. */
static inline igPsx2RenderDestination *destinationAt(igPsx2RenderDestinationPool *pool, int handle) {
    return (igPsx2RenderDestination *)((int)pool->elements + handle * sizeof(igPsx2RenderDestination));
}

/* A word of a destination read through the pool as an igDataList: the element array's address plus a byte offset
 * (the compiler's address arithmetic differs from indexing the typed element array). */
static inline int *destinationWord(igDataList *pool, int handle, int field) {
    return (int *)(pool->_data + handle * (int)sizeof(igPsx2RenderDestination) + field);
}

namespace Gap {
namespace Gfx {

int igPsx2VisualContext::createRenderDestination(igRenderDestinationFormat *pFormat) {
    int handle = _pBufList->getFreeElement();
    igPsx2RenderDestination *destination = _pBufList->elements + handle;
    destination->type = pFormat->_iType;
    destination->width = pFormat->_iWidth;
    destination->height = pFormat->_iHeight;
    destination->colorBitsPerPixel = pFormat->_iColorBitsPerPixel;
    destination->alphaBitsPerPixel = pFormat->_iAlphaBitsPerPixel;
    destination->depthBitsPerPixel = pFormat->_iDepthBitsPerPixel;
    destination->stencilBitsPerPixel = pFormat->_iStencilBitsPerPixel;
    destination->pixelAspectRatio = pFormat->_fPixelAspectRatio;
    destination->colorTarget = 0;
    destination->depthTarget = 0;
    destination->textureHandle = -1;
    _currentBuf = handle;
    return handle;
}

void igPsx2VisualContext::deleteRenderDestination(int handle) {
    igPsx2RenderDestinationPool *pool = _pBufList;
    /* matching construct: the record's address in bytes from the element array, as the getters read it; indexing the
     * array computes the offset before the registers are saved */
    int textureHandle = *destinationWord((igDataList *)pool, handle, offsetof(igPsx2RenderDestination, textureHandle));
    if (-1 < textureHandle) {
        deleteTexture(textureHandle);
    }
    igPsx2RenderDestinationPool *current = _pBufList;
    current->freeElement(handle);
}

void igPsx2VisualContext::setRenderDestination(int iHandle, int unused) {
    igPsx2RenderDestination *destinations = _pBufList->elements;
    igPsx2RenderDestination *destination = destinations + iHandle;
    igPsx2RenderDestination *current = destinations + _currentBuf;
    int type = destination->type;
    if (type != IG_GFX_RENDERDESTINATION_TEXTURE && current->type == IG_GFX_RENDERDESTINATION_TEXTURE) {
        p2RestoreRenderTarget();
        p2SetViewport(_iViewportX, _iViewportY, _iViewportW, _iViewportH, 1.0f - _viewportNear, 1.0f - _viewportFar);
    } else if (type == IG_GFX_RENDERDESTINATION_TEXTURE) {
        p2SetRenderTarget(destination->colorTarget, destination->depthTarget);
        p2SetViewport(0, 0, destination->width, destination->height, 1.0f - _viewportNear, 1.0f - _viewportFar);
    }
    _currentBuf = iHandle;
    updateScissor();
    if (destination->depthBitsPerPixel <= 0) {
        setDepthTestState(false);
    } else {
        setDepthTestState(true);
    }
}

void igPsx2VisualContext::setRenderDestination(int iHandle, int *piTex, int unused) {
    int format;
    igPsx2TextureRecord *tex;
    int colorFormat;
    igPsx2RenderDestination *buf = &_pBufList->elements[iHandle];
    tex = 0;
    int index = *piTex;
    bool create = false;
    if (index == -1) {
        create = true;
    } else {
        tex = &_pTexList->elements[index];
        if (*tex->buffers == 0) {
            create = true;
        }
    }
    if (create) {
        switch (buf->colorBitsPerPixel) {
        case 16:
        case 15:
            colorFormat = P2_TEXTURE_FORMAT_CT16S;
            format = IG_GFX_TEXTURE_FORMAT_RGBA_5551_16;
            break;
        case 24:
            if (buf->alphaBitsPerPixel == 0) {
                colorFormat = P2_TEXTURE_FORMAT_CT24;
                format = IG_GFX_TEXTURE_FORMAT_RGB_888_24;
            } else {
                colorFormat = P2_TEXTURE_FORMAT_CT32;
                format = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
            }
            break;
        case 7:
        case 8:
        default:
            colorFormat = P2_TEXTURE_FORMAT_CT32;
            format = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
            break;
        }
        if (index == -1) {
            *piTex = allocateTexture(buf->width, buf->height, format, IG_GFX_TEXTURE_SOURCE_BUFFER, IG_GFX_TEXTURE_MODE_NONE, 1);
            buf->textureHandle = *piTex;
            tex = &_pTexList->elements[*piTex];
        }
        if (buf->colorTarget != 0) {
            unloadTexture(buf->textureHandle);
        }
        if (buf->depthBitsPerPixel > 0) {
            int depthFormat;
            switch (buf->depthBitsPerPixel) {
            case 16:
            default:
                depthFormat = P2_TEXTURE_FORMAT_Z16S;
                break;
            case 24:
                depthFormat = P2_TEXTURE_FORMAT_Z24;
                break;
            case 32:
                depthFormat = P2_TEXTURE_FORMAT_Z32;
                break;
            }
            buf->depthTarget = p2LoadTexture(0, buf->width, buf->height, depthFormat, P2_TEXTURE_SOURCE_IMAGE);
        }
        buf->colorTarget = p2LoadTexture(0, buf->width, buf->height, colorFormat, P2_TEXTURE_SOURCE_IMAGE);
        if (buf->colorTarget != 0) {
            *tex->buffers = buf->colorTarget;
            tex->buffer = buf->depthTarget;
            tex->state = TEXTURE_IS_TARGET;
        } else {
            deleteTexture(*piTex);
            *piTex = -1;
            return;
        }
    }
    p2SetRenderTarget(buf->colorTarget, buf->depthTarget);
    _currentBuf = iHandle;
    p2SetViewport(0, 0, buf->width, buf->height, 1.0f - _viewportNear, 1.0f - _viewportFar);
    updateScissor();
    if (buf->depthBitsPerPixel <= 0) {
        setDepthTestState(false);
    } else {
        setDepthTestState(true);
    }
}

void igPsx2VisualContext::getRenderDestinationSize(int iHandle, int &piWidth, int &piHeight) const {
    piWidth = destinationAt(_pBufList, iHandle)->width;
    piHeight = destinationAt(_pBufList, iHandle)->height;
}

bool igPsx2VisualContext::setRenderDestinationSize(int iHandle, int iWidth, int iHeight) {
    destinationAt(_pBufList, iHandle)->width = iWidth;
    destinationAt(_pBufList, iHandle)->height = iHeight;
    return true;
}

int igPsx2VisualContext::getCurrentRenderDestination() const {
    return _currentBuf;
}

IG_GFX_RENDERDESTINATION_TYPE igPsx2VisualContext::getRenderDestinationType(int iHandle) const {
    return (IG_GFX_RENDERDESTINATION_TYPE)*destinationWord((igDataList *)_pBufList, iHandle, offsetof(igPsx2RenderDestination, type));
}

/* Clears a buffer with one sprite as wide as the buffer, or with several as wide as a page of the GS's memory. */
void igPsx2VisualContext::setClearType(IG_GFX_CLEARRENDERDESTINATION_TYPE_PSX2 type) {
    if (type == IG_GFX_CLEARRENDERDESTINATION_MULTIPLE_PSX2) {
        p2SetClearWidth(P2_GS_PAGE_PIXELS);
        return;
    }
    p2SetClearWidth(0);
}

void igPsx2VisualContext::clearRenderDestination(unsigned int which) {
    int buffers = 0;
    if (which & IG_GFX_RENDER_BUFFER_BITS_COLOR) {
        buffers |= P2_CLEAR_COLOUR;
    }
    if (which & IG_GFX_RENDER_BUFFER_BITS_DEPTH) {
        buffers |= P2_CLEAR_DEPTH;
    }
    /* matching construct: retail loads the clear depth before the clear colour; the fields read as raw words do that,
     * the fields themselves the reverse */
    p2Clear(buffers, *(int *)&_uiClearColor, *(int *)&_uiClearDepth);
}

bool igPsx2VisualContext::copyRenderDestinationToTexture(int srcHandle, int hTexture, int srcX, int srcY, int width, int height, int destX, int destY) {
    igPsx2RenderDestination *source = &_pBufList->elements[srcHandle];
    igPsx2TextureRecord *texture = &_pTexList->elements[hTexture];
    if (*texture->buffers == 0) {
        *texture->buffers = p2LoadTexture(0, texture->width, texture->height, igPsx2TextureFormat_GetP2Format(texture->format), P2_TEXTURE_SOURCE_IMAGE);
    }
    if (destX == -1 || destY == -1) {
        if (_textureStateFilter) {
            int filter = (_textureMagFilter << 0x10) | _textureMinFilter;
            if (_currentTextureFilter[0] != filter) {
                _currentTextureFilter[0] = filter;
                p2SetTextureFilter(g_p2TextureFilters[_textureMagFilter], g_p2TextureFilters[_textureMinFilter]);
            }
        }
        p2DrawFramebufferToTexture(source->colorTarget, *texture->buffers, srcX, srcY, width,
                                   height, 0);
    } else if (source->type == IG_GFX_RENDERDESTINATION_TEXTURE) {
        p2CopyTexture(source->colorTarget, srcX, srcY, *texture->buffers, destX, destY, width, height);
    } else {
        p2CopyFramebufferToTexture(*texture->buffers, srcX, srcY, destX, destY, width, height, 0);
    }
    texture->state = TEXTURE_COPIED_INTO;
    return true;
}

bool igPsx2VisualContext::copyRenderDestinationToMemory(int srcHandle, igImage *destImage, int srcX, int srcY, int width, int height) {
    return readRenderDestination(srcHandle, destImage, srcX, srcY, width, height, 0);
}

/* Reads the width x height region at (x, y) of render destination `handle` into `image`: into the image's own
 * memory when it is 16-byte aligned and sized, else through a temporary buffer from the image memory pool. */
bool igPsx2VisualContext::readRenderDestination(int handle, igImage *image, int x, int y, int width, int height, int *finish) {
    void *pixels;
    igPsx2RenderDestination *destination = &_pBufList->elements[handle];
    pixels = image->_pImage;
    bool allocated = false;
    int format;
    if (pixels == 0 || image->_imageSize < 0 || ((int)pixels & 15) != 0) {
        pixels = this->getImageMemoryPool()->mallocAligned(width * height * 4, 16);
        allocated = true;
    }
    if (destination->type == IG_GFX_RENDERDESTINATION_TEXTURE) {
        p2ReadTexture(x, y, width, height, destination->colorTarget, pixels, finish);
        format = _pTexList->elements[destination->textureHandle].format;
    } else {
        p2ReadBuffer(x, y, width, height, P2_READ_BACK_BUFFER, pixels, finish);
        if (destination->colorBitsPerPixel == 32) {
            format = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
        } else if (destination->colorBitsPerPixel == 24) {
            if (destination->alphaBitsPerPixel) {
                format = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
            } else {
                format = IG_GFX_TEXTURE_FORMAT_RGB_888_24;
            }
        } else if (destination->colorBitsPerPixel == 15 || destination->colorBitsPerPixel == 16) {
            format = IG_GFX_TEXTURE_FORMAT_RGBA_5551_16;
        } else {
            format = IG_GFX_TEXTURE_FORMAT_RGBA_8888_32;
        }
    }
    if (allocated) {
        image->load(pixels, (IG_GFX_TEXTURE_FORMAT)format, IG_GFX_IMAGE_ORDER_DEFAULT, width, height);
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)pixels);
    } else {
        image->load(pixels, (IG_GFX_TEXTURE_FORMAT)format, width, height);
    }
    return true;
}

void igPsx2VisualContext::setViewport(int x, int y, int w, int h, float nearZ, float farZ) {
    _iViewportX = x;
    _iViewportY = y;
    _iViewportW = w;
    _iViewportH = h;
    _viewportNear = nearZ;
    _viewportFar = farZ;
    if (_scissorType == IG_GFX_SCISSOR_TYPE_EQUALS_VIEWPORT) {
        updateScissor();
    }
    p2SetViewport(x, y, w, h, 1.0f - _viewportNear, 1.0f - _viewportFar);
}

void igPsx2VisualContext::getViewport(int &x, int &y, int &w, int &h) const {
    x = _iViewportX;
    y = _iViewportY;
    w = _iViewportW;
    h = _iViewportH;
}

void igPsx2VisualContext::getViewport(int &x, int &y, int &w, int &h, float &nearZ, float &farZ) const {
    x = _iViewportX;
    y = _iViewportY;
    w = _iViewportW;
    h = _iViewportH;
    nearZ = _viewportNear;
    farZ = _viewportFar;
}

void igPsx2VisualContext::setClearColor(const igVec4f &rgba) {
    _clearColor.set(rgba);
    int green = (unsigned int)(255.0f * _clearColor.vec[1]) << 8;
    _uiClearColor = ((unsigned int)(255.0f * (128.0f * _clearColor.vec[3] / 255.0f)) << 24)
        + (((unsigned int)(255.0f * _clearColor.vec[2]) << 16) + ((unsigned int)(255.0f * _clearColor.vec[0]) + green));
}

void igPsx2VisualContext::setClearColor(unsigned int color) {
    _uiClearColor = halveColorAlpha(color);
}

unsigned igPsx2VisualContext::getClearColor() const {
    return doubleColorAlpha(_uiClearColor);
}

void igPsx2VisualContext::getClearColor(igVec4f &abgr) const {
    abgr.unpackColor(IG_MATH_COLORSPACE_FORMAT_RGBA, _uiClearColor);
}

/* Sets the depth p2Clear writes, 0 to 1 here and 0 to 2^31 there. The depths in the buffer are turned round, the
 * nearest is the greatest, because the GS has no test for less (g_p2DepthFunctions); so the clear depth is too. With
 * the tests from IG_GFX_DEPTH_TEST_FUNCTION_GREATER on it is taken as it is. */
void igPsx2VisualContext::setClearDepth(float val) {
    _clearDepth = val;
    if (_depthTestFunc & DEPTH_TEST_FROM_GREATER) {
        _uiClearDepth = (unsigned)(GREATEST_CLEAR_DEPTH * _clearDepth);
        return;
    }
    _uiClearDepth = (unsigned)(GREATEST_CLEAR_DEPTH * (1.0f - _clearDepth));
}

float igPsx2VisualContext::getClearDepth() const {
    return _clearDepth;
}

void igPsx2VisualContext::setClearStencil(unsigned int val) {
    _clearStencil = val;
}

unsigned igPsx2VisualContext::getClearStencil() const {
    return _clearStencil;
}

int igPsx2VisualContext::getColorBitsPerPixel(int iHandle) const {
    return *destinationWord((igDataList *)_pBufList, iHandle, offsetof(igPsx2RenderDestination, colorBitsPerPixel));
}

int igPsx2VisualContext::getAlphaBitsPerPixel(int iHandle) const {
    return *destinationWord((igDataList *)_pBufList, iHandle, offsetof(igPsx2RenderDestination, alphaBitsPerPixel));
}

int igPsx2VisualContext::getDepthBitsPerPixel(int iHandle) const {
    return *destinationWord((igDataList *)_pBufList, iHandle, offsetof(igPsx2RenderDestination, depthBitsPerPixel));
}

int igPsx2VisualContext::getStencilBitsPerPixel(int iHandle) const {
    return *destinationWord((igDataList *)_pBufList, iHandle, offsetof(igPsx2RenderDestination, stencilBitsPerPixel));
}

float igPsx2VisualContext::getPixelAspectRatio(int iHandle) const {
    return *(float *)destinationWord((igDataList *)_pBufList, iHandle, offsetof(igPsx2RenderDestination, pixelAspectRatio));
}
}
}

/* A rectangle side limited to what remains of the destination, at least one pixel. */
static inline int clampExtent(int limit, int remaining) {
    if (MIN(limit, remaining) > 1) return MIN(limit, remaining);
    return true;
}

/* A rectangle origin limited to the destination's size. */
static inline int clampOrigin(int limit, int size) {
    if (MIN(limit, size) > 0) return MIN(limit, size);
    return 0;
}

static inline void setClippedScissor(const igPsx2RenderDestination *destination, const int &left, const int &top, const int &w, const int &h) {
    int y = top;
    int height = destination->height;
    int clippedHeight = clampExtent(h, height - y);
    int x = left;
    int width = destination->width;
    int clippedWidth = clampExtent(w, width - x);
    y = clampOrigin(y, height);
    x = clampOrigin(x, width);
    p2SetScissor(x, y, clippedWidth, clippedHeight);
}

namespace Gap {
namespace Gfx {

/* Sets the GS scissor to the viewport (scissor type 0) or the scissor rectangle, clipped to the current
 * render destination. */
void igPsx2VisualContext::updateScissor() {
    igPsx2RenderDestination *destination = _pBufList->elements + _currentBuf;
    if (destination != 0) {
        if (_scissorType == IG_GFX_SCISSOR_TYPE_EQUALS_VIEWPORT) {
            setClippedScissor(destination, _iViewportX, _iViewportY, _iViewportW, _iViewportH);
        } else {
            setClippedScissor(destination, _scissorX, _scissorY, _scissorW, _scissorH);
        }
    }
}

void igPsx2VisualContext::setScissor(int x, int y, int w, int h) {
    _scissorX = x;
    _scissorY = y;
    _scissorW = w;
    _scissorH = h;
    if (_scissorType == IG_GFX_SCISSOR_TYPE_INDEPENDENT) {
        updateScissor();
    }
}

void igPsx2VisualContext::getScissor(int &x, int &y, int &w, int &h) const {
    x = _scissorX;
    y = _scissorY;
    w = _scissorW;
    h = _scissorH;
}

void igPsx2VisualContext::setScissorType(IG_GFX_SCISSOR_TYPE type) {
    _scissorType = type;
    updateScissor();
}
}
}
