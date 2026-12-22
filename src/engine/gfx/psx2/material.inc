void p2Material::reset() {
    diffuse[0] = g_vec4Zero[0];
    diffuse[1] = g_vec4Zero[1];
    diffuse[2] = g_vec4Zero[2];
    diffuse[3] = g_vec4Zero[3];
    ambient[0] = g_vec4Zero[0];
    ambient[1] = g_vec4Zero[1];
    ambient[2] = g_vec4Zero[2];
    ambient[3] = g_vec4Zero[3];
    emission[0] = g_vec4Zero[0];
    emission[1] = g_vec4Zero[1];
    emission[2] = g_vec4Zero[2];
    emission[3] = g_vec4Zero[3];
    specular[0] = g_vec4Zero[0];
    specular[1] = g_vec4Zero[1];
    specular[2] = g_vec4Zero[2];
    specular[3] = g_vec4Zero[3];
    shininess = 0.0f;
    flags = P2_MATERIAL_CHANGED;
    colorMode = IG_GFX_MATERIAL_COMPONENT_NONE;
    slot = 0;
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::setMaterialDiffuse(const igVec4f &d) {
    float *cur = _currentMaterial->diffuse;
    if (colorEqual(cur, d.vec)) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_DIFFUSE) += 1;
    }
    p2Material *material = _currentMaterial;
    copyColor(material->diffuse, d);
    commitMaterial(_currentMaterial);
}

void igPsx2VisualContext::getMaterialDiffuse(igVec4f &d) const {
    const p2Material *material = _currentMaterial;
    copyColor(d, material->diffuse);
}

void igPsx2VisualContext::setMaterialAmbient(const igVec4f &a) {
    unsigned old, *f;
    p2Material *material = _currentMaterial;
    if (*(const igVec4f *)material->ambient == a) redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_AMBIENT)++;
    material = _currentMaterial;
    copyColor(material->ambient, a);
    material = _currentMaterial;
    f = &material->flags;
    old = material->flags;
    if (a.vec[0] != 0.0f || a.vec[1] != 0.0f || a.vec[2] != 0.0f) *f |= P2_MATERIAL_AMBIENT;
    else *f = old & ~(unsigned)P2_MATERIAL_AMBIENT;
    material = _currentMaterial;
    f = &material->flags;
    if (old != material->flags) *f = material->flags | P2_MATERIAL_CHANGED;
    commitMaterial(_currentMaterial);
}

void igPsx2VisualContext::getMaterialAmbient(igVec4f &a) const {
    const p2Material *material = _currentMaterial;
    copyColor(a, material->ambient);
}

void igPsx2VisualContext::setMaterialEmissive(const igVec4f &e) {
    if (colorEqual(_currentMaterial->emission, e.vec)) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_EMMISIVE) += 1;
    }
    p2Material *material = _currentMaterial;
    copyColor(material->emission, e);
    commitMaterial(_currentMaterial);
}

void igPsx2VisualContext::getMaterialEmissive(igVec4f &d) const {
    const p2Material *material = _currentMaterial;
    copyColor(d, material->emission);
}

void igPsx2VisualContext::setMaterialSpecular(const igVec4f &s) {
    p2Material *material = _currentMaterial;
    float *current = material->specular;
    bool same = current[0] == s.vec[0] && current[1] == s.vec[1] && current[2] == s.vec[2] && current[3] == s.vec[3];
    if (same) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SPECULAR) += 1;
    }
    material = _currentMaterial;
    copyColor(material->specular, s);
    material = _currentMaterial;
    unsigned *flags = &material->flags;
    unsigned old = *flags;
    if (s.vec[0] != 0.0f || s.vec[1] != 0.0f || s.vec[2] != 0.0f) {
        *flags = *flags | P2_MATERIAL_SPECULAR;
    } else {
        *flags = old & ~P2_MATERIAL_SPECULAR;
    }
    material = _currentMaterial;
    flags = &material->flags;
    if (old != *flags) {
        *flags = *flags | P2_MATERIAL_CHANGED;
    }
    commitMaterial(_currentMaterial);
}

void igPsx2VisualContext::getMaterialSpecular(igVec4f &s) const {
    const p2Material *material = _currentMaterial;
    copyColor(s, material->specular);
}

void igPsx2VisualContext::setMaterialShininess(float sh) {
    if (_currentMaterial->shininess == sh) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SHININESS) += 1;
    }
    _currentMaterial->shininess = sh;
    commitMaterial(_currentMaterial);
}

float igPsx2VisualContext::getMaterialShininess() const {
    return _currentMaterial->shininess;
}

