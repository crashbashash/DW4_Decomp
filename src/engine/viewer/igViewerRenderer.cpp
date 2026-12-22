#include "dw4/attrs/igAlphaFunctionAttr.h"
#include "dw4/attrs/igAttrPool.h"
#include "dw4/attrs/igColorAttr.h"
#include "dw4/attrs/igViewportAttr.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/gui/igNotifyEvent.h"
#include "dw4/scenegraph/igFrustCullTraversal.h"
#include "dw4/viewer/igViewerRenderer.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/insight/igCommandLine.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/viewer/DisableInfo.h"

namespace Gap {
namespace Viewer {

/* Of the nodes that hold lights, goes into the transforms and light sets themselves; of other groups only the children are
 * visited, and everything else is skipped. */
static Sg::IG_TRAVERSAL_SELECT_NODE_RETURN ObjectsTraverseNodeSelectFunction(Sg::igTraversal *trav, Sg::igNode *node)
{
    if (node->_flags & Sg::igNode::HAS_LIGHT) {
        if (node->getMeta() == Sg::igTransform::getClassMeta() || node->getMeta() == Sg::igLightSet::getClassMeta()) return Sg::IG_SELECT_NODE_TRAVERSE;
        if (node->isOfType(Sg::igGroup::getClassMeta())) return Sg::IG_SELECT_NODE_PASS_THROUGH;
    }
    return Sg::IG_SELECT_NODE_IGNORE;
}

void igViewerRenderer::pushLightStates() {
    Sg::igAttrStackManager *stackManager = _sceneTraversal->getAttrStackManager();
    stackManager->pushLightState(_headlightStateAttr);

    if (stackManager->getSimpleLightManagementState()) return;
    if (_parameters->_useSceneLights) return;

    const int lightCount = _lightStateList->getCount();
    for (int i = 0; i < lightCount; i++) {
        stackManager->pushLightState(_lightStateList->get(i), true);
    }
}

void igViewerRenderer::popLightStates() {
    Sg::igAttrStackManager *stackManager = _sceneTraversal->getAttrStackManager();
    stackManager->popLightState(_headlightStateAttr);

    if (stackManager->getSimpleLightManagementState()) return;
    if (_parameters->_useSceneLights) return;

    const int lightCount = _lightStateList->getCount();
    for (int i = 0; i < lightCount; i++) {
        stackManager->popLightState(_lightStateList->get(i), true);
    }
}

void igViewerRenderer::traverse() {
    _visualContext->setMatrix(IG_GFX_MATRIX_STACK_PROJECTION, _parameters->_projectionMatrix);
    _visualContext->setViewMatrixHint(_parameters->_viewMatrix);
    _lightOutput = 0;
    _sceneOutput = 0;
    if (_parameters->_scene) {
        if (_lightingState) {
            _lightTraversal->reset();
            _lightTraversal->setTimeAsLong(_parameters->_drawTime);
            _lightTraversal->apply(_attrSet);
            _lightOutput = _lightTraversal->getOutput();
        }
        _sceneTraversal->reset();
        _sceneTraversal->setTimeAsLong(_parameters->_drawTime);
        pushLightStates();
        _sceneTraversal->apply(_attrSet);
        popLightStates();
        _sceneOutput = _sceneTraversal->getOutput();
    }
}

void igViewerRenderer::initializeDrawing() {
    _disableExtension = (Gfx::igDisableExt *)_visualContext->getExt("igDisableExt");
    _lightTraversal->setVisualContext(_visualContext);
    _sceneTraversal->setVisualContext(_visualContext);

    updatePerspective();
    updateViewMatrix();
    updateSorterParameters();
    updateLightState();
    updateLocalAttrs();
    updateScene();
}

void igViewerRenderer::draw() {
    const int disableInfoNum = _parameters->_disables->getBitCount();
    _visualContext->setMatrix(IG_GFX_MATRIX_STACK_PROJECTION, _parameters->_projectionMatrix);

    if (_disableExtension) {
        for (int i = 0; i < disableInfoNum; i++) {
            if (disableInfoList[i].available && _parameters->_disables->getBit(i)) {
                _disableExtension->setDisableCapability(
                    disableInfoList[i].id, true);
            }
        }
    }
    if (_lightOutput) {
        _lightOutput->apply(_visualContext);
    }
    if (_sceneOutput) {
        _sceneOutput->apply(_visualContext);
    }
    if (_disableExtension) {
        for (int i = 0; i < disableInfoNum; i++) {
            if (disableInfoList[i].available && _parameters->_disables->getBit(i)) {
                _disableExtension->setDisableCapability(
                    disableInfoList[i].id, false);
            }
        }
    }
}

void igViewerRenderer::resetParameters() {
    Insight::igViewerDefaults *defaults = Insight::igViewerDefaults::getInstance();
    bool sceneHasLights = _lightList->getCount() > 0;
    if (defaults->autoSceneLights) {
        _parameters->_useSceneLights = sceneHasLights;
    } else {
        _parameters->_useSceneLights = defaults->sceneLights;
    }
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_useSceneLights));

