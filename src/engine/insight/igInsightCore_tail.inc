namespace Gap {
namespace Insight {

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
    if (!(0 < _infoList->getCount()))
        _infoList->setCapacity(0, sizeof(igInfo *));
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

void igInsightCore::resetFields(int persistent)
{
    igObject::resetFields(persistent);
    igStringRef clearDone("Clear done");
    igStringRef scenesDone("Scenes done");
    igStringRef overlaysDone("Overlays done");
    _rendererList->appendCheckPoint(clearDone);
    _rendererList->appendCheckPoint(scenesDone);
    _rendererList->appendCheckPoint(overlaysDone);
    _rendererList->appendDependency(clearDone.p, scenesDone.p);
    _rendererList->appendDependency(scenesDone.p, overlaysDone.p);
    _rendererList->appendDependency(_clearRenderer, clearDone.p);
    _rendererList->append(_clearRenderer);
    _currentToWorldTimeFactor = 1 << 18;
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

void igInsightCore::handleEvents()
{
    long long time = _timer->getTimeAsLong();
    _frameTime = time - _currentTime;
    _currentTime = time;
    _worldTime += (_frameTime * _currentToWorldTimeFactor) >> 18;
    _dispatcher->handleEvents();
    _scheduler->update();
}

void igInsightCore::drawFrame()
{
    if (_visualContext->getLastError() == 0) {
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

