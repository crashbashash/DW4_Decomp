#include "dw4/core/igSmartPointer.h"
#include "dw4/insight/igCommandLine.h"
#include "dw4/support/reflected.h"
#include "dw4/viewer/DisableFeature.h"
#include "dw4/viewer/igViewerRenderer.h"

#include "dw4/core/igObject.h"
#include "dw4/scenegraph/igTransform.h"
#include "dw4/scenegraph/igLightSet.h"
#include "dw4/scenegraph/igGroup.h"
#include "dw4/scenegraph/igAttrStackManager.h"
#include "dw4/scenegraph/igFrustCullTraversal.h"
#include "dw4/scenegraph/igCommonTraversal.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igStringRef.h"
#include "dw4/attrs/igColorAttr.h"
#include "dw4/attrs/igAlphaFunctionAttr.h"
#include "dw4/attrs/igLightStateAttr.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/viewer/igViewerParameters.h"
#include "dw4/gfx/GfxMetaEnums.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/attrs/igViewportAttr.h"
#include "dw4/attrs/igAttrPool.h"
#include "dw4/maths/igMatrix44f.h"

extern "C" int igViewerRenderer_ObjectsTraverseNodeSelect(igTraversal *traversal, Gap::Sg::igNode *node);

static inline void removeAttr(Gap::Sg::igAttrSet *set, Gap::Attrs::igAttr *attribute) {
    set->getAttrs()->removeByValue(attribute, 0);
}

/* The attribute in `set` of the same class as `attribute`. */
extern "C" Gap::Attrs::igAttr *igViewerRenderer_FindAttrFromType(Gap::Attrs::igAttr *attribute, Gap::Sg::igAttrSet *set) {
    Gap::Core::igObjectRefMetaField *field = Gap::Core::igObjectRefMetaField::dynamicCast(
        (Gap::Core::igObject *)igMetaObject_FindFieldByName(Gap::Attrs::igAttr::getClassMeta(), "_meta"));
    return (Gap::Attrs::igAttr *)set->getAttrs()->search(field, (Gap::Core::igObject *)attribute->getMeta());
}

/* Replaces the attribute of `attribute`'s class in `set` by the shared pool's copy of `attribute`. */
extern "C" bool igViewerRenderer_UpdateSharedAttr(Gap::Attrs::igAttr *attribute, Gap::Sg::igAttrSet *set) {
    Gap::Attrs::igAttr *found = igViewerRenderer_FindAttrFromType(attribute, set);
    if (found) {
        removeAttr(set, found);
        igSmartPointer<Gap::Attrs::igAttr> unifiedAttr = Gap::Attrs::igAttrPool::getStaticAttrPool()->getSharedAttr(igSmartPointer<Gap::Attrs::igAttr>(attribute, kRetainReference));
        set->getAttrs()->append(unifiedAttr);
        return true;
    }
    return false;
}

extern "C" void igViewerRenderer_TransferAttrFromType(Gap::Sg::igAttrSet *from, Gap::Sg::igAttrSet *to, Gap::Attrs::igAttr *attribute) {
    Gap::Attrs::igAttr *found = igViewerRenderer_FindAttrFromType(attribute, from);
    if (found) {
        removeAttr(from, found);
        to->getAttrs()->append(found);
    }
}

int igViewerRenderer_ObjectsTraverseNodeSelect(igTraversal *traversal, Gap::Sg::igNode *node) {
    if (node->_flags & Gap::Sg::igNode::HAS_LIGHT) {
        if (node->getMeta() == Gap::Sg::igTransform::getClassMeta() || node->getMeta() == Gap::Sg::igLightSet::getClassMeta()) return 0;
        if (node->isOfType(Gap::Sg::igGroup::getClassMeta())) return 2;
    }
    return 1;
}

