namespace Gap {
namespace Gfx {

/* Builds the render-destination pool, sized by the registry value IG_GFX_VC_RD_ARRAY_SIZE, with no destination
 * current. */
void igPsx2VisualContext::initializeRenderDestinations() {
    int destinationCount;
    igPsx2RenderDestinationPool *pool;
    destinationCount = 4;
    igGetRegistryValue_Int(g_objectSystem->configRegistry, 4, "IG_GFX_VC_RD_ARRAY_SIZE", &destinationCount, 4, 0);
    pool = new ((igMemoryPoolView *)getListMemoryPool()) igPsx2RenderDestinationPool(destinationCount, "IG_GFX_VC_RD_ARRAY_SIZE");
    _pBufList = (int)pool;
    _currentBuf = -1;
}

void igPsx2VisualContext::uninitializeRenderDestinations(int keepPool) {
    int handle;
    igPsx2RenderDestinationPool *pool;
    handle = ((igPsx2RenderDestinationPool *)_pBufList)->capacity - 1;
    for (; handle > -1; handle--) {
        if (((igPsx2RenderDestinationPool *)_pBufList)->isIndexAllocated(handle)) {
            ((igPsx2RenderDestinationPool *)_pBufList)->freeElement(handle);
        }
    }
    if (keepPool == 0) {
        pool = (igPsx2RenderDestinationPool *)_pBufList;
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
static inline int *destinationWord(::igDataList *pool, int handle, int field) {
    return (int *)(pool->_data + handle * (int)sizeof(igPsx2RenderDestination) + field);
}

namespace Gap {
namespace Gfx {

int igPsx2VisualContext::createRenderDestination(igRenderDestinationFormat *pFormat) {
    igPsx2RenderDestination *destination;
    int handle;
    handle = ((igPsx2RenderDestinationPool *)_pBufList)->getFreeElement();
    destination = ((igPsx2RenderDestinationPool *)_pBufList)->elements + handle;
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
    int textureHandle;
    igPsx2RenderDestinationPool *pool;
    igPsx2RenderDestinationPool *current;

    pool = (igPsx2RenderDestinationPool *)_pBufList;
    /* matching construct: the record's address in bytes from the element array, as the getters read it; indexing the
     * array computes the offset before the registers are saved */
    textureHandle = *destinationWord((::igDataList *)pool, handle, offsetof(igPsx2RenderDestination, textureHandle));
    if (-1 < textureHandle) {
        deleteTexture(textureHandle);
    }
    current = (igPsx2RenderDestinationPool *)_pBufList;
    current->freeElement(handle);
}

void igPsx2VisualContext::setRenderDestination(int iHandle, int unused) {
    igPsx2RenderDestination *destinations;
    igPsx2RenderDestination *destination;
    igPsx2RenderDestination *current;
    int type;
    destinations = ((igPsx2RenderDestinationPool *)_pBufList)->elements;
    destination = destinations + iHandle;
    current = destinations + _currentBuf;
    type = destination->type;
    if (type != 2 && current->type == 2) {
        p2RestoreRenderTarget();
        p2SetViewport(_iViewportX, _iViewportY, _iViewportW, _iViewportH, 1.0f - _viewportNear, 1.0f - _viewportFar);
    } else if (type == 2) {
        p2SetRenderTarget((P2Texture *)destination->colorTarget, (P2Texture *)destination->depthTarget);
        p2SetViewport(0, 0, destination->width, destination->height, 1.0f - _viewportNear, 1.0f - _viewportFar);
    }
    _currentBuf = iHandle;
    updateScissor();
    if (destination->depthBitsPerPixel <= 0) {
        setDepthTestState(false);
        return;
    }
    setDepthTestState(true);
}

void igPsx2VisualContext::setRenderDestination(int iHandle, int *piTex, int unused) {
    int index;
    int format;
    bool create;
    igPsx2TextureRecord *tex;
    int colorFormat;
    igPsx2RenderDestination *buf;
    buf = &((igPsx2RenderDestinationPool *)_pBufList)->elements[iHandle];
    tex = 0;
    index = *piTex;
    create = false;
    if (index == -1) {
        create = true;
    } else {
        tex = &((igPsx2TexturePool *)_pTexList)->elements[index];
        if (*tex->buffers == 0) {
            create = true;
        }
    }
    if (create) {
        switch (buf->colorBitsPerPixel) {
        case 16:
        case 15:
            colorFormat = 3;
            format = 8;
            break;
        case 24:
            if (buf->alphaBitsPerPixel == 0) {
                colorFormat = 1;
                format = 5;
            } else {
                colorFormat = 0;
                format = 7;
            }
            break;
        case 7:
        case 8:
        default:
            colorFormat = 0;
            format = 7;
            break;
        }
        if (index == -1) {
            *piTex = allocateTexture(buf->width, buf->height, format, 3, 0, 1);
            buf->textureHandle = *piTex;
            tex = &((igPsx2TexturePool *)_pTexList)->elements[*piTex];
        }
        if (buf->colorTarget != 0) {
            unloadTexture(buf->textureHandle);
        }
        if (buf->depthBitsPerPixel > 0) {
            int depthFormat;
            switch (buf->depthBitsPerPixel) {
            case 16:
            default:
                depthFormat = 12;
                break;
            case 24:
                depthFormat = 10;
                break;
            case 32:
                depthFormat = 9;
                break;
            }
            buf->depthTarget = (int)p2LoadTexture(0, buf->width, buf->height, depthFormat, 0);
        }
        buf->colorTarget = (int)p2LoadTexture(0, buf->width, buf->height, colorFormat, 0);
        if (buf->colorTarget != 0) {
            *tex->buffers = buf->colorTarget;
            tex->buffer = buf->depthTarget;
            tex->state = 2;
        } else {
            deleteTexture(*piTex);
            *piTex = -1;
            return;
        }
    }
    p2SetRenderTarget((P2Texture *)buf->colorTarget, (P2Texture *)buf->depthTarget);
    _currentBuf = iHandle;
    p2SetViewport(0, 0, buf->width, buf->height, 1.0f - _viewportNear, 1.0f - _viewportFar);
    updateScissor();
    if (buf->depthBitsPerPixel <= 0) {
        setDepthTestState(false);
        return;
    }
    setDepthTestState(true);
}

void igPsx2VisualContext::getRenderDestinationSize(int iHandle, int &piWidth, int &piHeight) const {
    piWidth = destinationAt((igPsx2RenderDestinationPool *)_pBufList, iHandle)->width;
    piHeight = destinationAt((igPsx2RenderDestinationPool *)_pBufList, iHandle)->height;
}

bool igPsx2VisualContext::setRenderDestinationSize(int iHandle, int iWidth, int iHeight) {
    destinationAt((igPsx2RenderDestinationPool *)_pBufList, iHandle)->width = iWidth;
    destinationAt((igPsx2RenderDestinationPool *)_pBufList, iHandle)->height = iHeight;
    return 1;
}

int igPsx2VisualContext::getCurrentRenderDestination() const {
    return _currentBuf;
}

IG_GFX_RENDERDESTINATION_TYPE igPsx2VisualContext::getRenderDestinationType(int iHandle) const {
    return (IG_GFX_RENDERDESTINATION_TYPE)*destinationWord((::igDataList *)_pBufList, iHandle, offsetof(igPsx2RenderDestination, type));
}

void igPsx2VisualContext::setClearType(int type) {
    if (type == IG_GFX_CLEARRENDERDESTINATION_MULTIPLE_PSX2) {
        p2SetClearWidth(64);
        return;
    }
    p2SetClearWidth(0);
}

void igPsx2VisualContext::clearRenderDestination(unsigned int which) {
    int buffers;

    buffers = 0;
    if (which & 1) {
        buffers |= 1;
    }
    if (which & 2) {
        buffers |= 2;
    }
    /* matching construct: retail loads the clear depth before the clear colour; the fields read as raw words do that,
     * the fields themselves the reverse */
    p2Clear(buffers, *(int *)&_uiClearColor, *(int *)&_uiClearDepth);
}

bool igPsx2VisualContext::copyRenderDestinationToTexture(int srcHandle, int hTexture, int srcX, int srcY, int width, int height, int destX, int destY) {
    igPsx2RenderDestination *source;
    igPsx2TextureRecord *texture;
    int filter;

    source = &((igPsx2RenderDestinationPool *)_pBufList)->elements[srcHandle];
    texture = &((igPsx2TexturePool *)_pTexList)->elements[hTexture];
    if (*texture->buffers == 0) {
        *texture->buffers = (int)p2LoadTexture(0, texture->width, texture->height, igPsx2TextureFormat_GetP2Format(texture->format), 0);
    }
    if ((destX == -1) || (destY == -1)) {
        if (_textureStateFilter != 0) {
            filter = (_textureMagFilter << 0x10) | _textureMinFilter;
            if (_currentTextureFilter[0] != filter) {
                _currentTextureFilter[0] = filter;
                p2SetTextureFilter(g_p2TextureFilters[_textureMagFilter], g_p2TextureFilters[_textureMinFilter]);
            }
        }
        p2DrawFramebufferToTexture((P2Texture *)source->colorTarget, (P2Texture *)*texture->buffers, srcX, srcY, width,
                                   height, 0);
    } else if (source->type == 2) {
        p2CopyTexture((void *)source->colorTarget, srcX, srcY, (void *)*texture->buffers, destX, destY, width, height);
    } else {
        p2CopyFramebufferToTexture((P2Texture *)*texture->buffers, srcX, srcY, destX, destY, width, height, 0);
    }
    texture->state = 3;
    return 1;
}

bool igPsx2VisualContext::copyRenderDestinationToMemory(int srcHandle, igImage *destImage, int srcX, int srcY, int width, int height) {
    return readRenderDestination(srcHandle, destImage, srcX, srcY, width, height, 0);
}

/* Reads the width x height region at (x, y) of render destination `handle` into `image`: into the image's own
 * memory when it is 16-byte aligned and sized, else through a temporary buffer from the image memory pool. */
bool igPsx2VisualContext::readRenderDestination(int handle, igImage *image, int x, int y, int width, int height, int flags) {
    void *pixels;
    igPsx2RenderDestination *destination;
    destination = &((igPsx2RenderDestinationPool *)_pBufList)->elements[handle];
    pixels = image->_pImage;
    bool allocated = false;
    int format;
    if (pixels == 0 || image->_imageSize < 0 || ((int)pixels & 15) != 0) {
        pixels = ((igMemoryPoolView *)this->getImageMemoryPool())->mallocAligned(width * height * 4, 16);
        allocated = true;
    }
    if (destination->type == 2) {
        p2ReadTexture(x, y, width, height, destination->colorTarget, pixels, (int *)flags);
        format = ((igPsx2TexturePool *)_pTexList)->elements[destination->textureHandle].format;
    } else {
        p2ReadBuffer(x, y, width, height, P2_READ_BACK_BUFFER, pixels, (int *)flags);
        if (destination->colorBitsPerPixel == 32) {
            format = 7;
        } else if (destination->colorBitsPerPixel == 24) {
            if (destination->alphaBitsPerPixel) {
                format = 7;
            } else {
                format = 5;
            }
        } else if (destination->colorBitsPerPixel == 15 || destination->colorBitsPerPixel == 16) {
            format = 8;
        } else {
            format = 7;
        }
    }
    if (allocated) {
        image->load(pixels, (IG_GFX_TEXTURE_FORMAT)format, (IG_GFX_IMAGE_ORDER)IG_GFX_IMAGE_ORDER_DEFAULT, width, height);
        Memory_FreeBuffer(pixels);
    } else {
        image->load(pixels, (IG_GFX_TEXTURE_FORMAT)format, width, height);
    }
    return 1;
}

void igPsx2VisualContext::setViewport(int x, int y, int w, int h, float nearZ, float farZ) {
    _iViewportX = x;
    _iViewportY = y;
    _iViewportW = w;
    _iViewportH = h;
    _viewportNear = nearZ;
    _viewportFar = farZ;
    if (_scissorType == 0) {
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
    _uiClearColor = ((unsigned int)(255.0f * ((128.0f * _clearColor.vec[3]) / 255.0f)) << 24)
        + (((unsigned int)(255.0f * _clearColor.vec[2]) << 16) + ((unsigned int)(255.0f * _clearColor.vec[0]) + green));
}

void igPsx2VisualContext::setClearColor(unsigned int color) {
    _uiClearColor = (color & 0xffffff) | (((color >> 1) & 0x7f000000) + (color & 0x01000000));
}

unsigned igPsx2VisualContext::getClearColor() const {
    int color;
    unsigned int alphaHigh;

    color = _uiClearColor;
    alphaHigh = (unsigned int)(color & 0x80000000) >> 7;
    return (color & 0xFFFFFF) | (alphaHigh + (((color & 0xFF000000) - alphaHigh) * 2));
}

void igPsx2VisualContext::getClearColor(igVec4f &abgr) const {
    abgr.unpackColor(IG_MATH_COLORSPACE_FORMAT_RGBA, _uiClearColor);
}

void igPsx2VisualContext::setClearDepth(float val) {
    _clearDepth = val;
    if (_depthTestFunc & 4) {
        _uiClearDepth = (unsigned)(2.1474836e9f * _clearDepth);
        return;
    }
    _uiClearDepth = (unsigned)(2.1474836e9f * (1.0f - _clearDepth));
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
    return *destinationWord((::igDataList *)_pBufList, iHandle, offsetof(igPsx2RenderDestination, colorBitsPerPixel));
}

int igPsx2VisualContext::getAlphaBitsPerPixel(int iHandle) const {
    return *destinationWord((::igDataList *)_pBufList, iHandle, offsetof(igPsx2RenderDestination, alphaBitsPerPixel));
}

int igPsx2VisualContext::getDepthBitsPerPixel(int iHandle) const {
    return *destinationWord((::igDataList *)_pBufList, iHandle, offsetof(igPsx2RenderDestination, depthBitsPerPixel));
}

int igPsx2VisualContext::getStencilBitsPerPixel(int iHandle) const {
    return *destinationWord((::igDataList *)_pBufList, iHandle, offsetof(igPsx2RenderDestination, stencilBitsPerPixel));
}

float igPsx2VisualContext::getPixelAspectRatio(int iHandle) const {
    return *(float *)destinationWord((::igDataList *)_pBufList, iHandle, offsetof(igPsx2RenderDestination, pixelAspectRatio));
}
}
}

/* A rectangle side limited to what remains of the destination, at least one pixel. */
static inline int clampExtent(int limit, int remaining) {
    if (MIN(limit, remaining) > 1) return MIN(limit, remaining);
    return 1;
}

/* A rectangle origin limited to the destination's size. */
static inline int clampOrigin(int limit, int size) {
    if (MIN(limit, size) > 0) return MIN(limit, size);
    return 0;
}

namespace Gap {
namespace Gfx {

/* Sets the GS scissor to the viewport (scissor type 0) or the scissor rectangle, clipped to the current
 * render destination. */
void igPsx2VisualContext::updateScissor() {
    igPsx2RenderDestination *destination = ((igPsx2RenderDestinationPool *)_pBufList)->elements + _currentBuf;
    if (destination != 0) {
        if (_scissorType == 0) {
            int y = _iViewportY; int height = destination->height; int h = _iViewportH;
            h = clampExtent(h, height - y);
            { int x = _iViewportX; int width = destination->width; int w = _iViewportW;
              w = clampExtent(w, width - x);
              y = clampOrigin(y, height);
              x = clampOrigin(x, width);
              p2SetScissor(x, y, w, h); }
        } else {
            int y = _scissorY; int height = destination->height; int h = _scissorH;
            h = clampExtent(h, height - y);
            { int x = _scissorX; int width = destination->width; int w = _scissorW;
              w = clampExtent(w, width - x);
              y = clampOrigin(y, height);
              x = clampOrigin(x, width);
              p2SetScissor(x, y, w, h); }
        }
    }
}

void igPsx2VisualContext::setScissor(int x, int y, int w, int h) {
    _scissorX = x;
    _scissorY = y;
    _scissorW = w;
    _scissorH = h;
    if (_scissorType == 1) {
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
