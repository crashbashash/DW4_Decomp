namespace Gap {
namespace Display {

void igPsx2Window::close()
{
    _renderDestinationHandle = -1;
    _vc = 0;
    _winName = 0;
    _open = false;
}

bool igPsx2Window::setVisualContext(igVisualContext *context)
{
    if (context != 0) {
        _vc = context;
        return true;
    }
    return false;
}

void igPsx2Window::open()
{
    open(_winName.p, _width, _height);
}

bool igPsx2Window::open(const char *title, int width, int height)
{
    if (title == 0)
        _winName = "Alchemy";
    else
        _winName = title;
    _width = width;
    _height = height;
    if (_vc != 0) {
        _renderDestinationHandle = _vc->getCurrentRenderDestination();
        if (_renderDestinationHandle == -1) {
            igRenderDestinationFormat format;
            format._iType = IG_GFX_RENDERDESTINATION_DOUBLE_BUFFERED_VISUAL;
            format._iWidth = width;
            format._iHeight = height;
            format._iColorBitsPerPixel = _bpp;
            format._iAlphaBitsPerPixel = _alpha;
            format._iDepthBitsPerPixel = _bppDepth;
            format._iStencilBitsPerPixel = 0;
            format._fPixelAspectRatio = 1.0f;
            _renderDestinationHandle = _vc->createRenderDestination(&format);
        }
        int renderWidth;
        int renderHeight;
        _vc->getRenderDestinationSize(_renderDestinationHandle, renderWidth, renderHeight);
        _width = renderWidth;
        _height = renderHeight;
    } else {
        _vc = igVisualContext::_instantiateFromPool(getMemoryPool());
        if (_vc == 0) {
            printf("error creating visual context\n");
            return false;
        }
        _vc->release();
        igRenderDestinationFormat format;
        format._iType = IG_GFX_RENDERDESTINATION_DOUBLE_BUFFERED_VISUAL;
        format._iWidth = width;
        format._iHeight = height;
        format._iColorBitsPerPixel = _bpp;
        format._iAlphaBitsPerPixel = _alpha;
        format._iDepthBitsPerPixel = _bppDepth;
        format._iStencilBitsPerPixel = 0;
        format._fPixelAspectRatio = 1.0f;
        _renderDestinationHandle = _vc->createRenderDestination(&format);
    }
    _vc->open();
    _open = true;
    return true;
}

void igPsx2Window::setTitle(const char *title)
{
    if (title != 0 && *title != 0)
        _winName = title;
}

bool igPsx2Window::setVideoMode(bool fullscreen, int width, int height, int bpp)
{
    _width = width;
    _height = height;
    _bpp = bpp;
    return true;
}

void igPsx2Window::getVideoMode(bool *fullscreen, int *width, int *height, int *bpp)
{
    *fullscreen = true;
    if (width != 0)
        *width = _width;
    if (height != 0)
        *height = _height;
    if (bpp != 0)
        *bpp = _bpp;
}

const char *igPsx2Window::getTitle() const
{
    return _winName.p;
}

void igPsx2Window::setPosition(int x, int y, bool produceEvent)
{
}

void igPsx2Window::getPosition(int *x, int *y) const
{
    *x = 0;
    *y = 0;
}

void igPsx2Window::setSize(int width, int height, bool produceEvent)
{
}

void igPsx2Window::getSize(int *width, int *height) const
{
    *width = 640;
    *height = 448;
}

void igPsx2Window::setResizeContext(bool enable)
{
}

bool igPsx2Window::getResizeContext()
{
    return true;
}

igVisualContext *igPsx2Window::getVisualContext() const
{
    return _vc;
}

bool igPsx2Window::isAttached(DEVICE device) const
{
    return false;
}

void igPsx2Window::getScreenSize(int *width, int *height) const
{
    *width = 640;
    *height = 448;
}

igResult igPsx2Window::setDeviceState(DEVICE device, bool enable)
{
    return g_resultFailure;
}

bool igPsx2Window::getDeviceState(DEVICE device) const
{
    return false;
}

void igPsx2Window::getEvents(igInterfaceManager *manager)
{
}

bool igPsx2Window::isOpen() const
{
    return _open;
}
}
}
