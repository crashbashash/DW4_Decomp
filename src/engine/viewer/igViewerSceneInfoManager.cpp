#include "dw4/attrs/igParticleAttr.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/insight/igMessageDefaultReceiver.h"
#include "dw4/insight/igViewportResizedMessage.h"
#include "dw4/scenegraph/igSceneInfo.h"
#include "dw4/viewer/igCameraMode.h"
#include "dw4/viewer/igFlyMode.h"
#include "dw4/viewer/igPickMode.h"
#include "dw4/viewer/igRotateMode.h"
#include "dw4/viewer/igViewerAction.h"
#include "dw4/viewer/igViewerSceneInfoManager.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/insight/igCommandLine.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/viewer/DisableInfo.h"

namespace Gap {
namespace Viewer {

DisableInfo disableInfoList[] = {
    DisableInfo(true, Gfx::igDisableExt::IG_GFX_DISABLE_TEXTURE, "texture"),
    DisableInfo(true, Gfx::igDisableExt::IG_GFX_DISABLE_LIGHTING, "lighting"),
    DisableInfo(true, Gfx::igDisableExt::IG_GFX_DISABLE_BLENDING, "blending"),
    DisableInfo(true, Gfx::igDisableExt::IG_GFX_DISABLE_TEXTUREMATRIX, "texture matrix"),
    DisableInfo(true, Gfx::igDisableExt::IG_GFX_DISABLE_FOG, "fog"),
    DisableInfo(true, Gfx::igDisableExt::IG_GFX_DISABLE_DEPTHTEST, "depth test"),
    DisableInfo(true, Gfx::igDisableExt::IG_GFX_DISABLE_VERTEXBLENDING, "vertex blending"),
    DisableInfo(true, Gfx::igDisableExt::IG_GFX_DISABLE_VERTEXBLENDING_VU1, "VU1 vertex blending"),
    DisableInfo(true, Gfx::igDisableExt::IG_GFX_DISABLE_PARTICLERENDER_VU1, "VU1 particle rendering"),
    DisableInfo(true, Gfx::igDisableExt::IG_GFX_DISABLE_ALPHATEST, "alpha test"),
    DisableInfo(true, Gfx::igDisableExt::IG_GFX_DISABLE_CLIPPING, "clipping"),
    DisableInfo(true, Gfx::igDisableExt::IG_GFX_DISABLE_CULLFACE, "cullface"),
};

/* True when `attr` draws geometry: a geometry or particle attribute, or a display list holding one. */
static bool hasGeometry(Attrs::igAttr *attr) {
    if (!attr) return false;
    if (attr->isOfType(Attrs::igGeometryAttr::getClassMeta())) return true;
    if (attr->isOfType(Attrs::igParticleAttr::getClassMeta())) return true;
    if (attr->isOfType(Attrs::igDisplayListAttr::getClassMeta())) {
        Attrs::igDisplayListAttr *displayList = (Attrs::igDisplayListAttr *)attr;
        const int count = displayList->getCount();
        for (int i = 0; i < count; ++i) {
            if (hasGeometry(displayList->get(i))) return true;
        }
    }
    return false;
}

void igViewerSceneInfoManagerController::notify(const igNotifyEvent &event)
{
    if (!_application) return;

    if (event._field == igViewerParameters::k_drawTime) {
        return;
    } else if (event._field == igViewerParameters::k_ratio || event._field == igViewerParameters::k_hfov ||
               event._field == igViewerParameters::k_nearPlane || event._field == igViewerParameters::k_farPlane) {
        _viewerRenderer->updatePerspective();
    } else if (event._field == igViewerParameters::k_viewMatrix) {
        _viewerRenderer->updateViewMatrix();
    } else if (event._field == igViewerParameters::k_sortTexture ||
               event._field == igViewerParameters::k_sortTransparent ||
               event._field == igViewerParameters::k_sortTransparentDistance ||
               event._field == igViewerParameters::k_transparencyMode) {
        _viewerRenderer->updateSorterParameters();
    } else if (event._field == igViewerParameters::k_useSceneLights ||
               event._field == igViewerParameters::k_useHeadLight ||
               event._field == igViewerParameters::k_useHeadLightSpecular) {
        _viewerRenderer->updateLightState();
    } else if (event._field == igViewerParameters::k_alphaTest ||
               event._field == igViewerParameters::k_alphaTestForce ||
               event._field == igViewerParameters::k_backFaceCulling ||
               event._field == igViewerParameters::k_backFaceCullingForce ||
               event._field == igViewerParameters::k_wireframe ||
               event._field == igViewerParameters::k_wireframeForce ||
               event._field == igViewerParameters::k_flatShading ||
               event._field == igViewerParameters::k_flatShadingForce) {
        _viewerRenderer->updateLocalAttrs();
    } else if (event._field == igViewerParameters::k_disables) {
        _application->updateDisable(event._index);
    } else if (event._field == igViewerParameters::k_showGui) {
        _application->updateGuiVisibility();
    } else if (event._field == igViewerParameters::k_showBoundingBox) {
        _application->updateBBoxVisibility();
    } else if (event._field == igViewerParameters::k_showNormals) {
        _application->updateNormalsVisibility();
    } else if (event._field == igViewerParameters::k_flushFrames) {
        _application->updateFlushFrames();
    } else if (event._field == igViewerParameters::k_operationMode) {
        _application->updateOperationMode();
    } else if (event._field == igViewerParameters::k_speed || event._field == igViewerParameters::k_timeOperation) {
        _application->computeTimeFactor();
    } else if (event._field == igViewerParameters::k_cameras) {
        _application->updateCameraMenu();
    } else if (event._eventType == igNotifyEvent::ATTACH) {
        _application->updateOperationMode();
        _application->computeTimeFactor();
        _application->updateCameraMenu();
    } else if (event._field == igViewerParameters::k_selectedObject) {
        _application->selectObject();
    }
}

/* In the kit (alchemy-kit_202309) this sets how fast the scene's time runs, by play or stop and the speed chosen. In the game
 * it is empty, and play and stop have no effect on it. */
void igViewerSceneInfoManager::computeTimeFactor() {
}

void igViewerSceneInfoManager::updateDrawTime() {
    long long time = _insight->getWorldTime();
    long long end = _parameters->_endTime;
    long long begin = _parameters->_beginTime;
    long long loopTime = end - begin;
    if (end != 0) {
        switch (_parameters->_loopMode) {
        case igViewerParameters::LOOP:
            while (time > end) time -= loopTime;
            while (time < begin) time += loopTime;
            break;
        case igViewerParameters::BOUNCE:
            while (time > end + loopTime) time -= loopTime * 2;
            while (time < begin - loopTime) time += loopTime * 2;
            if (_parameters->_timeOperation == igViewerParameters::PLAY && time > end) {
                time = end * 2 - time;
                _parameters->_timeOperation = igViewerParameters::PLAY_BACK;
                _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_timeOperation));
            }
            if (_parameters->_timeOperation == igViewerParameters::PLAY_BACK && time < begin) {
                time = begin * 2 - time;
                _parameters->_timeOperation = igViewerParameters::PLAY;
                _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_timeOperation));
            }
            break;
        }
    }
    _parameters->_drawTime = time;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_drawTime));
    _insight->setWorldTime(time);
}