    bool headLight;
    if (defaults->autoHeadLight) {
        headLight = !sceneHasLights;
    } else {
        headLight = defaults->headLight;
    }
    _parameters->_useHeadLight = headLight & !defaults->useHeadLightSpecular;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_useHeadLight));
    _parameters->_useHeadLightSpecular = headLight & defaults->useHeadLightSpecular;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_useHeadLightSpecular));

    _parameters->_alphaTest = defaults->alphaTest;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_alphaTest));
    _parameters->_alphaTestForce = defaults->forceAlphaTest;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_alphaTestForce));
    _parameters->_backFaceCulling = defaults->backFaceCullingMode;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_backFaceCulling));
    _parameters->_backFaceCullingForce = defaults->forceBackFaceCulling;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_backFaceCullingForce));
    _parameters->_wireframe = defaults->wireframeMode;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_wireframe));
    _parameters->_wireframeForce = defaults->forceWireframe;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_wireframeForce));
    _parameters->_flatShading = false;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_flatShading));
    _parameters->_flatShadingForce = false;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_flatShadingForce));
    _parameters->_sortTexture = false;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_sortTexture));
    _parameters->_sortTransparent = true;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_sortTransparent));
    _parameters->_sortTransparentDistance = false;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_sortTransparentDistance));
    _parameters->_transparencyMode = Sg::igSorter::TRANSPARENCY_DRAW_DEFAULT;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_transparencyMode));

    Insight::igViewerDefaults::releaseInstance();
}

/* How much wider than the view the outer frustum is that the scene's boxes are tested against as well. */
static const float OUTER_FRUSTUM_SCALE = 1.1f;

/* Builds what every scene is drawn under: the states of the viewer's defaults, and the headlight, a directional light that
 * turns with the view. */
void igViewerRenderer::userResetFields(bool resetPersistent) {
    igSmartPointer<Attrs::igColorAttr> color = Attrs::igColorAttr::_instantiateRef();
    color->set(igVec4f(1.0f, 1.0f, 1.0f, 1.0f));

    Insight::igViewerDefaults *defaults = Insight::igViewerDefaults::getInstance();

    igSmartPointer<Attrs::igAlphaFunctionAttr> alphaFunctionAttr = Attrs::igAlphaFunctionAttr::_instantiateRef();
    alphaFunctionAttr->setAlphaFunc(IG_GFX_ALPHA_FUNCTION_GREATER);
    alphaFunctionAttr->setRefValue(defaults->alphaTestReference);

    _headlightAttr->setDiffuse(defaults->headLightDiffuse);
    _headlightAttr->setSpecular(g_vec4Zero);
    _headlightAttr->setAmbient(defaults->headLightAmbient);
    _headlightAttr->setDirection(-g_vec3ZAxis);
    _headlightAttr->setType(IG_GFX_LIGHT_TYPE_DIRECTIONAL);
    _headlightStateAttr->setLight(_headlightAttr);

    Insight::igViewerDefaults::releaseInstance();

    updateAttr(color);
    updateAttr(alphaFunctionAttr);
    updateAttr(_backFaceCullingAttr);
    updateAttr(_alphaTestAttr);
    updateAttr(_shadeModelAttr);
    updateAttr(_polygonModeAttr);
    updateAttr(_lightingAttr);

    _attrSet->appendChild(_headlightTransform);
    _headlightTransform->appendChild(_headlightSet);
    _headlightSet->appendLightAttr(_headlightAttr);

    _attrSet->appendChild(_attrSetOverride);

    _lightTraversal->setNodeSelectFunctionState(true);
    _lightTraversal->setNodeSelectFunction(ObjectsTraverseNodeSelectFunction);
    _lightTraversal->setUserTimeState(true);

    igSmartPointer<Sg::igFrustCullTraversal> sceneTraversal = Sg::igFrustCullTraversal::_instantiateRef();
    sceneTraversal->setUserTimeState(true);
    sceneTraversal->setOuterFrustCullScale(OUTER_FRUSTUM_SCALE);
    _sceneTraversal = sceneTraversal;
}

