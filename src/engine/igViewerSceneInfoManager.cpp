#include "dw4/support/reflected.h"
#include "dw4/insight/igCommandLine.h"
#include "dw4/core/igobject_release.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/viewer/DisableFeature.h"
#include "dw4/viewer/igViewerSceneInfoManager.h"


#include "dw4/viewer/igViewerParameters.h"
#include "dw4/viewer/igViewerRenderer.h"
#include "dw4/core/igObject.h"
#include "dw4/scenegraph/igBitMask.h"
#include "dw4/core/igStringRef.h"
#include <string.h>
#include "dw4/insight/igInsightCore.h"
#include "dw4/attrs/igParticleAttr.h"
#include "dw4/attrs/igGeometryAttr.h"
#include "dw4/attrs/igDisplayListAttr.h"
#include "dw4/viewer/igViewManager.h"
#include "dw4/scenegraph/igGroup.h"
#include "dw4/scenegraph/igSceneInfo.h"
#include "dw4/viewer/igPickMode.h"
#include "dw4/viewer/igRotateMode.h"
#include "dw4/viewer/igFlyMode.h"
#include "dw4/viewer/igCameraMode.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/support/list-services.h"
#include "dw4/viewer/igViewerGuiFactory.h"
/* igViewerAction: calls a member function of the object it holds. */
struct ActionTarget { void run(); };
typedef void (ActionTarget::*ActionFunction)();
struct ViewerActionBinding : igObject { ActionTarget *target; ActionFunction function; };

#include "dw4/viewer/igViewerAction.h"
#include "dw4/viewer/igViewerSceneInfoManagerController.h"
#include "dw4/viewer/igViewerStatisticsManager.h"
#include "dw4/viewer/igStatisticsItem.h"

/* True when `attr` draws geometry: a geometry or particle attribute, or a display list holding one. */
static bool hasGeometry(Gap::Attrs::igAttr *attr) {
    if (!attr) return false;
    if (attr->isOfType(Gap::Attrs::igGeometryAttr::getClassMeta())) return true;
    if (attr->isOfType(g_igParticleAttr_metaObject)) return true;
    if (attr->isOfType(Gap::Attrs::igDisplayListAttr::getClassMeta())) {
        Gap::Attrs::igDisplayListAttr *displayList = (Gap::Attrs::igDisplayListAttr *)attr;
        const int count = displayList->getCount();
        for (int i = 0; i < count; ++i) {
            if (hasGeometry(displayList->get(i))) return true;
        }
    }
    return false;
}

