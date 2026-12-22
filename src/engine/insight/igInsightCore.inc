namespace Gap {
namespace Insight {

void igInsightCore::userRegister()
{
    igSmartPointer<igFolder> folder = igFolder::_instantiateRefFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    folder->setFolderName("plugins");
    folder->appendRelativePath("insight");
    ArkCore->getPluginHelper()->appendRepository("Insight", folder->getFolderName(), igPluginRepository::ALCHEMY_BASE);
}

static inline void describeBits(const igSmartPointer<igStringObj> &text, int bits)
{
    if (bits < 0)
        text->set("default");
    else
        text->formatInt(bits, "%d");
}

igRenderDestinationFormat igInsightCore::createRenderDestinationFormat(igViewerDefaults *vd)
{
    igSmartPointer<igStringObj> text = igStringObj::_instantiateRefFromPool(igGetMemoryPool(kIGMemoryPoolHandleString));
    igRenderDestinationFormat format;
    format._iType = IG_GFX_RENDERDESTINATION_DOUBLE_BUFFERED_VISUAL;
    format._iWidth = vd->width;
    format._iHeight = vd->height;
    if (vd->reportVideoFormat)
        printf("Requested format: ");
    describeBits(text, vd->colorBits);
    if (vd->reportVideoFormat)
        printf("color=%s, ", text->getBuffer());
    describeBits(text, vd->alphaBits);
    if (vd->reportVideoFormat)
        printf("alpha=%s, ", text->getBuffer());
    describeBits(text, vd->depthBits);
    if (vd->reportVideoFormat)
        printf("depth=%s, ", text->getBuffer());
    describeBits(text, vd->stencilBits);
    if (vd->reportVideoFormat)
        printf("stencil=%s\n", text->getBuffer());
    format._iColorBitsPerPixel = vd->colorBits;
    format._iAlphaBitsPerPixel = vd->alphaBits;
    format._iDepthBitsPerPixel = vd->depthBits;
    format._iStencilBitsPerPixel = vd->stencilBits;
    format._fPixelAspectRatio = 1.0f;
    return format;
}

/* The window with its visual context, set to the video mode, the frame buffer format and the clear colour of the viewer
 * defaults. Without a window the program ends. */
igSmartPointer<igWindow> igInsightCore::createWindow(igMemoryPool *pool)
{
    if (pool == 0)
        pool = igGetMemoryPool(kIGMemoryPoolHandleCurrent);
    igViewerDefaults *vd = igViewerDefaults::getInstance();
    igSmartPointer<igWindow> window = igWindow::_instantiateRefFromPool(pool);
    if (!window) {
        IG_REPORT_ALWAYS(ERROR, ("Failed to create display. Aborting\n"));
        exit(1);
    }
    igMemoryPool *contextPool;
    if (vd->allocateVisualContextInScratchPad) {
        igMemoryPool *fastPool;
        if (g_useOwnerAllocator)
            fastPool = igGetMemoryPool(kIGMemoryPoolHandleCurrent);
        else
            fastPool = igGetMemoryPool(kIGMemoryPoolHandleFast);
        contextPool = fastPool;
        if (fastPool == 0)
            contextPool = pool;
    } else {
        contextPool = pool;
    }
    igSmartPointer<igVisualContext> visualContext = igVisualContext::_instantiateRefFromPool(contextPool);
    igVideoFormat mode;
    mode._bFullScreen = true;
    mode._iSwapInterval = vd->swapInterval;
    mode._bInterlaced = false;
    mode._fRefreshRate = 59.94f;
    mode._iFieldCount = 2;
    mode._iFieldSize = 1;
    mode._iVideoType = IG_GFX_VIDEO_FORMAT_NTSC;
    mode._bInterlaced = true;
    if (vd->palVideoMode) {
        mode._fRefreshRate = 50.0f;
        mode._iVideoType = IG_GFX_VIDEO_FORMAT_PAL;
    }
    if (vd->halfBuffer)
        mode._iFieldSize = 0;
    visualContext->setVideoMode(mode);
    igRenderDestinationFormat requested = createRenderDestinationFormat(vd);
    int destination = visualContext->createRenderDestination(&requested);
    window->setVisualContext(visualContext);
    if (!window->open("", vd->width, vd->height))
        return 0;
    if (vd->reportVideoFormat) {
        printf("Actual format: color=%d, alpha=%d, depth=%d, stencil=%d\n",
               visualContext->getColorBitsPerPixel(destination), visualContext->getAlphaBitsPerPixel(destination),
               visualContext->getDepthBitsPerPixel(destination), visualContext->getStencilBitsPerPixel(destination));
    }
    fflush(stdout);
    visualContext->setClearColor(vd->clearColor);
    visualContext->setDepthTestState(true);
    igViewerDefaults::releaseInstance();
    return window;
}

bool igWindowResizeEventReceiver::windowResizeEvent(int width, int height)
{
    igSmartPointer<igViewportResizedMessage> message = igViewportResizedMessage::_instantiateRefFromPool(getMemoryPool());
    message->_origin = g_vec2Zero;
    message->_size = igVec2f((float)width, (float)height);
    _insightCore->_messenger->postMessage(message);
    return false;
}

void igInsightCore::registerManager(igInfoManager *manager)
{
    if (!isRegistered(manager)) {
        _managerList->append(manager);
        manager->setInsight(this);
        manager->registerToInsight();
    }
}

void igInsightCore::unRegisterManager(igInfoManager *manager)
{
    if (isRegistered(manager)) {
        manager->unRegisterFromInsight();
        manager->setInsight(0);
        _managerList->remove(manager);
    }
}

/* Whether the core already holds manager in its manager list. */
bool igInsightCore::isRegistered(igInfoManager *manager)
{
    return _managerList->find(manager) >= 0;
}

void igInsightCore::schedule(igInfoManager *manager)
{
    if (!_scheduler->isScheduled(manager))
        _scheduler->schedule(manager);
}

void igInsightCore::unschedule(igInfoManager *manager)
{
    if (_scheduler->isScheduled(manager))
        _scheduler->unschedule(manager);
}

void igInsightCore::registerAllPlugins()
{
    /* matching construct: the class is read inside the count's expression; as a statement of its own, one instruction
     * differs */
    igMetaObject *pluginMeta;
    const int derivedCount = (pluginMeta = igInsightPlugin::getClassTypeSafe())->getDerivedTypeCount();
    for (int i = 0; i < derivedCount; ++i) {
        igMetaObject *meta = pluginMeta->getDerivedType(i);
        igSmartPointer<igInsightPlugin> plugin(
            (igInsightPlugin *)meta->createInstanceRef(getMemoryPool()).get());
        if (plugin)
            registerPlugin(plugin);
    }
}

void igInsightCore::registerPlugin(igInsightPlugin *plugin)
{
    _plugins->append(plugin);
    plugin->registerPlugin(this);
}

void igInsightCore::unregisterPlugin(igInsightPlugin *plugin)
{
    plugin->unregisterPlugin(this);
    _plugins->removeByValue(plugin, 0);
}

void igInsightCore::unregisterAllPlugins()
{
    for (int i = _plugins->getCount() - 1; i >= 0; i--)
        unregisterPlugin(_plugins->get(i));
}

void igInsightCore::appendRenderer(igRenderer *renderer)
{
    renderer->setVisualContext(_visualContext);
    _rendererList->append(renderer);
}

void igInsightCore::removeRenderer(igRenderer *renderer)
{
    igResult removed = _rendererList->remove(renderer);
    if (removed == g_resultSuccess)
        renderer->setVisualContext(0);
}

igInfoManager *igInsightCore::getManagerByType(igMetaObject *type)
{
    for (unsigned int i = 0; i < _managerList->getCount(); i++) {
        igInfoManager *manager = _managerList->get(i);
        if (manager->getMeta() == type)
            return manager;
    }
    return 0;
}

void igInsightCore::appendRendererDependency(const void *before, const void *after)
{
    _rendererList->appendDependency(before, after);
}

void igInsightCore::appendInfo(igInfo *info)
{
    for (unsigned int i = 0; i < _managerList->getCount(); i++) {
        if (_managerList->get(i)->appendInfo(info))
            break;
    }
    _infoList->append(info);
}

void igInsightCore::removeAllInfos()
{
    for (unsigned int i = 0; i < _managerList->getCount(); i++)
        _managerList->get(i)->removeAllInfos();
    _infoList->removeAll();
    _infoList->setCapacity(0);
}

void igInsightCore::begin()
{
    _frameTime = 0;
    _currentTime = 0;
    for (unsigned int i = 0; i < _managerList->getCount(); i++)
        _managerList->get(i)->begin();
    _timer->start();
}

void igInsightCore::end()
{
    _timer->stop();
    for (unsigned int i = 0; i < _managerList->getCount(); i++)
        _managerList->get(i)->end();
}

/* _currentToWorldTimeFactor, how fast the world's time runs, has this many bits behind the point. */
enum { kWorldTimeFactorBits = 18 };

/* Sets the order of drawing: the screen is cleared, then come the scenes, then what lies over them. The world's time runs as
 * fast as the clock. */
void igInsightCore::userResetFields(bool resetPersistent)
{
    igObject::userResetFields(resetPersistent);
    igStringRef clearDone("Clear done");
    igStringRef scenesDone("Scenes done");
    igStringRef overlaysDone("Overlays done");
    _rendererList->appendCheckPoint(clearDone);
    _rendererList->appendCheckPoint(scenesDone);
    _rendererList->appendCheckPoint(overlaysDone);
    _rendererList->appendDependency(clearDone, scenesDone);
    _rendererList->appendDependency(scenesDone, overlaysDone);
    _rendererList->appendDependency(_clearRenderer, clearDone);
    _rendererList->append(_clearRenderer);
    _currentToWorldTimeFactor = 1 << kWorldTimeFactorBits;
    _windowResizeReceiver->setInsightCore(this);
    _dispatcher->appendReceiver(_windowResizeReceiver);
}

void igInsightCore::initializeDrawing()
{
    if (!_window)
        _window = createWindow(0);
    _visualContext = _window->getVisualContext();
    _dispatcher->setWindow(_window);
    int count = _rendererList->getCount();
    for (int i = 0; i < count; i++)
        _rendererList->get(i)->setVisualContext(_visualContext);
}

void igInsightCore::terminateDrawing()
{
    int count = _rendererList->getCount();
    for (int i = 0; i < count; i++)
        _rendererList->get(i)->setVisualContext(0);
    igAttrPool::userUnregister();
}

/* Starts a frame: moves the clock and the world's time on, then lets the events and what is scheduled run. */
void igInsightCore::handleEvents()
{
    long long time = _timer->getTimeAsLong();
    _frameTime = time - _currentTime;
    _currentTime = time;
    _worldTime += (_frameTime * _currentToWorldTimeFactor) >> kWorldTimeFactorBits;
    _dispatcher->handleEvents();
    _scheduler->update();
}

void igInsightCore::drawFrame()
{
    if (_visualContext->getLastError() == IG_GFX_CONTEXT_ERROR_NONE) {
        _frames++;
        int count = _rendererList->getCount();
        long long start = _timer->getTimeAsLong();
        for (int i = 0; i < count; i++)
            _rendererList->get(i)->traverse();
        if (_visualContext->beginDraw()) {
            long long traversed = _timer->getTimeAsLong();
            for (int j = 0; j < count; j++)
                _rendererList->get(j)->draw();
            long long drawn = _timer->getTimeAsLong();
            _visualContext->endDraw();
            _traversalTime = traversed - start;
            _outputTime = drawn - traversed;
        }
    }
}
}
}
