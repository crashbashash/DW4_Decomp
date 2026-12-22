static inline float aspectOf(const Gap::Sg::igDOFShader &dof) { return dof._fHFOV / dof._fVFOV; }

/* The far edge of the in-focus region: the focus range pushed out by _fBlurriness percent of its distance from the near
 * plane. */
static inline float nearRegionFar(const Gap::Sg::igDOFShader &dof) { return dof._fFocusRange + dof._fBlurriness * (0.01f * (dof._fFocusRange - dof._fNearClip)); }

igProjectionMatrixAttr *g_depthOfFieldNearProjectionAttr;
igAttr *g_depthOfFieldBlurAttr0;
igAttr *g_depthOfFieldBlurAttr1;
igAttr *g_depthOfFieldBlurAttr3;
igAttr *g_depthOfFieldBlurAttr4;
igGeometry *g_depthOfFieldBlurQuad;
bool g_depthOfFieldCheckSupport = true;
igClearAttr *g_depthOfFieldClearAttr;
igAttr *g_depthOfFieldFarPassAttr0;
igAttr *g_depthOfFieldFarPassAttr1;
igAttr *g_depthOfFieldBlurPassAttr1;
igAttr *g_depthOfFieldBlurPassAttr2;
bool g_depthOfFieldSupported;
igAttr *g_depthOfFieldBlurAttr2;
igAttr *g_depthOfFieldFixedFunctionAttr;
igAttr *g_depthOfFieldPixelShaderAttr;
igAttr *g_depthOfFieldBlurPassAttr0;
igProjectionMatrixAttr *g_depthOfFieldFarProjectionAttr;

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

/* Draws the children with depth of field: first what lies past the focus range, then that picture blurred, on a quad
 * over the viewport, then the near part, sharp, over it. When switched off, or without the hardware for it, the
 * children are drawn once as they are.
 *
 * On the PS2 that is always so: isSupported says no. Nothing makes the attributes named by number either, so what
 * each of them sets is not known. */
void igDOFShader::shade(igCommonTraversal *ct)
{
    if (getChildCount() != 0) {
        if (_bEnabled && !(_fBlurriness <= 1.0f)) {
            igVisualContext *vc = ct->_vc;
            /* asked only once */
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
                /* the far part is cleared as the frame is */
                vc->getClearColor(color);
                float depth = vc->getClearDepth();
                g_depthOfFieldClearAttr->setColor(color);
                g_depthOfFieldClearAttr->setDepth(depth);
                ct->_sorter->beginCompoundRenderPackage(false);
                /* the far part: the children, from the focus range to the far plane */
                manager->pushOverride(g_depthOfFieldFarPassAttr0);
                manager->pushOverride(g_depthOfFieldFarPassAttr1);
                ct->_sorter->closeDisplayList(manager);
                manager->pushOverride(g_depthOfFieldClearAttr);
                manager->pushOverride(g_depthOfFieldFarProjectionAttr);
                igTraverseGroup(ct, this);
                manager->popOverride(g_depthOfFieldFarProjectionAttr);
                manager->popOverride(g_depthOfFieldClearAttr);
                manager->popOverride(g_depthOfFieldFarPassAttr1);
                manager->popOverride(g_depthOfFieldFarPassAttr0);
                ct->_sorter->closeDisplayList(manager);
                /* the blur: the quad, by a pixel shader or without one */
                manager->pushOverride(g_depthOfFieldBlurPassAttr1);
                manager->pushOverride(g_depthOfFieldBlurPassAttr0);
                manager->pushOverride(g_depthOfFieldBlurPassAttr2);
                ct->_sorter->closeDisplayList(manager);
                manager->pushOverride(g_depthOfFieldBlurAttr0);
                manager->pushOverride(g_depthOfFieldBlurAttr1);
                if (vc->getCapability(IG_GFX_CAPABILITY_HARDWARE_PIXEL_SHADER_SUPPORT) != 0) {
                    manager->pushOverride(g_depthOfFieldPixelShaderAttr);
                } else {
                    manager->pushOverride(g_depthOfFieldFixedFunctionAttr);
                }
                manager->pushOverride(g_depthOfFieldBlurAttr2);
                manager->pushOverride(g_depthOfFieldBlurAttr3);
                manager->pushOverride(g_depthOfFieldBlurAttr4);
                ct->_sorter->addGeometry(g_depthOfFieldBlurQuad, manager);
                manager->popOverride(g_depthOfFieldBlurAttr4);
                manager->popOverride(g_depthOfFieldBlurAttr3);
                manager->popOverride(g_depthOfFieldBlurAttr2);
                if (vc->getCapability(IG_GFX_CAPABILITY_HARDWARE_PIXEL_SHADER_SUPPORT) != 0) {
                    manager->popOverride(g_depthOfFieldPixelShaderAttr);
                } else {
                    manager->popOverride(g_depthOfFieldFixedFunctionAttr);
                }
                manager->popOverride(g_depthOfFieldBlurAttr1);
                manager->popOverride(g_depthOfFieldBlurAttr0);
                manager->popOverride(g_depthOfFieldBlurPassAttr2);
                manager->popOverride(g_depthOfFieldBlurPassAttr0);
                manager->popOverride(g_depthOfFieldBlurPassAttr1);
                ct->_sorter->closeDisplayList(manager);
                /* the near part: the children again, up to the end of the focus range */
                manager->pushOverride(g_depthOfFieldNearProjectionAttr);
                igTraverseGroup(ct, this);
                manager->popOverride(g_depthOfFieldNearProjectionAttr);
                ct->_sorter->closeDisplayList(manager);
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