namespace Gap {
namespace Viewer {

void igViewerSceneInfoManagerController::notify(const igNotifyEvent &event)
{
    if (!_application) return;

    if (event._field == igViewerParameters::k_drawTime) return;
    if (event._field == igViewerParameters::k_ratio || event._field == igViewerParameters::k_hfov || event._field == igViewerParameters::k_nearPlane || event._field == igViewerParameters::k_farPlane) { _viewerRenderer->updatePerspective(); return; }
    if (event._field == igViewerParameters::k_viewMatrix) { _viewerRenderer->updateViewMatrix(); return; }
    if (event._field == igViewerParameters::k_sortTexture || event._field == igViewerParameters::k_sortTransparent || event._field == igViewerParameters::k_sortTransparentDistance || event._field == igViewerParameters::k_transparencyMode) { _viewerRenderer->updateSorterParameters(); return; }
    if (event._field == igViewerParameters::k_useSceneLights || event._field == igViewerParameters::k_useHeadLight || event._field == igViewerParameters::k_useHeadLightSpecular) { _viewerRenderer->updateLightState(); return; }
    if (event._field == igViewerParameters::k_alphaTest || event._field == igViewerParameters::k_alphaTestForce || event._field == igViewerParameters::k_backFaceCulling || event._field == igViewerParameters::k_backFaceCullingForce || event._field == igViewerParameters::k_wireframe || event._field == igViewerParameters::k_wireframeForce || event._field == igViewerParameters::k_flatShading || event._field == igViewerParameters::k_flatShadingForce) { _viewerRenderer->updateLocalAttrs(); return; }
    if (event._field == igViewerParameters::k_disables) { _application->updateDisable(event._index); return; }
    if (event._field == igViewerParameters::k_showGui) { _application->updateGuiVisibility(); return; }
    if (event._field == igViewerParameters::k_showBoundingBox) { _application->updateBBoxVisibility(); return; }
    if (event._field == igViewerParameters::k_showNormals) { _application->updateNormalsVisibility(); return; }
    if (event._field == igViewerParameters::k_flushFrames) { _application->updateFlushFrames(); return; }
    if (event._field == igViewerParameters::k_operationMode) { _application->updateOperationMode(); return; }
    if (event._field == igViewerParameters::k_speed || event._field == igViewerParameters::k_timeOperation) { _application->computeTimeFactor(); return; }
    if (event._field == igViewerParameters::k_cameras) { _application->updateCameraMenu(); return; }
    if (event._eventType == igNotifyEvent::ATTACH) { _application->updateOperationMode(); _application->computeTimeFactor(); _application->updateCameraMenu(); return; }
    if (event._field == igViewerParameters::k_selectedObject) { _application->selectObject(); }
}

void igViewerSceneInfoManager::computeTimeFactor() {
}

void igViewerSceneInfoManager::updateDrawTime() {
    long long time = _insight->_worldTime;
    long long end = _parameters->_endTime;
    long long begin = _parameters->_beginTime;
    long long loopTime = end - begin;
    if (end != 0) {
        switch (_parameters->_loopMode) {
        case 0:
            while (time > end) time -= loopTime;
            while (time < begin) time += loopTime;
            break;
        case 1:
            while (time > end + loopTime) time -= loopTime * 2;
            while (time < begin - loopTime) time += loopTime * 2;
            if (_parameters->_timeOperation == 1 && time > end) {
                time = end * 2 - time;
                _parameters->_timeOperation = 2;
                _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_timeOperation));
            }
            if (_parameters->_timeOperation == 2 && time < begin) {
                time = begin * 2 - time;
                _parameters->_timeOperation = 1;
                _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_timeOperation));
            }
            break;
        }
    }
    _parameters->_drawTime = time;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_drawTime));
    _insight->_worldTime = time;
}