namespace Gap {
namespace Viewer {

void igViewerRenderer::pushLightStates() {
    Sg::igAttrStackManager *stackManager = _sceneTraversal->_attrStack;
    stackManager->pushLightState(_headlightStateAttr);

    if (stackManager->_simpleLightMgr) return;
    if (_parameters->_useSceneLights) return;

    const int lightCount = _lightStateList->getCount();
    for (int i = 0; i < lightCount; i++) {
        stackManager->pushLightState(_lightStateList->get(i), true);
    }
}

void igViewerRenderer::popLightStates() {
    Sg::igAttrStackManager *stackManager = _sceneTraversal->_attrStack;
    stackManager->popLightState(_headlightStateAttr);

    if (stackManager->_simpleLightMgr) return;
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
            if (g_viewerDisableFeatures[i].supported && _parameters->_disables->isOn(i)) {
                _disableExtension->setDisableCapability(
                    (Gfx::igDisableExt::IG_GFX_DISABLE_STATE)g_viewerDisableFeatures[i].feature, true);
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
            if (g_viewerDisableFeatures[i].supported && _parameters->_disables->isOn(i)) {
                _disableExtension->setDisableCapability(
                    (Gfx::igDisableExt::IG_GFX_DISABLE_STATE)g_viewerDisableFeatures[i].feature, false);
            }
        }
    }
}

void igViewerRenderer::resetParameters() {
    Insight::igViewerDefaults *options = Insight::igViewerDefaults::getInstance();
    bool sceneHasLights = _lightList->getCount() > 0;
    if (options->autoSceneLights) {
        _parameters->_useSceneLights = sceneHasLights;
    } else {
        _parameters->_useSceneLights = options->sceneLights;
    }
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_useSceneLights));

    bool headLight;
    if (options->autoHeadLight) {
        headLight = !sceneHasLights;
    } else {
        headLight = options->headLight;
    }
    _parameters->_useHeadLight = headLight & !options->useHeadLightSpecular;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_useHeadLight));
    _parameters->_useHeadLightSpecular = headLight & options->useHeadLightSpecular;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_useHeadLightSpecular));

    _parameters->_alphaTest = options->alphaTest;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_alphaTest));
    _parameters->_alphaTestForce = options->forceAlphaTest;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_alphaTestForce));
    _parameters->_backFaceCulling = options->backFaceCullingMode;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_backFaceCulling));
    _parameters->_backFaceCullingForce = options->forceBackFaceCulling;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_backFaceCullingForce));
    _parameters->_wireframe = options->wireframeMode;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_wireframe));
    _parameters->_wireframeForce = options->forceWireframe;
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
    _parameters->_transparencyMode = 0;
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_transparencyMode));

    Insight::igViewerDefaults::releaseInstance();
}

void igViewerRenderer::resetFields(int persistent) {
    igSmartPointer<Attrs::igColorAttr> color = Attrs::igColorAttr::_instantiateRef();
    color->set(igVec4f(1.0f, 1.0f, 1.0f, 1.0f));

    Insight::igViewerDefaults *options = Insight::igViewerDefaults::getInstance();

    igSmartPointer<Attrs::igAlphaFunctionAttr> alphaFunctionAttr = Attrs::igAlphaFunctionAttr::_instantiateRef();
    alphaFunctionAttr->setAlphaFunc(IG_GFX_ALPHA_FUNCTION_GREATER);
    alphaFunctionAttr->setRefValue(options->alphaTestReference);

    _headlightAttr->setDiffuse(options->headLightDiffuse);
    _headlightAttr->setSpecular(g_vec4Zero);
    _headlightAttr->setAmbient(options->headLightAmbient);
    igVec3f direction;
    direction[0] = -g_vec3ZAxis[0];
    direction[1] = -g_vec3ZAxis[1];
    direction[2] = -g_vec3ZAxis[2];
    _headlightAttr->setDirection(direction);
    Attrs::igLightAttr *headlight = _headlightAttr;
    headlight->_lightType = 0;
    headlight->_changed = 1;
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
    _headlightSet->_lights->append(_headlightAttr);

    _attrSet->appendChild(_attrSetOverride);

    _lightTraversal->setNodeSelectFunctionState(true);
    _lightTraversal->setNodeSelectFunction((igTravNodeSelectFunction *)&igViewerRenderer_ObjectsTraverseNodeSelect);
    _lightTraversal->setUserTimeState(true);

    igSmartPointer<Sg::igFrustCullTraversal> sceneTraversal = Sg::igFrustCullTraversal::_instantiateRef();
    sceneTraversal->setUserTimeState(true);
    sceneTraversal->setOuterFrustCullScale(1.1f);
    _sceneTraversal = sceneTraversal;
}