void igViewerSceneInfoManager::userResetFields(bool resetPersistent) {
    Core::igObject::userResetFields(resetPersistent);
    Insight::igViewerDefaults *defaults = Insight::igViewerDefaults::getInstance();
    _parameters->_showBoundingBox = defaults->showBBox;
    _parameters->_showNormals = defaults->showNormals;
    _parameters->_showGui = defaults->showUI;
    if (!defaults->showUI) _guiVisibility = ALL_HIDDEN;
    Insight::igViewerDefaults::releaseInstance();
    _viewManager->attachToViewerParameters(_parameters);
    _viewerRenderer->setParameters(_parameters);
    _bboxRenderer->setParameters(_parameters);
    _normalsRenderer->setParameters(_parameters);
    _applicationController->setViewerRenderer(_viewerRenderer);
    _applicationController->setApplication(this);
    _applicationController->setModel(_parameters);
    _parameters->_disables->setBitCount(sizeof(disableInfoList) / sizeof(disableInfoList[0]));
    _parameters->_disables->setAll(false);
    _hotKeyReceiver->appendHotKey(Display::igKey::F, _guiFactory->createAction(this, &igViewerSceneInfoManager::fitToObject));
    _hotKeyReceiver->appendHotKey(Display::igKey::D, _guiFactory->createAction(this, &igViewerSceneInfoManager::dumpViewMatrix));
    _hotKeyReceiver->appendHotKey(Display::igKey::C, Display::igController::RIGHT_PAD_LEFT_BUTTON, _guiFactory->createAction(this, &igViewerSceneInfoManager::centerOnObject));
    _hotKeyReceiver->appendHotKey(Display::igKey::H, Display::igController::RIGHT_PAD_UP_BUTTON, _guiFactory->createAction(this, &igViewerSceneInfoManager::toggleGuiVisibility));
    _hotKeyReceiver->appendHotKey(Display::igController::START_BUTTON, _guiFactory->createAction(this, &igViewerSceneInfoManager::play));
    _hotKeyReceiver->appendHotKey(Display::igController::SELECT_BUTTON, _guiFactory->createAction(this, &igViewerSceneInfoManager::stop));
    _hotKeyReceiver->appendHotKey(Display::igKey::M, _guiFactory->createAction(this, &igViewerSceneInfoManager::switchToMaya));
    _hotKeyReceiver->appendHotKey(Display::igKey::W, _guiFactory->createAction(this, &igViewerSceneInfoManager::toggleWireframe));
    _hotKeyReceiver->appendHotKey(Display::igKey::R, Display::igController::UPPER_LEFT_TRIGGER, _guiFactory->createAction(this, &igViewerSceneInfoManager::switchToRotate));
    _hotKeyReceiver->appendHotKey(Display::igKey::T, Display::igController::UPPER_RIGHT_TRIGGER, _guiFactory->createAction(this, &igViewerSceneInfoManager::switchToTranslate));
    _hotKeyReceiver->appendHotKey(Display::igKey::P, _guiFactory->createAction(this, &igViewerSceneInfoManager::switchToPick));
    _hotKeyReceiver->appendHotKey(Display::igController::LEFT_JOYSTICK_BUTTON, _guiFactory->createAction(this, &igViewerSceneInfoManager::saveHomeView));
    _hotKeyReceiver->appendHotKey(Display::igController::RIGHT_JOYSTICK_BUTTON, _guiFactory->createAction(this, &igViewerSceneInfoManager::restoreHomeView));
}