void igViewerSceneInfoManager::resetFields(int persistent) {
    Core::igObject::resetFields(persistent);
    Insight::igViewerDefaults *options = Insight::igViewerDefaults::getInstance();
    _parameters->_showBoundingBox = options->showBBox;
    _parameters->_showNormals = options->showNormals;
    _parameters->_showGui = options->showUI;
    if (!options->showUI) _guiVisibility = ALL_HIDDEN;
    Insight::igViewerDefaults::releaseInstance();
    _viewManager->synchronizeParameters(_parameters);
    _viewerRenderer->setParameters(_parameters);
    _bboxRenderer->setParameters(_parameters);
    _normalsRenderer->setParameters(_parameters);
    _applicationController->_viewerRenderer = _viewerRenderer;
    _applicationController->_application = this;
    _applicationController->setModel(_parameters);
    _parameters->_disables->setBitCount(12);
    igBitMask *disables = _parameters->_disables;
    memset(disables->_data, 0, disables->_count * 4);
    _hotKeyReceiver->appendHotKey(Display::igKey::F, _guiFactory->createAction(this, &igViewerSceneInfoManager::fitToObject));
    _hotKeyReceiver->appendHotKey(Display::igKey::D, _guiFactory->createAction(this, &igViewerSceneInfoManager::dumpViewMatrix));
    _hotKeyReceiver->appendHotKey(Display::igKey::C, Display::igController::BUTTON_15, _guiFactory->createAction(this, &igViewerSceneInfoManager::centerOnObject));
    _hotKeyReceiver->appendHotKey(Display::igKey::H, Display::igController::BUTTON_12, _guiFactory->createAction(this, &igViewerSceneInfoManager::toggleGuiVisibility));
    _hotKeyReceiver->appendHotKey(Display::igController::BUTTON_3, _guiFactory->createAction(this, &igViewerSceneInfoManager::play));
    _hotKeyReceiver->appendHotKey(Display::igController::BUTTON_0, _guiFactory->createAction(this, &igViewerSceneInfoManager::stop));
    _hotKeyReceiver->appendHotKey(Display::igKey::M, _guiFactory->createAction(this, &igViewerSceneInfoManager::switchToMaya));
    _hotKeyReceiver->appendHotKey(Display::igKey::W, _guiFactory->createAction(this, &igViewerSceneInfoManager::toggleWireframe));
    _hotKeyReceiver->appendHotKey(Display::igKey::R, Display::igController::BUTTON_10, _guiFactory->createAction(this, &igViewerSceneInfoManager::switchToRotate));
    _hotKeyReceiver->appendHotKey(Display::igKey::T, Display::igController::BUTTON_11, _guiFactory->createAction(this, &igViewerSceneInfoManager::switchToTranslate));
    _hotKeyReceiver->appendHotKey(Display::igKey::P, _guiFactory->createAction(this, &igViewerSceneInfoManager::switchToPick));
    _hotKeyReceiver->appendHotKey(Display::igController::BUTTON_1, _guiFactory->createAction(this, &igViewerSceneInfoManager::saveHomeView));
    _hotKeyReceiver->appendHotKey(Display::igController::BUTTON_2, _guiFactory->createAction(this, &igViewerSceneInfoManager::restoreHomeView));
}

void igViewerSceneInfoManager::registerToInsight() {
    generateGui();
    _gui->setRootComponent(_rootComponent);

    Gui::igEventDispatcher *dispatcher = _insight->_dispatcher;
    dispatcher->appendReceiverDependency(_insight->_windowResizeReceiver, _gui);
    dispatcher->appendReceiverDependency(_gui, _hotKeyReceiver);
    dispatcher->appendReceiverDependency(_hotKeyReceiver, _viewManager);
    dispatcher->appendReceiver(_viewManager);
    dispatcher->appendReceiver(_hotKeyReceiver);

    igStringRef clearDoneCP = "Clear done";
    igStringRef scenesDoneCP = "Scenes done";
    igStringRef overlaysDoneCP = "Overlays done";

    _insight->appendRendererDependency((Core::igObject *)clearDoneCP.p, _normalsRenderer);
    _insight->appendRendererDependency(_normalsRenderer, _viewerRenderer);
    _insight->appendRendererDependency(_viewerRenderer, _bboxRenderer);
    _insight->appendRendererDependency(_bboxRenderer, (Core::igObject *)scenesDoneCP.p);
    _insight->appendRendererDependency((Core::igObject *)scenesDoneCP.p, _gui->_renderer);
    _insight->appendRendererDependency(_gui->_renderer, (Core::igObject *)overlaysDoneCP.p);
    _insight->appendRendererDependency((Core::igObject *)overlaysDoneCP.p, _flushRenderer);

    igSmartPointer<Insight::igMessageDefaultReceiver> receiver = Insight::igMessageDefaultReceiver::_instantiateRef();
    Insight::igMessageHandlerFunction func = (Insight::igMessageHandlerFunction)&igViewerRenderer::viewportResized;
    receiver->setMessageHandling(_viewerRenderer, func);
    igMetaObject *messageType = Insight::igViewportResizedMessage::getClassTypeSafe();
    _insight->_messenger->registerReceiver(receiver, messageType);

    _insight->appendRenderer(_viewerRenderer);
    if (_parameters->_showNormals) _insight->appendRenderer(_normalsRenderer);
    if (_parameters->_showBoundingBox) _insight->appendRenderer(_bboxRenderer);
    if (_parameters->_flushFrames) _insight->appendRenderer(_flushRenderer);
    updateGuiVisibility();
    _insight->schedule(this);
}