void igPsx2VisualContext::setMaterial(const igVec4f &ambient, const igVec4f &diffuse, const igVec4f &specular, const igVec4f &emission, const float shininess) {
    if (colorEqual(_currentMaterial->diffuse, diffuse.vec)) redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_DIFFUSE) += 1;
    if (colorEqual(_currentMaterial->ambient, ambient.vec)) redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_AMBIENT) += 1;
    if (colorEqual(_currentMaterial->emission, emission.vec)) redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_EMMISIVE) += 1;
    if (colorEqual(_currentMaterial->specular, specular.vec)) redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SPECULAR) += 1;
    if (_currentMaterial->shininess == shininess) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SHININESS) += 1;
    }
    { p2Material *m = _currentMaterial; m->diffuse[0] = diffuse[0]; m->diffuse[1] = diffuse[1]; m->diffuse[2] = diffuse[2]; m->diffuse[3] = diffuse[3]; }
    { p2Material *m = _currentMaterial; m->ambient[0] = ambient[0]; m->ambient[1] = ambient[1]; m->ambient[2] = ambient[2]; m->ambient[3] = ambient[3]; }
    { p2Material *m = _currentMaterial; m->emission[0] = emission[0]; m->emission[1] = emission[1]; m->emission[2] = emission[2]; m->emission[3] = emission[3]; }
    { p2Material *m = _currentMaterial; m->specular[0] = specular[0]; m->specular[1] = specular[1]; m->specular[2] = specular[2]; m->specular[3] = specular[3]; }
    _currentMaterial->shininess = shininess;
    {
        unsigned oldFlags = _currentMaterial->flags;
        if (specular[0] != 0.0f || specular[1] != 0.0f || specular[2] != 0.0f) {
            _currentMaterial->flags = _currentMaterial->flags | P2_MATERIAL_SPECULAR;
        } else {
            _currentMaterial->flags = oldFlags & ~P2_MATERIAL_SPECULAR;
        }
        if (ambient[0] != 0.0f || ambient[1] != 0.0f || ambient[2] != 0.0f) {
            _currentMaterial->flags = _currentMaterial->flags | P2_MATERIAL_AMBIENT;
        } else {
            _currentMaterial->flags = _currentMaterial->flags & ~P2_MATERIAL_AMBIENT;
        }
        if (oldFlags != _currentMaterial->flags) {
            _currentMaterial->flags = _currentMaterial->flags | P2_MATERIAL_CHANGED;
        }
    }
    commitMaterial(_currentMaterial);
}

void igPsx2VisualContext::setMaterialSlot(int slot) {
    if (_currentMaterial->slot == slot) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SIDE) += 1;
    }
    _currentMaterial->slot = slot;
}

void igPsx2VisualContext::setMaterialSpecularState(bool enable)
{
    if (_materialSpecularState == (enable & 0xFF))
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SPECULAR_STATE) += 1;
    _materialSpecularState = enable;
    p2SetMaterialSpecularState((unsigned char)enable);
}

void igPsx2VisualContext::setMaterialColorMode(IG_GFX_MATERIAL_COMPONENT mode) {
    if (_currentMaterial->colorMode == mode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_COLOR_MODE) += 1;
    }
    _currentMaterial->colorMode = mode;
    switch (mode) {
    case IG_GFX_MATERIAL_COMPONENT_NONE:
        p2DisableCapability(P2_CAP_COLOUR_MATERIAL);
        p2SetLightingMode(P2_COLOUR_IS_NONE);
        return;
    case IG_GFX_MATERIAL_COMPONENT_AMBIENT:
        p2EnableCapability(P2_CAP_COLOUR_MATERIAL);
        p2SetLightingMode(P2_COLOUR_IS_AMBIENT);
        break;
    case IG_GFX_MATERIAL_COMPONENT_DIFFUSE:
        p2EnableCapability(P2_CAP_COLOUR_MATERIAL);
        p2SetLightingMode(P2_COLOUR_IS_DIFFUSE);
        break;
    case IG_GFX_MATERIAL_COMPONENT_AMBIENT_AND_DIFFUSE:
        p2EnableCapability(P2_CAP_COLOUR_MATERIAL);
        p2SetLightingMode(P2_COLOUR_IS_AMBIENT_AND_DIFFUSE);
        break;
    case IG_GFX_MATERIAL_COMPONENT_SPECULAR:
        p2EnableCapability(P2_CAP_COLOUR_MATERIAL);
        p2SetLightingMode(P2_COLOUR_IS_SPECULAR);
        break;
    case IG_GFX_MATERIAL_COMPONENT_EMISSIVE:
        p2EnableCapability(P2_CAP_COLOUR_MATERIAL);
        p2SetLightingMode(P2_COLOUR_IS_EMISSION);
        break;
    }
}

IG_GFX_MATERIAL_COMPONENT igPsx2VisualContext::getMaterialColorMode() const {
    return (IG_GFX_MATERIAL_COMPONENT)_currentMaterial->colorMode;
}

void igPsx2VisualContext::setSceneAmbient(const igVec4f &sceneAmbient) {
    if (colorEqual(_currentMaterial->color, sceneAmbient.vec)) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SCENE_AMBIENT) += 1;
    }
    p2Material *material = _currentMaterial;
    copyColor(material->color, sceneAmbient);
    p2SetLightingColor(sceneAmbient.vec);
}

void igPsx2VisualContext::getSceneAmbient(igVec4f &sceneAmbient) const {
    const p2Material *material = _currentMaterial;
    copyColor(sceneAmbient, material->color);
}

void igPsx2VisualContext::commitMaterial(p2Material *material) {
    p2SetMaterial(material->slot, material);
    p2SetLightingColor(_currentMaterial->color);
}
}
}