void igViewerRenderer::viewportResized(igMessage *message) {
    Sg::igFrustCullTraversal *traversal = (Sg::igFrustCullTraversal *)_sceneTraversal.get();
    traversal->_attrStack->setup(Attrs::igViewportAttr::getClassMeta(), traversal->getDefaultManager(),
                                 traversal->getCapabilityManager());
}

void igViewerRenderer::updatePerspective() {
    _sceneTraversal->setPerspective(_parameters->_hfov, -1.0f, _parameters->_ratio, _parameters->_nearPlane, _parameters->_farPlane);
    igMatrix44f_Copy((float *)&_parameters->_projectionMatrix, (const float *)&((Sg::igFrustCullTraversal *)_sceneTraversal.get())->_projMat);
    _parameters->notifyAllViews(igNotifyEvent(igViewerParameters::k_projectionMatrix));
}

void igViewerRenderer::updateViewMatrix() {
    igMatrix44f m = _parameters->_viewMatrix;
    _sceneTraversal->setViewMatrix(&m);
    _lightTraversal->setViewMatrix(&m);
    _headlightTransform->setMatrix(&((Sg::igFrustCullTraversal *)_sceneTraversal.get())->_viewMatInv);
}

void igViewerRenderer::updateSorterParameters() {
    Sg::igSorter *sorter = _sceneTraversal->_sorter;
    int sorterMode = 0;
    if (_parameters->_sortTexture) sorterMode |= 0x20;
    if (_parameters->_sortTransparent) sorterMode |= 1;
    if (_parameters->_sortTransparentDistance) sorterMode |= 4;
    sorter->_mode &= sorterMode;
    sorter->_mode |= sorterMode;
    sorter->_transparencyDrawMode = _parameters->_transparencyMode;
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
        int count = lightSet->_lights->getCount();
        for (int i = 0; i < count; i++) _lightList->appendUnique(lightSet->_lights->get(i));
    }
}

void igViewerRenderer::updateLightState() {
    _lightingState = _parameters->_useSceneLights || _parameters->_useHeadLight || _parameters->_useHeadLightSpecular;

    if (_parameters->_useHeadLight || _parameters->_useHeadLightSpecular) {
        _headlightStateAttr->setState(true);
        if (_parameters->_useHeadLightSpecular) {
            Insight::igViewerDefaults *options = Insight::igViewerDefaults::getInstance();
            _headlightAttr->setSpecular(options->headLightSpecular);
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

void igViewerRenderer::updateAttr(igAttr *attribute) {
    if (!attribute) return;
    bool updated = igViewerRenderer_UpdateSharedAttr(attribute, _attrSetOverride);
    if (updated) return;

    updated = igViewerRenderer_UpdateSharedAttr(attribute, _attrSet);
    if (!updated) {
        igSmartPointer<Attrs::igAttr> unifiedAttr = Attrs::igAttrPool::getStaticAttrPool()->getSharedAttr(igSmartPointer<Gap::Attrs::igAttr>(attribute, kRetainReference));
        _attrSet->getAttrs()->append(unifiedAttr);
    }
}

void igViewerRenderer::setOverride(igAttr *attr, bool override_) {
    if (override_) igViewerRenderer_TransferAttrFromType(_attrSet, _attrSetOverride, attr);
    else igViewerRenderer_TransferAttrFromType(_attrSetOverride, _attrSet, attr);
}

void igViewerRenderer::terminateDrawing() {
}
}
}
