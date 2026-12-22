static inline float aspectOf(const Gap::Sg::igDOFShader &dof) { return dof._fHFOV / dof._fVFOV; }

/* The far edge of the in-focus region: the focus range pushed out by _fBlurriness percent of its distance from the near
 * plane. */
static inline float nearRegionFar(const Gap::Sg::igDOFShader &dof) { return dof._fFocusRange + dof._fBlurriness * (0.01f * (dof._fFocusRange - dof._fNearClip)); }

igClearAttr *g_depthOfFieldClearAttr;
igRenderDestinationAttr *g_depthOfFieldFarRenderDestinationAttr;
igSetRenderDestinationAttr *g_depthOfFieldSetFarRenderDestinationAttr;
igGeometry *g_depthOfFieldQuad;
igTextureStateAttr *g_depthOfFieldTextureStateAttr;
igTextureCoordSourceAttr *g_depthOfFieldTextureCoordSourceAttr;
igTextureFunctionAttr *g_depthOfFieldTextureFunctionAttr;
igTextureBindAttr *g_depthOfFieldFarTextureBindAttr;
igTextureBindAttr *g_depthOfFieldBlurredTextureBindAttr;
igProjectionMatrixAttr *g_depthOfFieldQuadProjectionAttr;
igProjectionMatrixAttr *g_depthOfFieldNearProjectionAttr;
igProjectionMatrixAttr *g_depthOfFieldFarProjectionAttr;
igDepthStateAttr *g_depthOfFieldDepthStateAttr;
igAlphaStateAttr *g_depthOfFieldAlphaStateAttr;
igModelViewMatrixAttr *g_depthOfFieldQuadModelViewAttr;
igLightingStateAttr *g_depthOfFieldLightingStateAttr;
bool g_depthOfFieldCheckSupport = true;
bool g_depthOfFieldSupported;