void igViewerSceneInfoManager::unRegisterFromInsight() {
    _insight->removeRenderer(_gui->_renderer);
    _insight->removeRenderer(_bboxRenderer);
    _insight->removeRenderer(_normalsRenderer);
    _insight->removeRenderer(_viewerRenderer);
    _insight->removeRenderer(_flushRenderer);
    _insight->unschedule(this);
}

void igViewerSceneInfoManager::checkClipping() {
    if (hasGeometry(_viewerRenderer->_sceneOutput)) return;
    resetPlanes();
}

void igViewerSceneInfoManager::update() {
    updateDrawTime();
    long long frameTime = _insight->_frameTime;
    if (_clippingCheckFrame == _insight->_frames) checkClipping();
    _viewManager->setFrameTime(frameTime);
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
        Insight::igViewerDefaults *options = Insight::igViewerDefaults::getInstance();
        if (sceneInfo != 0 && sceneInfo->_animationBegin == 0 && sceneInfo->_animationEnd == 0) {
            sceneInfo->updateAnimationTime();
        }
        if (!sceneInfo->_cameras) sceneInfo->updateCameraList();
        _parameters->_scene->appendChild(sceneInfo->_sceneGraph);
        _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_scene));
        _viewerRenderer->updateScene();
        bool useSceneUpVector = false;
        float x = options->upVector[0];
        bool upVectorUnset = false;
        if (!(x != g_vec3Zero[0])) { if (!(options->upVector[1] != g_vec3Zero[1])) { upVectorUnset = true; } }
        if (upVectorUnset && options->upVector[2] == g_vec3Zero[2]) {
            useSceneUpVector = true;
        }
        if (useSceneUpVector) {
            igViewerParameters *parameters = _parameters;
            parameters->_upVector[0] = sceneInfo->_upVector[0];
            parameters->_upVector[1] = sceneInfo->_upVector[1];
            parameters->_upVector[2] = sceneInfo->_upVector[2];
        } else {
            igViewerParameters *parameters = _parameters;
            parameters->_upVector[0] = x;
            parameters->_upVector[1] = options->upVector[1];
            parameters->_upVector[2] = options->upVector[2];
        }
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
    _insight->removeRenderer(_gui->_renderer);
    _insight->_dispatcher->removeReceiver(_gui);
    _guiVisibility = ALL_HIDDEN;
}

void igViewerSceneInfoManager::updateNormalsVisibility() {
    _insight->removeRenderer(_normalsRenderer);
}

void igViewerSceneInfoManager::updateBBoxVisibility() {
    _insight->removeRenderer(_bboxRenderer);
}

void igViewerSceneInfoManager::updateFlushFrames() {
    _insight->removeRenderer(_flushRenderer);
}

void igViewerSceneInfoManager::selectObject() {
}

void igViewerSceneInfoManager::resetView() {
    _parameters->_operationMode = 1;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_operationMode));
    _viewManager->setSceneUpVector((const float *)&_parameters->_upVector);
    _viewManager->frameObject(_parameters->_scene);
}

void igViewerSceneInfoManager::resetParams() {
    resetView();
    _viewManager->applyOptions(_parameters->_scene);
    saveHomeView();
    _viewerRenderer->resetParameters();

    _parameters->_selectedObject = 0;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_selectedObject));

    _parameters->_timeOperation = 1;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_timeOperation));
    Insight::igViewerDefaults *options = Insight::igViewerDefaults::getInstance();
    if (_parameters->_cameras->getCount() > 0 && options->autoSelectCamera) {
        _parameters->_operationMode = _parameters->_firstCameraMode;
    } else {
        _parameters->_operationMode = 1;
    }
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_operationMode));
    Insight::igViewerDefaults::releaseInstance();
}

