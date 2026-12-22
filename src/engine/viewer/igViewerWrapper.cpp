#include "dw4/support/reflected.h"
#include "dw4/core/igStringRef.h"
#include "dw4/core/igDataLists.h"
#include "dw4/insight/igCommandLine.h"
#include "dw4/viewer/igViewerWrapper.h"

#pragma push
#pragma readonly_strings on

namespace Gap {
namespace Viewer {

igViewerWrapper::igViewerWrapper(Display::igWindow *win)
    : _insight(Insight::igInsightCore::_instantiateRef()),
      _sceneInfoManager(igViewerSceneInfoManager::_instantiateRef()),
      _actorManager(igActorManager::_instantiateRef()),
      _dpManager(igViewerDataPumpManager::_instantiateRef()),
      _logo(true),
      _logoRenderer(igLogoRenderer::_instantiateRef()),
      _window(win, kRetainReference)
{
    if (_window) {
        _insight->setWindow(_window);
        Insight::igViewerDefaults *vd = Insight::igViewerDefaults::getInstance();
        _logo = vd->showLogo && !vd->benchmark;
        Insight::igViewerDefaults::releaseInstance();
        if (_logo) {
            igStringRef scenesCP = "Scenes done";
            igStringRef overlaysCP = "Overlays done";
            _insight->appendRendererDependency((Core::igObject *)scenesCP.p, _logoRenderer);
            _insight->appendRendererDependency(_logoRenderer, (Core::igObject *)overlaysCP.p);
            _insight->appendRenderer(_logoRenderer);
        }
        _insight->registerManager(_sceneInfoManager);
        _insight->registerManager(_dpManager);
        _actorManager->setName("Actor manager");
        _insight->registerManager(_actorManager);
    }
}

igViewerWrapper::~igViewerWrapper()
{
    if (_window) {
        _insight->unRegisterManager(_dpManager);
        _insight->unRegisterManager(_actorManager);
        _insight->unRegisterManager(_sceneInfoManager);
        if (_logo) _insight->removeRenderer(_logoRenderer);
    }
}

void igViewerWrapper::initializeDrawing()
{
    _insight->initializeDrawing();
    _insight->registerAllPlugins();
    _insight->begin();
}

void igViewerWrapper::terminateDrawing()
{
    _insight->end();
    _insight->unregisterAllPlugins();
    _insight->terminateDrawing();
}

void igViewerWrapper::drawFrame()
{
    _insight->drawFrame();
}

bool igViewerWrapper::handleEvents()
{
    _insight->handleEvents();
    if (_logo) {
        long long time = _insight->_currentTime;
        if (time > 4000000000LL) {
            _insight->removeRenderer(_logoRenderer);
            _logo = false;
        } else {
            _logoRenderer->_time = time;
        }
    }
    return !_sceneInfoManager->_gui->closeRequested() && _window->isOpen();
}

void igViewerWrapper::resetParams()
{
    _sceneInfoManager->resetParams();
}

void igViewerWrapper::removeAllInfos()
{
    _insight->removeAllInfos();
}
}
}
#pragma pop