void igViewerSceneInfoManager::registerToInsight() {
    generateGui();
    _gui->setRootComponent(_rootComponent);

    Gui::igEventDispatcher *dispatcher = _insight->getDispatcher();
    dispatcher->appendReceiverDependency(_insight->getWindowResizeReceiver(), _gui);
    dispatcher->appendReceiverDependency(_gui, _hotKeyReceiver);
    dispatcher->appendReceiverDependency(_hotKeyReceiver, _viewManager);
    dispatcher->appendReceiver(_viewManager);
    dispatcher->appendReceiver(_hotKeyReceiver);

    igStringRef clearDoneCP = "Clear done";
    igStringRef scenesDoneCP = "Scenes done";
    igStringRef overlaysDoneCP = "Overlays done";

    _insight->appendRendererDependency(clearDoneCP, _normalsRenderer);
    _insight->appendRendererDependency(_normalsRenderer, _viewerRenderer);
    _insight->appendRendererDependency(_viewerRenderer, _bboxRenderer);
    _insight->appendRendererDependency(_bboxRenderer, scenesDoneCP);
    _insight->appendRendererDependency(scenesDoneCP, _gui->getRenderer());
    _insight->appendRendererDependency(_gui->getRenderer(), overlaysDoneCP);
    _insight->appendRendererDependency(overlaysDoneCP, _flushRenderer);

    igSmartPointer<Insight::igMessageDefaultReceiver> receiver = Insight::igMessageDefaultReceiver::_instantiateRef();
    Insight::igMessageHandlerFunction func = (Insight::igMessageHandlerFunction)&igViewerRenderer::viewportResized;
    receiver->setMessageHandling(_viewerRenderer, func);
    igMetaObject *messageType = Insight::igViewportResizedMessage::getClassTypeSafe();
    _insight->getMessenger()->registerReceiver(receiver, messageType);

    _insight->appendRenderer(_viewerRenderer);
    if (_parameters->_showNormals) _insight->appendRenderer(_normalsRenderer);
    if (_parameters->_showBoundingBox) _insight->appendRenderer(_bboxRenderer);
    if (_parameters->_flushFrames) _insight->appendRenderer(_flushRenderer);
    updateGuiVisibility();
    _insight->schedule(this);
}