void igViewerSceneInfoManager::saveHomeView() {
}

void igViewerSceneInfoManager::restoreHomeView() {
}

void igViewerSceneInfoManager::resetPlanes() {
}

void igViewerSceneInfoManager::debugZoomOut() {
}

void igViewerSceneInfoManager::play() {
    _parameters->_timeOperation = 1;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_timeOperation));
}

void igViewerSceneInfoManager::stop() {
    _parameters->_timeOperation = 0;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_timeOperation));
}

void igViewerSceneInfoManager::switchToRotate() {
    _parameters->_operationMode = 1;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_operationMode));
}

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
    _viewManager->centerSelection(false);
}

void igViewerSceneInfoManager::fitToObject() {
    _viewManager->fitSelection();
}

void igViewerSceneInfoManager::dumpViewMatrix() {
    _viewManager->printViewMatrix();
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

void igViewerSceneInfoManager::updateDisable(int index) {
}

void igViewerSceneInfoManager::updateOperationMode() {
    igViewerParameters *parameters = _parameters;
    int operationMode = parameters->_operationMode;
    switch (operationMode) {
    case 0: {
        igSmartPointer<igPickMode> mode = igPickMode::_instantiateRef();
        mode->setCursor(_guiFactory->createCursor(1));
        mode->setParameters(_parameters);
        mode->setGuiSystem(_gui);
        _viewManager->setViewMode(mode);
        break;
    }
    case 2: {
        igSmartPointer<igFlyMode> mode = igFlyMode::_instantiateRef();
        mode->setWindow(_insight->_window);
        _viewManager->setViewMode(mode);
        break;
    }
    case 1: {
        igSmartPointer<igRotateMode> mode = igRotateMode::_instantiateRef();
        _viewManager->setViewMode(mode);
        break;
    }
    case 3: {
        igSmartPointer<igRotateMode> mode = igRotateMode::_instantiateRef();
        mode->_maya = true;
        _viewManager->setViewMode(mode);
        break;
    }
    default:
        int i = parameters->_firstCameraMode;
        if (operationMode >= i) {
            i = operationMode - i;
            igSmartPointer<igCameraMode> mode = igCameraMode::_instantiateRef();
            mode->setCameraPath(_parameters->_cameras->get(i));
            _viewManager->setViewMode(mode);
            _clippingCheckFrame = _insight->_frames + 1;
        }
        break;
    }
}

void igViewerSceneInfoManager::begin() {
}

void igViewerSceneInfoManager::end() {
}

void igViewerSceneInfoManager::generateGui() {
}

void igViewerSceneInfoManager::updateCameraMenu() {
}

void igViewerAction::doIt()
{
    ViewerActionBinding *action = (ViewerActionBinding *)this;
    ActionFunction function = action->function;
    (action->target->*function)();
}
}
}

namespace Gap {
namespace Viewer {

void igStatisticsItem::notify(const igNotifyEvent &event)
{

}

void igViewerStatisticsManager::constructFields(int flag)
{

}

void igViewerStatisticsManager::destructFields()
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

DisableFeature g_viewerDisableFeatures[12] = {
    DisableFeature(true, 0, "texture"),
    DisableFeature(true, 1, "lighting"),
    DisableFeature(true, 2, "blending"),
    DisableFeature(true, 3, "texture matrix"),
    DisableFeature(true, 4, "fog"),
    DisableFeature(true, 5, "depth test"),
    DisableFeature(true, 6, "vertex blending"),
    DisableFeature(true, 10, "VU1 vertex blending"),
    DisableFeature(true, 12, "VU1 particle rendering"),
    DisableFeature(true, 7, "alpha test"),
    DisableFeature(true, 8, "clipping"),
    DisableFeature(true, 9, "cullface")
};
