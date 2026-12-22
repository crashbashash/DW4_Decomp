void igPsx2VisualContext_ResetMaterial(p2Material *material) {
    material->diffuse[0] = g_vec4Zero[0];
    material->diffuse[1] = g_vec4Zero[1];
    material->diffuse[2] = g_vec4Zero[2];
    material->diffuse[3] = g_vec4Zero[3];
    material->ambient[0] = g_vec4Zero[0];
    material->ambient[1] = g_vec4Zero[1];
    material->ambient[2] = g_vec4Zero[2];
    material->ambient[3] = g_vec4Zero[3];
    material->emission[0] = g_vec4Zero[0];
    material->emission[1] = g_vec4Zero[1];
    material->emission[2] = g_vec4Zero[2];
    material->emission[3] = g_vec4Zero[3];
    material->specular[0] = g_vec4Zero[0];
    material->specular[1] = g_vec4Zero[1];
    material->specular[2] = g_vec4Zero[2];
    material->specular[3] = g_vec4Zero[3];
    material->shininess = 0.0f;
    material->flags = P2_MATERIAL_CHANGED;
    material->colorMode = 0;
    material->slot = 0;
}

/* The material the context's setters edit: a record of its own, handed to p2SetMaterial. A macro for the
 * same reason as lightAt: retail loads _currentMaterial again at each use. */
#define currentMaterial(vc) ((p2Material *)(vc)->_currentMaterial)

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::setMaterialDiffuse(const igVec4f &d) {
    float *cur = currentMaterial(this)->diffuse;
    p2Material *material;
    if (colorEqual(cur, d.vec)) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_DIFFUSE) += 1;
    }
    material = currentMaterial(this);
    material->diffuse[0] = d[0];
    material->diffuse[1] = d[1];
    material->diffuse[2] = d[2];
    material->diffuse[3] = d[3];
    commitMaterial(currentMaterial(this));
}

void igPsx2VisualContext::getMaterialDiffuse(igVec4f &d) const {
    const p2Material *material = currentMaterial(this);
    d.vec[0] = material->diffuse[0];
    d.vec[1] = material->diffuse[1];
    d.vec[2] = material->diffuse[2];
    d.vec[3] = material->diffuse[3];
}

void igPsx2VisualContext::setMaterialAmbient(const igVec4f &a) {
    p2Material *material;
    unsigned old, *f;
    material = currentMaterial(this);
    if (*(const igVec4f *)material->ambient == a) redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_AMBIENT)++;
    material = currentMaterial(this);
    material->ambient[0] = a.vec[0]; material->ambient[1] = a.vec[1]; material->ambient[2] = a.vec[2]; material->ambient[3] = a.vec[3];
    material = currentMaterial(this);
    f = &material->flags;
    old = material->flags;
    if (a.vec[0] != 0.0f || a.vec[1] != 0.0f || a.vec[2] != 0.0f) *f |= P2_MATERIAL_AMBIENT;
    else *f = old & ~(unsigned)P2_MATERIAL_AMBIENT;
    material = currentMaterial(this);
    f = &material->flags;
    if (old != material->flags) *f = material->flags | P2_MATERIAL_CHANGED;
    commitMaterial(currentMaterial(this));
}

void igPsx2VisualContext::getMaterialAmbient(igVec4f &a) const {
    const p2Material *material = currentMaterial(this);
    a.vec[0] = material->ambient[0];
    a.vec[1] = material->ambient[1];
    a.vec[2] = material->ambient[2];
    a.vec[3] = material->ambient[3];
}

void igPsx2VisualContext::setMaterialEmissive(const igVec4f &e) {
    p2Material *material;

    if (colorEqual(currentMaterial(this)->emission, e.vec)) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_EMMISIVE) += 1;
    }
    material = currentMaterial(this);
    material->emission[0] = e[0];
    material->emission[1] = e[1];
    material->emission[2] = e[2];
    material->emission[3] = e[3];
    commitMaterial(currentMaterial(this));
}

void igPsx2VisualContext::getMaterialEmissive(igVec4f &d) const {
    const p2Material *material = currentMaterial(this);
    d.vec[0] = material->emission[0];
    d.vec[1] = material->emission[1];
    d.vec[2] = material->emission[2];
    d.vec[3] = material->emission[3];
}

void igPsx2VisualContext::setMaterialSpecular(const igVec4f &s) {
    p2Material *material;
    unsigned old;
    unsigned *fp;
    float *current;
    bool same;

    material = currentMaterial(this);
    current = material->specular;
    same = current[0] == s.vec[0] && current[1] == s.vec[1] && current[2] == s.vec[2] && current[3] == s.vec[3];
    if (same) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SPECULAR) += 1;
    }
    material = currentMaterial(this);
    material->specular[0] = s.vec[0];
    material->specular[1] = s.vec[1];
    material->specular[2] = s.vec[2];
    material->specular[3] = s.vec[3];
    material = currentMaterial(this);
    fp = &material->flags;
    old = *fp;
    if (s.vec[0] != 0.0f || s.vec[1] != 0.0f || s.vec[2] != 0.0f) {
        *fp = *fp | P2_MATERIAL_SPECULAR;
    } else {
        *fp = old & ~P2_MATERIAL_SPECULAR;
    }
    material = currentMaterial(this);
    fp = &material->flags;
    if (old != *fp) {
        *fp = *fp | P2_MATERIAL_CHANGED;
    }
    commitMaterial(currentMaterial(this));
}

void igPsx2VisualContext::getMaterialSpecular(igVec4f &s) const {
    const p2Material *material = currentMaterial(this);
    s.vec[0] = material->specular[0];
    s.vec[1] = material->specular[1];
    s.vec[2] = material->specular[2];
    s.vec[3] = material->specular[3];
}