void igViewerSceneInfoManager::unRegisterFromInsight() {
    _insight->removeRenderer(_gui->getRenderer());
    _insight->removeRenderer(_bboxRenderer);
    _insight->removeRenderer(_normalsRenderer);
    _insight->removeRenderer(_viewerRenderer);
    _insight->removeRenderer(_flushRenderer);
    _insight->unschedule(this);
}

void igViewerSceneInfoManager::checkClipping() {
    if (hasGeometry(_viewerRenderer->getSceneOutput())) return;
    resetPlanes();
}

void igViewerSceneInfoManager::update() {
    updateDrawTime();
    long long delta = _insight->getFrameTime();
    if (_clippingCheckFrame == _insight->getFrames()) checkClipping();
    _viewManager->transform(delta);
}

void igViewerSceneInfoManager::removeAllInfos() {
    Sg::igGroup *scene = _parameters->_scene;
    for (int i = scene->getChildCount() - 1; i >= 0; --i) {
        scene->removeChild(i);
    }
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_scene));
    _viewerRenderer->updateScene();
    _parameters->_cameras->removeAll();
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_cameras));
    _parameters->_beginTime = 0;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_beginTime));
    _parameters->_endTime = 0;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_endTime));
    _textureList->removeAll();
}

bool igViewerSceneInfoManager::appendInfo(igInfo *info) {
    if (info->isOfType(Sg::igSceneInfo::getClassTypeSafe())) {
        Sg::igSceneInfo *sceneInfo = (Sg::igSceneInfo *)info;
        if (!sceneInfo->_sceneGraph) return false;
        Insight::igViewerDefaults *defaults = Insight::igViewerDefaults::getInstance();
        if (sceneInfo != 0 && sceneInfo->_animationBegin == 0 && sceneInfo->_animationEnd == 0) {
            sceneInfo->updateAnimationTime();
        }
        if (!sceneInfo->_cameras) sceneInfo->updateCameraList();
        _parameters->_scene->appendChild(sceneInfo->_sceneGraph);
        _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_scene));
        _viewerRenderer->updateScene();
        if (defaults->upVector == g_vec3Zero) _parameters->_upVector = sceneInfo->_upVector;
        else _parameters->_upVector = defaults->upVector;
        _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_upVector));
        _parameters->_cameras->concatenate(sceneInfo->_cameras);
        _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_cameras));
        if (_parameters->_beginTime == 0) _parameters->_beginTime = sceneInfo->_animationBegin;
        _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_beginTime));
        if (_parameters->_endTime == 0) _parameters->_endTime = sceneInfo->_animationEnd;
        _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_endTime));
        Insight::igViewerDefaults::releaseInstance();
        return true;
    }
    return false;
}