void igViewerRenderer::viewportResized(igMessage *message) {
    Sg::igAttrStackManager *asmgr = _sceneTraversal->getAttrStackManager();
    Attrs::igAttrDefaultManager *defmgr = _sceneTraversal->getDefaultManager();
    Gfx::igCapabilityManager *capmgr = _sceneTraversal->getCapabilityManager();
    asmgr->setup(Attrs::igViewportAttr::getClassMeta(), defmgr, capmgr);
}

void igViewerRenderer::updatePerspective() {
    _sceneTraversal->setPerspective(_parameters->_hfov, -1.0f, _parameters->_ratio, _parameters->_nearPlane, _parameters->_farPlane);
    _parameters->_projectionMatrix = *_sceneTraversal->getProjectionMatrix();
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_projectionMatrix));
}

void igViewerRenderer::updateViewMatrix() {
    igMatrix44f viewMatrix = _parameters->_viewMatrix;
    _sceneTraversal->setViewMatrix(&viewMatrix);
    _lightTraversal->setViewMatrix(&viewMatrix);
    _headlightTransform->setMatrix(_sceneTraversal->getInverseViewMatrix());
}

void igViewerRenderer::updateSorterParameters() {
    Sg::igSorter *sorter = _sceneTraversal->getSorter();
    int sorterMode = 0;
    if (_parameters->_sortTexture) sorterMode |= Sg::igSorter::SORT_OPAQUE_TEXTURE;
    if (_parameters->_sortTransparent) sorterMode |= Sg::igSorter::SORT_TRANSPARENT;
    if (_parameters->_sortTransparentDistance) sorterMode |= Sg::igSorter::SORT_TRANSPARENT_DISTANCE;
    sorter->clearMode(~sorterMode);
    sorter->setMode(sorterMode);
    sorter->setTransparencyDrawMode((Sg::igSorter::TRANSPARENCY_DRAW_MODE)_parameters->_transparencyMode);
}

void igViewerRenderer::updateScene() {
    if (_attrSetOverride->getChildCount() > 0) _attrSetOverride->removeChild(0);
    _lightStateList->removeAll();
    _lightList->removeAll();
    if (_parameters->_scene) {
        _attrSetOverride->appendChild(_parameters->_scene);
        findLights(_parameters->_scene);
    }
    int i;
    int count = _lightList->getCount();
    for (i = 0; i < count; ++i) {
        igSmartPointer<Attrs::igLightStateAttr> lightState = Attrs::igLightStateAttr::_instantiateRef();
        lightState->setLight(_lightList->get(i));
        lightState->setState(false);
        _lightStateList->append(lightState);
    }
    _sceneOutput = 0;
}

void igViewerRenderer::findLights(igNode *node) {
    if ((node->_flags & Sg::igNode::HAS_LIGHT) == 0) return;
    if (node->isOfType(Sg::igGroup::getClassMeta())) {
        Sg::igGroup *group = (Sg::igGroup *)node;
        int count = group->getChildCount();
        for (int i = 0; i < count; i++) findLights(group->getChild(i));
    } else if (node->isOfType(Sg::igLightSet::getClassMeta())) {
        Sg::igLightSet *lightSet = (Sg::igLightSet *)node;
        int count = lightSet->getLightCount();
        for (int i = 0; i < count; i++) _lightList->appendUnique(lightSet->getLight(i));
    }
}