void igPsx2VisualContext::setMaterialShininess(float sh) {
    if (currentMaterial(this)->shininess == sh) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SHININESS) += 1;
    }
    currentMaterial(this)->shininess = sh;
    commitMaterial(currentMaterial(this));
}

float igPsx2VisualContext::getMaterialShininess() const {
    return currentMaterial(this)->shininess;
}

void igPsx2VisualContext::setMaterial(const igVec4f &ambient, const igVec4f &diffuse, const igVec4f &specular, const igVec4f &emission, const float shininess) {
    if (colorEqual(currentMaterial(this)->diffuse, diffuse.vec)) redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_DIFFUSE) += 1;
    if (colorEqual(currentMaterial(this)->ambient, ambient.vec)) redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_AMBIENT) += 1;
    if (colorEqual(currentMaterial(this)->emission, emission.vec)) redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_EMMISIVE) += 1;
    if (colorEqual(currentMaterial(this)->specular, specular.vec)) redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SPECULAR) += 1;
    if (currentMaterial(this)->shininess == shininess) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SHININESS) += 1;
    }
    { p2Material *m = currentMaterial(this); m->diffuse[0] = diffuse[0]; m->diffuse[1] = diffuse[1]; m->diffuse[2] = diffuse[2]; m->diffuse[3] = diffuse[3]; }
    { p2Material *m = currentMaterial(this); m->ambient[0] = ambient[0]; m->ambient[1] = ambient[1]; m->ambient[2] = ambient[2]; m->ambient[3] = ambient[3]; }
    { p2Material *m = currentMaterial(this); m->emission[0] = emission[0]; m->emission[1] = emission[1]; m->emission[2] = emission[2]; m->emission[3] = emission[3]; }
    { p2Material *m = currentMaterial(this); m->specular[0] = specular[0]; m->specular[1] = specular[1]; m->specular[2] = specular[2]; m->specular[3] = specular[3]; }
    currentMaterial(this)->shininess = shininess;
    {
        unsigned oldFlags = currentMaterial(this)->flags;
        if (specular[0] != 0.0f || specular[1] != 0.0f || specular[2] != 0.0f) {
            currentMaterial(this)->flags = currentMaterial(this)->flags | P2_MATERIAL_SPECULAR;
        } else {
            currentMaterial(this)->flags = oldFlags & ~P2_MATERIAL_SPECULAR;
        }
        if (ambient[0] != 0.0f || ambient[1] != 0.0f || ambient[2] != 0.0f) {
            currentMaterial(this)->flags = currentMaterial(this)->flags | P2_MATERIAL_AMBIENT;
        } else {
            currentMaterial(this)->flags = currentMaterial(this)->flags & ~P2_MATERIAL_AMBIENT;
        }
        if (oldFlags != currentMaterial(this)->flags) {
            currentMaterial(this)->flags = currentMaterial(this)->flags | P2_MATERIAL_CHANGED;
        }
    }
    commitMaterial(currentMaterial(this));
}

void igPsx2VisualContext::setMaterialSlot(int slot) {
    if (currentMaterial(this)->slot == slot) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SIDE) += 1;
    }
    currentMaterial(this)->slot = slot;
}

void igPsx2VisualContext::setMaterialSpecularState(bool enable)
{
    if (_materialSpecularState == (enable & 0xFF))
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SPECULAR_STATE) += 1;
    _materialSpecularState = enable;
    p2SetMaterialSpecularState((unsigned char)enable);
}

void igPsx2VisualContext::setMaterialColorMode(int mode) {
    if (currentMaterial(this)->colorMode == mode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_COLOR_MODE) += 1;
    }
    currentMaterial(this)->colorMode = mode;
    switch (mode) {
    case 0:
        p2DisableCapability(P2_CAP_COLOUR_MATERIAL);
        p2SetLightingMode(0);
        return;
    case 1:
        p2EnableCapability(P2_CAP_COLOUR_MATERIAL);
        p2SetLightingMode(1);
        break;
    case 2:
        p2EnableCapability(P2_CAP_COLOUR_MATERIAL);
        p2SetLightingMode(4);
        break;
    case 3:
        p2EnableCapability(P2_CAP_COLOUR_MATERIAL);
        p2SetLightingMode(5);
        break;
    case 4:
        p2EnableCapability(P2_CAP_COLOUR_MATERIAL);
        p2SetLightingMode(3);
        break;
    case 5:
        p2EnableCapability(P2_CAP_COLOUR_MATERIAL);
        p2SetLightingMode(2);
        break;
    }
}

int igPsx2VisualContext::getMaterialColorMode() const {
    return currentMaterial(this)->colorMode;
}

void igPsx2VisualContext::setSceneAmbient(const igVec4f &sceneAmbient) {
    p2Material *material;
    if (colorEqual(currentMaterial(this)->color, sceneAmbient.vec)) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_SCENE_AMBIENT) += 1;
    }
    material = currentMaterial(this);
    material->color[0] = sceneAmbient[0];
    material->color[1] = sceneAmbient[1];
    material->color[2] = sceneAmbient[2];
    material->color[3] = sceneAmbient[3];
    p2SetLightingColor(sceneAmbient.vec);
}

void igPsx2VisualContext::getSceneAmbient(igVec4f &sceneAmbient) const {
    const p2Material *material = currentMaterial(this);
    sceneAmbient.vec[0] = material->color[0];
    sceneAmbient.vec[1] = material->color[1];
    sceneAmbient.vec[2] = material->color[2];
    sceneAmbient.vec[3] = material->color[3];
}

void igPsx2VisualContext::commitMaterial(p2Material *material) {
    p2SetMaterial(material->slot, material);
    p2SetLightingColor(currentMaterial(this)->color);
}
}
}