void igViewerSceneInfoManager::updateGuiVisibility() {
    if (!_insight) return;
    _insight->removeRenderer(_gui->getRenderer());
    _insight->getDispatcher()->removeReceiver(_gui);
    _guiVisibility = ALL_HIDDEN;
}

/* In the kit (alchemy-kit_202309) each of these three takes its renderer out of the list of what is drawn and puts it back in
 * when its switch is on (_showNormals, _showBoundingBox, _flushFrames). In the game only the first half is left. */
void igViewerSceneInfoManager::updateNormalsVisibility() {
    _insight->removeRenderer(_normalsRenderer);
}

void igViewerSceneInfoManager::updateBBoxVisibility() {
    _insight->removeRenderer(_bboxRenderer);
}

/* The last of the three: _flushFrames is what GameMain's benchmark sets before its last frame. */
void igViewerSceneInfoManager::updateFlushFrames() {
    _insight->removeRenderer(_flushRenderer);
}

void igViewerSceneInfoManager::selectObject() {
}

void igViewerSceneInfoManager::resetView() {
    _parameters->_operationMode = igViewerParameters::ROTATE;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_operationMode));
    _viewManager->setUpVector(_parameters->_upVector);
    _viewManager->resetView(_parameters->_scene);
}

void igViewerSceneInfoManager::resetParams() {
    resetView();
    _viewManager->resetProjection(_parameters->_scene);
    saveHomeView();
    _viewerRenderer->resetParameters();

    _parameters->_selectedObject = 0;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_selectedObject));

    _parameters->_timeOperation = igViewerParameters::PLAY;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_timeOperation));
    Insight::igViewerDefaults *defaults = Insight::igViewerDefaults::getInstance();
    if (_parameters->_cameras->getCount() > 0 && defaults->autoSelectCamera) {
        _parameters->_operationMode = _parameters->_firstCameraMode;
    } else {
        _parameters->_operationMode = igViewerParameters::ROTATE;
    }
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_operationMode));
    Insight::igViewerDefaults::releaseInstance();
}

/* What the viewer's user has buttons for, empty in the game. In the kit (alchemy-kit_202309) the first two keep a view and go
 * back to it, and resetPlanes puts the near and the far plane back to what fits the scene. debugZoomOut is called by
 * beCameraCtrl for its DBGZOOMOUT. */
void igViewerSceneInfoManager::saveHomeView() {
}

void igViewerSceneInfoManager::restoreHomeView() {
}

void igViewerSceneInfoManager::resetPlanes() {
}

void igViewerSceneInfoManager::debugZoomOut() {
}

void igViewerSceneInfoManager::play() {
    _parameters->_timeOperation = igViewerParameters::PLAY;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_timeOperation));
}

void igViewerSceneInfoManager::stop() {
    _parameters->_timeOperation = igViewerParameters::STOP;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_timeOperation));
}

void igViewerSceneInfoManager::switchToRotate() {
    _parameters->_operationMode = igViewerParameters::ROTATE;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_operationMode));
}

/* The other ways to move the view, on buttons like the one above, but empty in the game: in the kit (alchemy-kit_202309) the
 * first chooses flying, the second picking an object, the third turning the view as the program Maya does. */
void igViewerSceneInfoManager::switchToTranslate() {
}

void igViewerSceneInfoManager::switchToPick() {
}

void igViewerSceneInfoManager::switchToMaya() {
}

void igViewerSceneInfoManager::toggleWireframe() {
}

void igViewerSceneInfoManager::stopCaptureStatisticMaximums() {
}

void igViewerSceneInfoManager::centerOnObject() {
    _viewManager->centerOnSelected(false);
}

void igViewerSceneInfoManager::fitToObject() {
    _viewManager->fitSelected();
}

void igViewerSceneInfoManager::dumpViewMatrix() {
    _viewManager->dumpMatrix();
}