void igViewerRenderer::updateLightState() {
    _lightingState = _parameters->_useSceneLights || _parameters->_useHeadLight || _parameters->_useHeadLightSpecular;

    if (_parameters->_useHeadLight || _parameters->_useHeadLightSpecular) {
        _headlightStateAttr->setState(true);
        if (_parameters->_useHeadLightSpecular) {
            Insight::igViewerDefaults *defaults = Insight::igViewerDefaults::getInstance();
            _headlightAttr->setSpecular(defaults->headLightSpecular);
            Insight::igViewerDefaults::releaseInstance();
        } else {
            _headlightAttr->setSpecular(g_vec4Zero);
        }
    } else {
        _headlightStateAttr->setState(false);
    }

    _lightingAttr->setState(_lightingState);
    updateAttr(_lightingAttr);
    setOverride(_lightingAttr, !_lightingState);
}

void igViewerRenderer::updateLocalAttrs() {
    _alphaTestAttr->setState(_parameters->_alphaTest);
    updateAttr(_alphaTestAttr);
    setOverride(_alphaTestAttr, _parameters->_alphaTestForce);

    _backFaceCullingAttr->setState(_parameters->_backFaceCulling);
    updateAttr(_backFaceCullingAttr);
    setOverride(_backFaceCullingAttr, _parameters->_backFaceCullingForce);

    _shadeModelAttr->setMode(_parameters->_flatShading ? IG_GFX_SHADING_MODE_FACET : IG_GFX_SHADING_MODE_SMOOTH);
    updateAttr(_shadeModelAttr);
    setOverride(_shadeModelAttr, _parameters->_flatShadingForce);

    _polygonModeAttr->setMode(_parameters->_wireframe ? IG_GFX_RENDER_MODE_LINES : IG_GFX_RENDER_MODE_FILL);
    updateAttr(_polygonModeAttr);
    setOverride(_polygonModeAttr, _parameters->_wireframeForce);
}

static Attrs::igAttr *findAttrFromType(Attrs::igAttr *attribute, Sg::igAttrSet *set)
{
    Core::igObjectRefMetaField *field = Core::igObjectRefMetaField::dynamicCast(
        Attrs::igAttr::getClassMeta()->getMetaField("_meta"));
    return set->getAttrs()->search(field, attribute->getMeta());
}

/* Replaces the attribute of `attribute`'s class in `set` by the shared pool's copy of `attribute`. */
static bool updateSharedAttr(Attrs::igAttr *attribute, Sg::igAttrSet *set)
{
    Attrs::igAttr *found = findAttrFromType(attribute, set);
    if (found) {
        set->removeAttr(found);
        igSmartPointer<Attrs::igAttr> unifiedAttr = Attrs::igAttrPool::getStaticAttrPool()->getSharedAttr(igSmartPointer<Attrs::igAttr>(attribute));
        set->appendAttr(unifiedAttr);
        return true;
    }
    return false;
}

static void transferAttrFromType(Sg::igAttrSet *from, Sg::igAttrSet *to, Attrs::igAttr *attribute)
{
    Attrs::igAttr *found = findAttrFromType(attribute, from);
    if (found) {
        from->removeAttr(found);
        to->appendAttr(found);
    }
}

void igViewerRenderer::updateAttr(igAttr *attribute) {
    if (!attribute) return;
    bool updated = updateSharedAttr(attribute, _attrSetOverride);
    if (updated) return;

    updated = updateSharedAttr(attribute, _attrSet);
    if (!updated) {
        igSmartPointer<Attrs::igAttr> unifiedAttr = Attrs::igAttrPool::getStaticAttrPool()->getSharedAttr(igSmartPointer<Attrs::igAttr>(attribute));
        _attrSet->appendAttr(unifiedAttr);
    }
}

void igViewerRenderer::setOverride(igAttr *attr, bool override_) {
    if (override_) transferAttrFromType(_attrSet, _attrSetOverride, attr);
    else transferAttrFromType(_attrSetOverride, _attrSet, attr);
}

void igViewerRenderer::terminateDrawing() {
}
}
}