namespace Gap {
namespace Sg {

/* Completes the field of view from the aspect ratio and rebuilds the near-pass and far-pass projections. */
void igDOFShader::updateProjections()
{
    if (_fHFOV == -1.0f) {
        _fHFOV = _fVFOV * _fAspectRatio;
    } else if (_fVFOV == -1.0f) {
        _fVFOV = _fHFOV / _fAspectRatio;
    }
    igMatrix44f nearProjection;
    nearProjection.makePerspectiveProjectionRadians(degToRad(_fHFOV), degToRad(_fVFOV), aspectOf(*this), _fNearClip, nearRegionFar(*this));
    g_depthOfFieldNearProjectionAttr->setMatrix(nearProjection);
    igMatrix44f farProjection;
    farProjection.makePerspectiveProjectionRadians(degToRad(_fHFOV), degToRad(_fVFOV), aspectOf(*this), _fFocusRange, _fFarClip);
    g_depthOfFieldFarProjectionAttr->setMatrix(farProjection);
}

bool igDOFShader::isSupported(igCapabilityManager *capabilityManager)
{
    return false;
}

/* The three parts of a picture with depth of field. In each, pushOverride puts an attribute in force over what the children
 * set and popOverride takes it back; closeDisplayList writes out what is in force so far, so the order of the calls is the
 * order of the drawing. Nothing in this version makes the attributes; the game's GameCube and Xbox versions do. The GameCube
 * code, which draws exactly as this does, shows their classes, the Xbox code the values they get. */

/* The children from the focus range to the far plane, on a cleared picture, drawn into a texture. */
static inline void drawFarPart(igDOFShader *shader, igCommonTraversal *ct, igAttrStackManager *manager)
{
    manager->pushOverride(g_depthOfFieldFarRenderDestinationAttr);
    manager->pushOverride(g_depthOfFieldSetFarRenderDestinationAttr);
    ct->_sorter->closeDisplayList(manager);
    manager->pushOverride(g_depthOfFieldClearAttr);
    manager->pushOverride(g_depthOfFieldFarProjectionAttr);
    igTraverseGroup(ct, shader);
    manager->popOverride(g_depthOfFieldFarProjectionAttr);
    manager->popOverride(g_depthOfFieldClearAttr);
    manager->popOverride(g_depthOfFieldSetFarRenderDestinationAttr);
    manager->popOverride(g_depthOfFieldFarRenderDestinationAttr);
    ct->_sorter->closeDisplayList(manager);
}

/* Draws that texture over the whole picture, as a quad with a projection and a model-view matrix of its own, without depth test
 * and lighting. With pixel shaders it is a second texture, the far part blurred; the pass that blurs it is only in the Xbox
 * version. Without them it is the far part as it was drawn. */
static inline void drawFarPicture(igCommonTraversal *ct, igAttrStackManager *manager, igVisualContext *vc)
{
    manager->pushOverride(g_depthOfFieldAlphaStateAttr);
    manager->pushOverride(g_depthOfFieldQuadProjectionAttr);
    manager->pushOverride(g_depthOfFieldQuadModelViewAttr);
    ct->_sorter->closeDisplayList(manager);
    manager->pushOverride(g_depthOfFieldTextureStateAttr);
    manager->pushOverride(g_depthOfFieldTextureCoordSourceAttr);
    if (vc->getCapability(IG_GFX_CAPABILITY_HARDWARE_PIXEL_SHADER_SUPPORT) != 0) {
        manager->pushOverride(g_depthOfFieldBlurredTextureBindAttr);
    } else {
        manager->pushOverride(g_depthOfFieldFarTextureBindAttr);
    }
    manager->pushOverride(g_depthOfFieldTextureFunctionAttr);
    manager->pushOverride(g_depthOfFieldDepthStateAttr);
    manager->pushOverride(g_depthOfFieldLightingStateAttr);
    ct->_sorter->addGeometry(g_depthOfFieldQuad, manager);
    manager->popOverride(g_depthOfFieldLightingStateAttr);
    manager->popOverride(g_depthOfFieldDepthStateAttr);
    manager->popOverride(g_depthOfFieldTextureFunctionAttr);
    if (vc->getCapability(IG_GFX_CAPABILITY_HARDWARE_PIXEL_SHADER_SUPPORT) != 0) {
        manager->popOverride(g_depthOfFieldBlurredTextureBindAttr);
    } else {
        manager->popOverride(g_depthOfFieldFarTextureBindAttr);
    }
    manager->popOverride(g_depthOfFieldTextureCoordSourceAttr);
    manager->popOverride(g_depthOfFieldTextureStateAttr);
    manager->popOverride(g_depthOfFieldQuadModelViewAttr);
    manager->popOverride(g_depthOfFieldQuadProjectionAttr);
    manager->popOverride(g_depthOfFieldAlphaStateAttr);
    ct->_sorter->closeDisplayList(manager);
}

/* The children once more, sharp, from the near plane to a little past the focus range. */
static inline void drawNearPart(igDOFShader *shader, igCommonTraversal *ct, igAttrStackManager *manager)
{
    manager->pushOverride(g_depthOfFieldNearProjectionAttr);
    igTraverseGroup(ct, shader);
    manager->popOverride(g_depthOfFieldNearProjectionAttr);
    ct->_sorter->closeDisplayList(manager);
}

/* Draws the children with depth of field: what lies past the focus range, blurred, and the near part, sharp, over it. When
 * that is switched off, or the hardware cannot do it, the children are drawn once as they are; on the PS2 that is always so,
 * because isSupported says no. */
void igDOFShader::shade(igCommonTraversal *ct)
{
    if (getChildCount() != 0) {
        if (_bEnabled && !(_fBlurriness <= 1.0f)) {
            igVisualContext *vc = ct->_vc;
            /* the hardware is asked only once */
            if (g_depthOfFieldCheckSupport) {
                if (isSupported(ct->_capabilityManager) == true) {
                    g_depthOfFieldSupported = true;
                } else {
                    g_depthOfFieldSupported = false;
                }
                g_depthOfFieldCheckSupport = false;
            }
            if (g_depthOfFieldSupported) {
                igVec4f color;
                igAttrStackManager *manager = ct->_attrStack;
                if (_bChanged) {
                    updateProjections();
                    _bChanged = false;
                }
                /* the far part is cleared to the colour and depth the frame is */
                vc->getClearColor(color);
                float depth = vc->getClearDepth();
                g_depthOfFieldClearAttr->setColor(color);
                g_depthOfFieldClearAttr->setDepth(depth);
                /* one package, so that the sorter keeps the three parts in this order */
                ct->_sorter->beginCompoundRenderPackage(false);
                drawFarPart(this, ct, manager);
                drawFarPicture(ct, manager, vc);
                drawNearPart(this, ct, manager);
                ct->_sorter->endCompoundRenderPackage();
                return;
            }
        }
        ct->_sorter->beginCompoundRenderPackage(false);
        igTraverseGroup(ct, this);
        ct->_sorter->endCompoundRenderPackage();
    }
}
}
}