void igViewerSceneInfoManager::toggleGuiVisibility() {
    switch (_guiVisibility) {
    case ALL_VISIBLE:
        _parameters->_showGui = false;
        _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_showGui));
        break;
    case ONLY_STATS:
        _rootComponent->appendChild(_operationBoxHolder);
        _rootComponent->appendChild(_timeBoxHolder);
        _rootComponent->appendChild(_menuHolder);
        _parameters->_showGui = false;
        _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_showGui));
        break;
    case ALL_HIDDEN:
        _parameters->_showGui = true;
        _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_showGui));
        stopCaptureStatisticMaximums();
        break;
    }
}

/* A switch of disableInfoList has changed. In the kit (alchemy-kit_202309) this puts its item in the viewer's menu right; the
 * game has no such menu. */
void igViewerSceneInfoManager::updateDisable(int index) {
}

/* Gives the view the mode the parameters ask for: picking, flying, turning, turning as Maya does it, or from _firstCameraMode
 * on the view through one of the scene's cameras. */
void igViewerSceneInfoManager::updateOperationMode() {
    igViewerParameters *parameters = _parameters;
    int operationMode = parameters->_operationMode;
    switch (operationMode) {
    case igViewerParameters::PICK: {
        igSmartPointer<igPickMode> mode = igPickMode::_instantiateRef();
        mode->setCursor(_guiFactory->createCursor(igViewerGuiFactory::PICK_CURSOR));
        mode->setParameters(_parameters);
        mode->setGuiSystem(_gui);
        _viewManager->setViewMode(mode);
        break;
    }
    case igViewerParameters::FLY: {
        igSmartPointer<igFlyMode> mode = igFlyMode::_instantiateRef();
        mode->setWindow(_insight->getWindow());
        _viewManager->setViewMode(mode);
        break;
    }
    case igViewerParameters::ROTATE: {
        igSmartPointer<igRotateMode> mode = igRotateMode::_instantiateRef();
        _viewManager->setViewMode(mode);
        break;
    }
    case igViewerParameters::MAYA: {
        igSmartPointer<igRotateMode> mode = igRotateMode::_instantiateRef();
        mode->_maya = true;
        _viewManager->setViewMode(mode);
        break;
    }
    default:
        int camera = parameters->_firstCameraMode; /* the first camera's mode; then which camera it is, from 0 */
        if (operationMode >= camera) {
            camera = operationMode - camera;
            igSmartPointer<igCameraMode> mode = igCameraMode::_instantiateRef();
            mode->setCameraPath(_parameters->_cameras->get(camera));
            _viewManager->setViewMode(mode);
            _clippingCheckFrame = _insight->getFrames() + 1;
        }
        break;
    }
}

/* Nothing to do before and after a frame. */
void igViewerSceneInfoManager::begin() {
}

void igViewerSceneInfoManager::end() {
}

/* In the kit (alchemy-kit_202309) these make the viewer's menus and fill the one of the scene's cameras. The game has none of
 * them. */
void igViewerSceneInfoManager::generateGui() {
}

void igViewerSceneInfoManager::updateCameraMenu() {
}

void igViewerAction::doIt()
{
    igViewerFunction function = _function;
    (_ref->*function)();
}
void igStatisticsItem::notify(const igNotifyEvent &event)
{
}

void igViewerStatisticsManager::userAllocateFields(bool allocatePersistentFields)
{
}

void igViewerStatisticsManager::userDeallocateFields()
{
}

float igViewerStatisticsManager::getStatisticValue(int which)
{
    return 0.0f;
}

float igViewerStatisticsManager::getStatisticMaximumValue(int which)
{
    return -1.0f;
}

void igViewerStatisticsManager::setStatisticMaximumValue(int which, float maximum)
{
}

float igViewerStatisticsManager::getStatisticValue(int group, int which)
{
    return 0.0f;
}

float igViewerStatisticsManager::getStatisticMaximumValue(int group, int which)
{
    return -1.0f;
}
}
}
