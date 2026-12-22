void igPsx2VisualContext_ResetLight(p2Light *light) {
    light->slot = 0;
    light->position[0] = 0.0f;
    light->position[1] = 0.0f;
    light->position[2] = 0.0f;
    light->position[3] = 1.0f;
    light->localDirection[0] = 0.0f;
    light->localDirection[1] = 0.0f;
    light->localDirection[2] = 1.0f;
    light->diffuse[0] = 1.0f;
    light->diffuse[1] = 1.0f;
    light->diffuse[2] = 1.0f;
    light->diffuse[3] = 1.0f;
    light->ambient[0] = 0.600000024f;
    light->ambient[1] = 0.600000024f;
    light->ambient[2] = 0.600000024f;
    light->ambient[3] = 1.0f;
    light->specular[0] = 0.0f;
    light->specular[1] = 0.0f;
    light->specular[2] = 0.0f;
    light->specular[3] = 1.0f;
    light->cutoffAngle = 180.0f;
    light->attenuation[0] = 1.0f;
    light->attenuation[1] = 0.0f;
    light->attenuation[2] = 0.0f;
    light->falloff = 0.0f;
    light->enabled = 0;
    light->lightType = IG_GFX_LIGHT_TYPE_DIRECTIONAL;
    light->type = P2_LIGHT_DIRECTIONAL;
    light->direction[0] = 0.0f;
    light->direction[1] = 0.0f;
    light->direction[2] = 0.0f;
    light->eyePosition[0] = 0.0f;
    light->eyePosition[1] = 0.0f;
    light->eyePosition[2] = 0.0f;
    light->flags = P2_LIGHT_CHANGED;
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::initializeLighting() {
    int lightCount;
    igPsx2LightPool *pool;
    int i;
    lightCount = 0x20;
    igGetRegistryValue_Int(g_objectSystem->configRegistry, 4, "IG_GFX_VC_LIGHT_ARRAY_SIZE", &lightCount, 0x20, 0);
    pool = new ((igMemoryPoolView *)this->getListMemoryPool()) igPsx2LightPool(lightCount, "IG_GFX_VC_LIGHT_ARRAY_SIZE");
    _pLightList = (int)pool;
    p2Material *material = (p2Material *)Memory_AllocateAlignedWithAllocator(sizeof(p2Material), 0x10, (igMemoryPoolView *)this->getInternalMemoryPool());
    if (material != 0) igPsx2VisualContext_ResetMaterial(material);
    _currentMaterial = (int)material;
    igPsx2VisualContext_ResetMaterial((p2Material *)_currentMaterial);
    g_maxLights = getCapability(IG_GFX_CAPABILITY_MAX_LIGHTS);
    g_activeLights = (int *)((igMemoryPoolView *)this->getInternalMemoryPool())->Allocate(g_maxLights * 4);
    for (i = 0; i < g_maxLights; i++) {
        g_activeLights[i] = -1;
    }
    igMatrix44f_SetIdentity(g_gfxIdentityMatrix.m);
}

void igPsx2VisualContext::uninitializeLighting(int keepStorage) {
    igPsx2LightPool *pool;
    int handle;
    handle = ((igPsx2LightPool *)_pLightList)->capacity - 1;
    while (-1 < handle) {
        if (((igPsx2LightPool *)_pLightList)->isIndexAllocated(handle)) {
            deleteLight(handle);
        }
        handle--;
    }
    if (keepStorage == 0) {
        pool = (igPsx2LightPool *)_pLightList;
        delete pool;
        _pLightList = 0;
        Memory_FreeBuffer(g_activeLights);
        if (_currentMaterial != 0) {
            Memory_FreeBufferAliasB((void *)_currentMaterial);
        }
    }
}
}
}

/* The light a handle names: an element of the context's light pool. A macro, not an inline function: retail
 * reads the pool again at every use, and an inline call's result is held in a temporary instead. */
#define lightAt(vc, handle) (((igPsx2LightPool *)(vc)->_pLightList)->elements + (handle))

static inline bool vectorEqual(const float *a, const float *b) {
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2];
}

static inline bool colorEqual(const float *a, const float *b) {
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3];
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::setLightingState(bool enb) {
    if (_bLightingEnabled == (enb & 0xFF)) {
        g_redundantLightingCount += 1;
    }
    if (g_igPsx2DisableExt_lightingDisabled != 0) {
        enb = 0;
    }
    _bLightingEnabled = enb;
    if (_bLightingEnabled == 1) {
        p2EnableCapability(P2_CAP_LIGHTING);
        return;
    }
    p2DisableCapability(P2_CAP_LIGHTING);
}

bool igPsx2VisualContext::getLightingState() const {
    return _bLightingEnabled;
}

int igPsx2VisualContext::createLight(IG_GFX_LIGHT_TYPE type) {
    igPsx2LightPool *pool;
    int handle;
    p2Light *light;
    pool = (igPsx2LightPool *)_pLightList;
    handle = pool->getFreeElement();
    light = lightAt(this, handle);
    igPsx2VisualContext_ResetLight(light);
    light->lightType = type;
    switch (type) {
    case IG_GFX_LIGHT_TYPE_DIRECTIONAL:
        light->type = P2_LIGHT_DIRECTIONAL;
        break;
    case IG_GFX_LIGHT_TYPE_POINT:
        light->type = P2_LIGHT_POINT;
        break;
    case IG_GFX_LIGHT_TYPE_SPOT:
        light->type = P2_LIGHT_SPOT;
        break;
    }
    return handle;
}

void igPsx2VisualContext::deleteLight(int lighthandle) {
    p2Light *light = lightAt(this, lighthandle);
    igPsx2LightPool *pool;
    /* matching construct: retail tests the element pointer twice (the pool's element accessor checks it too) */
    if (light != 0 && light != 0) {
        if (light->enabled != 0) {
            setLightState(lighthandle, 0);
        }
        pool = (igPsx2LightPool *)_pLightList;
        pool->freeElement(lighthandle);
    }
}

bool igPsx2VisualContext::setLightState(int lightHandle, bool enable) {
    int i;
    p2Light *light = lightAt(this, lightHandle);
    if (light == 0) {
        return 0;
    }
    if (light->enabled == enable) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT) += 1;
    }
    if (light->enabled == enable) {
        return 1;
    }
    if (enable) {
        for (i = 0; i < g_maxLights; i++) {
            if (g_activeLights[i] < 0) {
                light->slot = i;
                g_activeLights[i] = (int)light;
                light->enabled = 1;
                commitLight(light);
                p2EnableLight(i);
                return 1;
            }
        }
        return 0;
    }
    p2DisableLight(light->slot);
    light->enabled = 0;
    g_activeLights[light->slot] = -1;
    return 1;
}

bool igPsx2VisualContext::getLightState(int lightHandle) const {
    p2Light *light = lightAt(this, lightHandle);
    return light->enabled;
}

IG_GFX_LIGHT_TYPE igPsx2VisualContext::getLightType(int handle) const {
    p2Light *light = lightAt(this, handle);
    return (IG_GFX_LIGHT_TYPE)light->lightType;
}

void igPsx2VisualContext::setLightDiffuse(int handle, const igVec4f &d) {
    p2Light *light = lightAt(this, handle);
    if (light != 0) {
        if (colorEqual(light->diffuse, d.vec)) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_DIFFUSE) += 1;
        }
        light->diffuse[0] = d[0];
        light->diffuse[1] = d[1];
        light->diffuse[2] = d[2];
        light->diffuse[3] = d[3];
        commitLight(light);
    }
}

void igPsx2VisualContext::setLightSpecular(int handle, const igVec4f &s) {
    p2Light *light = lightAt(this, handle);
    unsigned int oldFlags;
    unsigned int newFlags;
    if (light != 0) {
        if (colorEqual(light->specular, s.vec)) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPECULAR) += 1;
        }
        light->specular[0] = s[0];
        light->specular[1] = s[1];
        light->specular[2] = s[2];
        light->specular[3] = s[3];
        oldFlags = light->flags;
        if (s[0] != 0.0f || s[1] != 0.0f || s[2] != 0.0f) {
            light->flags = light->flags | P2_LIGHT_SPECULAR;
        } else {
            light->flags = oldFlags & ~P2_LIGHT_SPECULAR;
        }
        newFlags = light->flags;
        if (oldFlags != newFlags) {
            light->flags = newFlags | P2_LIGHT_CHANGED;
        }
        commitLight(light);
    }
}

void igPsx2VisualContext::setLightAmbient(int handle, const igVec4f &a) {
    p2Light *light = lightAt(this, handle);
    unsigned int oldFlags;
    if (light != 0) {
        if (colorEqual(light->ambient, a.vec)) {
            /* a bug of the original: the count is the render sides', not the ambient colour's */
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_RENDER_SIDES) += 1;
        }
        light->ambient[0] = a[0];
        light->ambient[1] = a[1];
        light->ambient[2] = a[2];
        light->ambient[3] = a[3];
        oldFlags = light->flags;
        if (a[0] != 0.0f || a[1] != 0.0f || a[2] != 0.0f) {
            light->flags = light->flags | P2_LIGHT_AMBIENT;
        } else {
            light->flags = oldFlags & ~P2_LIGHT_AMBIENT;
        }
        if (oldFlags != light->flags) {
            light->flags = light->flags | P2_LIGHT_CHANGED;
        }
        commitLight(light);
    }
}

void igPsx2VisualContext::setLightDirection(int handle, const igVec3f &d) {
    p2Light *light = lightAt(this, handle);
    if (light != 0) {
        if (vectorEqual(light->localDirection, d.vec)) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPOT_DIRECTION) += 1;
        }
        light->localDirection[0] = d[0];
        light->localDirection[1] = d[1];
        light->localDirection[2] = d[2];
        if (light->lightType == IG_GFX_LIGHT_TYPE_DIRECTIONAL) {
            float modelView[16]; /* raw storage: igMatrix44f's constructor would write the identity first */
            /* matching construct: the y and z components are named through pointers, which retail holds across
             * the matrix call into the normalisation */
            float *y = &light->direction[1];
            float *z = &light->direction[2];
            light->direction[0] = -d[0];
            *y = -d[1];
            *z = -d[2];
            getMatrix(IG_GFX_MATRIX_STACK_MODELVIEW, *(igMatrix44f *)modelView);
            Vec3f_TransformDirection(light->direction, light->direction, modelView);
            const float length = ((igVec3f *)light->direction)->length();
            const float inv = 1.0f / length;
            light->direction[0] *= inv;
            *y *= inv;
            *z *= inv;
        } else if (light->lightType == IG_GFX_LIGHT_TYPE_SPOT) {
            float modelView[16];
            getMatrix(IG_GFX_MATRIX_STACK_MODELVIEW, *(igMatrix44f *)modelView);
            Vec3f_TransformDirection(light->direction, d.vec, modelView);
            ((igVec3f *)light->direction)->normalize();
        }
        commitLight(light);
    }
}

void igPsx2VisualContext::setLightPosition(int handle, const igVec3f &p) {
    float modelView[16];
    p2Light *light = lightAt(this, handle);
    if (light != 0) {
        if (vectorEqual(light->position, p.vec)) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_POSITION) += 1;
        }
        light->position[0] = p[0];
        light->position[1] = p[1];
        light->position[2] = p[2];
        if (light->lightType != IG_GFX_LIGHT_TYPE_DIRECTIONAL) {
            /* matching construct: igMatrix44f's constructor would write the identity first; retail leaves the slot raw */
            getMatrix(IG_GFX_MATRIX_STACK_MODELVIEW, *(igMatrix44f *)modelView);
            Vec3f_TransformProjective(light->eyePosition, p.vec, modelView);
        }
        commitLight(light);
    }
}

void igPsx2VisualContext::setLightCutoffAngle(int handle, float c) {
    p2Light *light = lightAt(this, handle);
    unsigned int oldFlags;

    if (light != 0) {
        oldFlags = light->flags;
        if (light->cutoffAngle == c) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPOT_CUTOFF) += 1;
        }
        light->cutoffAngle = c;
        if (light->lightType == IG_GFX_LIGHT_TYPE_SPOT && c != 180.0f) {
            light->flags = light->flags | P2_LIGHT_SPOT_CONE;
        } else {
            light->flags = light->flags & ~P2_LIGHT_SPOT_CONE;
        }
        if (oldFlags != light->flags) {
            light->flags = light->flags | P2_LIGHT_CHANGED;
        }
        commitLight(light);
    }
}

void igPsx2VisualContext::setLightFalloffRate(int handle, float e) {
    float scaled;
    p2Light *light;

    light = lightAt(this, handle);
    if (light != 0) {
        scaled = 128.0f * e;
        if (light->falloff == scaled) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPOT_EXPONENT) += 1;
        }
        light->falloff = scaled;
        commitLight(light);
    }
}

void igPsx2VisualContext::setLightAttenuation(int handle, const igVec3f &a) {
    p2Light *light = lightAt(this, handle);
    unsigned int oldFlags;
    if (light != 0) {
        if (light->attenuation[0] == a[0]) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_CONSTANT_ATTENUATION) += 1;
        }
        if (light->attenuation[1] == a[1]) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_LINEAR_ATTENUATION) += 1;
        }
        if (light->attenuation[2] == a[2]) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_QUADRATIC_ATTENUATION) += 1;
        }
        light->attenuation[0] = a[0];
        light->attenuation[1] = a[1];
        light->attenuation[2] = a[2];
        oldFlags = light->flags;
        if (a[0] != 1.0f || a[1] != 0.0f || a[2] != 0.0f) {
            light->flags = light->flags | P2_LIGHT_ATTENUATED;
            if (a[0] == 0.0f && a[1] != 0.0f && a[2] == 0.0f) {
                light->flags = light->flags | P2_LIGHT_LINEAR_ATTENUATION;
            } else {
                light->flags = light->flags & ~P2_LIGHT_LINEAR_ATTENUATION;
            }
        } else {
            light->flags = oldFlags & ~(P2_LIGHT_ATTENUATED | P2_LIGHT_LINEAR_ATTENUATION);
        }
        if (oldFlags != light->flags) {
            light->flags = light->flags | P2_LIGHT_CHANGED;
        }
        commitLight(light);
    }
}

void igPsx2VisualContext::getLightDiffuse(int handle, igVec4f &d) const {
    const p2Light *light = lightAt(this, handle);
    d.vec[0] = light->diffuse[0];
    d.vec[1] = light->diffuse[1];
    d.vec[2] = light->diffuse[2];
    d.vec[3] = light->diffuse[3];
}

void igPsx2VisualContext::getLightAmbient(int handle, igVec4f &a) const {
    const p2Light *light = lightAt(this, handle);
    a.vec[0] = light->ambient[0];
    a.vec[1] = light->ambient[1];
    a.vec[2] = light->ambient[2];
    a.vec[3] = light->ambient[3];
}

void igPsx2VisualContext::getLightSpecular(int handle, igVec4f &s) const {
    const p2Light *light = lightAt(this, handle);
    s[0] = light->specular[0];
    s[1] = light->specular[1];
    s[2] = light->specular[2];
    s[3] = light->specular[3];
}

void igPsx2VisualContext::getLightPosition(int handle, igVec3f &p) const {
    const p2Light *light = lightAt(this, handle);
    p[0] = light->position[0];
    p[1] = light->position[1];
    p[2] = light->position[2];
}

void igPsx2VisualContext::getLightDirection(int handle, igVec3f &d) const {
    const p2Light *light = lightAt(this, handle);
    d[0] = light->localDirection[0];
    d[1] = light->localDirection[1];
    d[2] = light->localDirection[2];
}

float igPsx2VisualContext::getLightFalloffRate(int handle) const {
    return 0.0f;
}

void igPsx2VisualContext::getLightAttenuation(int handle, igVec3f &a) const {
    const p2Light *light = lightAt(this, handle);
    float x, y, z;
    z = light->attenuation[2];
    y = light->attenuation[1];
    x = light->attenuation[0];
    a.vec[0] = x;
    a.vec[1] = y;
    a.vec[2] = z;
}

float igPsx2VisualContext::getLightCutoffAngle(int handle) const {
    p2Light *light = lightAt(this, handle);
    return light->cutoffAngle;
}

void igPsx2VisualContext::commitLight(p2Light *light) {
    if (light->enabled != 0) {
        p2SetLight(light->slot, light);
    }
}
}
}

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
    bool eq;
    material = currentMaterial(this);
    /* matching construct: C++ conversion trial — the four equality tests are one bool && chain */
    eq = material->ambient[0] == a.vec[0] && material->ambient[1] == a.vec[1] && material->ambient[2] == a.vec[2] && material->ambient[3] == a.vec[3];
    if (eq) redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATERIAL_AMBIENT)++;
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

void igPsx2VisualContext::setStackSize(IG_GFX_MATRIX_STACK which, int depth) {
    switch (which) {
    case 0:
        if (depth >= _projMat->_count) ((Gap::Core::igDataList *)_projMat.p)->setCapacity(depth, 64);
        break;
    case 1:
        if (depth >= _mvMat->_count) ((Gap::Core::igDataList *)_mvMat.p)->setCapacity(depth, 64);
        break;
    case 2:
        if (depth >= _texMat->_count) ((Gap::Core::igDataList *)_texMat.p)->setCapacity(depth, 64);
        break;
    case 10:
        if (depth >= _blendMat0->_count) ((Gap::Core::igDataList *)_blendMat0.p)->setCapacity(depth, 64);
        if (depth >= _invTransBlendMat0->_count) ((Gap::Core::igDataList *)_invTransBlendMat0.p)->setCapacity(depth, 64);
        break;
    case 11:
        if (depth >= _blendMat1->_count) ((Gap::Core::igDataList *)_blendMat1.p)->setCapacity(depth, 64);
        if (depth >= _invTransBlendMat1->_count) ((Gap::Core::igDataList *)_invTransBlendMat1.p)->setCapacity(depth, 64);
        break;
    case 12:
        if (depth >= _blendMat2->_count) ((Gap::Core::igDataList *)_blendMat2.p)->setCapacity(depth, 64);
        if (depth >= _invTransBlendMat2->_count) ((Gap::Core::igDataList *)_invTransBlendMat2.p)->setCapacity(depth, 64);
        break;
    case 13:
        if (depth >= _blendMat3->_count) ((Gap::Core::igDataList *)_blendMat3.p)->setCapacity(depth, 64);
        if (depth >= _invTransBlendMat3->_count) ((Gap::Core::igDataList *)_invTransBlendMat3.p)->setCapacity(depth, 64);
        break;
    }
}

int igPsx2VisualContext::getStackSize(IG_GFX_MATRIX_STACK which) const {
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION: return _projMat->_capacity;
    case IG_GFX_MATRIX_STACK_MODELVIEW: return _mvMat->_capacity;
    case IG_GFX_MATRIX_STACK_TEXTURE_0: return _texMat->_capacity;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0: return _blendMat0->_capacity;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1: return _blendMat1->_capacity;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2: return _blendMat2->_capacity;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3: return _blendMat3->_capacity;
    default: return 0;
    }
}
}
}

static inline const float *topMatrix(const MatrixList *stack) {
    return stack->_data[stack->_count - 1].m;
}

/* igMatrixStack::push() (kit): duplicates the top matrix. matching construct: a macro, since an inline function
 * gives its list the other callee-saved register in all seven expansions. */
#define pushTop(stackExpr) do { \
        int count; \
        MatrixList *list; \
        int top; \
        list = (stackExpr); \
        top = list->getCount(); \
        if (top != 0) { \
            count = list->_count; \
            if (count < list->_capacity) { \
                list->_count = top + 1; \
            } else { \
                ((Gap::Core::igDataList *)list)->resizeAndSetCount(count + 1, 64); \
            } \
            igMatrix44f_Copy(list->_data[count].m, list->_data[count - 1].m); \
        } \
    } while (0)

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::pushMatrix(IG_GFX_MATRIX_STACK which) {
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:
        pushTop((MatrixList *)_projMat.p);
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        pushTop((MatrixList *)_mvMat.p);
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        pushTop((MatrixList *)_texMat.p);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0:
        pushTop((MatrixList *)_blendMat0.p);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1:
        pushTop((MatrixList *)_blendMat1.p);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2:
        pushTop((MatrixList *)_blendMat2.p);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3:
        pushTop((MatrixList *)_blendMat3.p);
        break;
    }
}

void igPsx2VisualContext::popMatrix(IG_GFX_MATRIX_STACK which) {
    /* matching construct: each pop copies the matrix it discards into a local of its own */
    float popped0[16], popped1[16], popped2[16], popped3[16], popped4[16];
    MatrixList *stack;
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:
        ((MatrixList *)_projMat.p)->_count--;
        p2SetMatrix(3, topMatrix((MatrixList *)_projMat.p));
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        ((MatrixList *)_mvMat.p)->_count--;
        p2SetMatrix(0, topMatrix((MatrixList *)_mvMat.p));
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        stack = (MatrixList *)_texMat.p;
        stack->_count--;
        igMatrix44f_Copy(popped0, stack->_data[stack->_count].m);
        p2SetMatrix(4, topMatrix((MatrixList *)_texMat.p));
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0:
        stack = (MatrixList *)_blendMat0.p;
        stack->_count--;
        igMatrix44f_Copy(popped1, stack->_data[stack->_count].m);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1:
        stack = (MatrixList *)_blendMat1.p;
        stack->_count--;
        igMatrix44f_Copy(popped2, stack->_data[stack->_count].m);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2:
        stack = (MatrixList *)_blendMat2.p;
        stack->_count--;
        igMatrix44f_Copy(popped3, stack->_data[stack->_count].m);
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3:
        stack = (MatrixList *)_blendMat3.p;
        stack->_count--;
        igMatrix44f_Copy(popped4, stack->_data[stack->_count].m);
        break;
    }
}
}
}

/* igTDataStack::set (kit igUtils/igTDataStack.h) on the top matrix: an empty stack gains one. Two macros that
 * differ only in the order of their locals; matching construct: the register allocator follows it. */
#define setTop(stackExpr, matrix) { \
    MatrixList *list = (stackExpr); \
    int count = list->_count; \
    int next; \
    if (count == 0) { \
        next = count + 1; \
        if (count < list->_capacity) list->_count = list->getCount() + 1; \
        else ((Gap::Core::igDataList *)list)->resizeAndSetCount(next, 0x40); \
        igMatrix44f_Copy(list->_data[count].m, (const float *)(matrix)); \
    } else { \
        igMatrix44f_Copy(list->_data[list->getCount() - 1].m, (const float *)(matrix)); \
    } }
#define setTopB(stackExpr, matrix) { \
    int count; \
    MatrixList *list = (stackExpr); \
    int next; \
    count = list->_count; \
    if (count == 0) { \
        next = count + 1; \
        if (count < list->_capacity) list->_count = list->getCount() + 1; \
        else ((Gap::Core::igDataList *)list)->resizeAndSetCount(next, 0x40); \
        igMatrix44f_Copy(list->_data[count].m, (const float *)(matrix)); \
    } else { \
        igMatrix44f_Copy(list->_data[list->getCount() - 1].m, (const float *)(matrix)); \
    } }

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::setMatrix(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) {
    float inverse0[16];
    float inverse1[16];
    float inverse2[16];
    float inverse3[16];
    MatrixList *t;
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:
        setTop((MatrixList *)_projMat.p, mat.m)
        t = (MatrixList *)_projMat.p;
        p2SetMatrix(3, topMatrix(t));
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        setTop((MatrixList *)_mvMat.p, mat.m)
        t = (MatrixList *)_mvMat.p;
        p2SetMatrix(0, topMatrix(t));
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        setTop((MatrixList *)_texMat.p, mat.m)
        t = (MatrixList *)_texMat.p;
        p2SetMatrix(4, topMatrix(t));
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0:
        igMatrix44f_SetIdentity(inverse0);
        setTopB((MatrixList *)_blendMat0.p, mat.m)
        igMatrix44f_Invert(inverse0, mat.m);
        igMatrix44f_Transpose(inverse0);
        setTop((MatrixList *)_invTransBlendMat0.p, inverse0)
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1:
        igMatrix44f_SetIdentity(inverse1);
        setTopB((MatrixList *)_blendMat1.p, mat.m)
        igMatrix44f_Invert(inverse1, mat.m);
        igMatrix44f_Transpose(inverse1);
        setTop((MatrixList *)_invTransBlendMat1.p, inverse1)
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2:
        igMatrix44f_SetIdentity(inverse2);
        setTopB((MatrixList *)_blendMat2.p, mat.m)
        igMatrix44f_Invert(inverse2, mat.m);
        igMatrix44f_Transpose(inverse2);
        setTop((MatrixList *)_invTransBlendMat2.p, inverse2)
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3:
        igMatrix44f_SetIdentity(inverse3);
        setTopB((MatrixList *)_blendMat3.p, mat.m)
        igMatrix44f_Invert(inverse3, mat.m);
        igMatrix44f_Transpose(inverse3);
        setTop((MatrixList *)_invTransBlendMat3.p, inverse3)
        break;
    }
}

void igPsx2VisualContext::pushPreMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) {
    float inverse0[16];
    float inverse1[16];
    float inverse2[16];
    float inverse3[16];
    MatrixList *t;
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:
        _projMat->pushPreMultiply(mat);
        t = (MatrixList *)_projMat.p;
        p2SetMatrix(3, topMatrix(t));
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        _mvMat->pushPreMultiply(mat);
        t = (MatrixList *)_mvMat.p;
        p2SetMatrix(0, topMatrix(t));
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        _texMat->pushPreMultiply(mat);
        t = (MatrixList *)_texMat.p;
        p2SetMatrix(4, topMatrix(t));
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0:
        igMatrix44f_SetIdentity(inverse0);
        _blendMat0->pushPreMultiply(mat);
        igMatrix44f_Invert(inverse0, mat.m);
        igMatrix44f_Transpose(inverse0);
        setTop((MatrixList *)_invTransBlendMat0.p, inverse0)
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1:
        igMatrix44f_SetIdentity(inverse1);
        _blendMat1->pushPreMultiply(mat);
        igMatrix44f_Invert(inverse1, mat.m);
        igMatrix44f_Transpose(inverse1);
        setTop((MatrixList *)_invTransBlendMat1.p, inverse1)
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2:
        igMatrix44f_SetIdentity(inverse2);
        _blendMat2->pushPreMultiply(mat);
        igMatrix44f_Invert(inverse2, mat.m);
        igMatrix44f_Transpose(inverse2);
        setTop((MatrixList *)_invTransBlendMat2.p, inverse2)
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3:
        igMatrix44f_SetIdentity(inverse3);
        _blendMat3->pushPreMultiply(mat);
        igMatrix44f_Invert(inverse3, mat.m);
        igMatrix44f_Transpose(inverse3);
        setTop((MatrixList *)_invTransBlendMat3.p, inverse3)
        break;
    }
}

void igPsx2VisualContext::pushPostMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) {
    float inverse0[16];
    float inverse1[16];
    float inverse2[16];
    float inverse3[16];
    MatrixList *t;
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:
        _projMat->pushPostMultiply(mat);
        t = (MatrixList *)_projMat.p;
        p2SetMatrix(3, topMatrix(t));
        break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:
        _mvMat->pushPostMultiply(mat);
        t = (MatrixList *)_mvMat.p;
        p2SetMatrix(0, topMatrix(t));
        break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:
        _texMat->pushPostMultiply(mat);
        t = (MatrixList *)_texMat.p;
        p2SetMatrix(4, topMatrix(t));
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0:
        igMatrix44f_SetIdentity(inverse0);
        _blendMat0->pushPostMultiply(mat);
        igMatrix44f_Invert(inverse0, mat.m);
        igMatrix44f_Transpose(inverse0);
        setTop((MatrixList *)_invTransBlendMat0.p, inverse0)
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1:
        igMatrix44f_SetIdentity(inverse1);
        _blendMat1->pushPostMultiply(mat);
        igMatrix44f_Invert(inverse1, mat.m);
        igMatrix44f_Transpose(inverse1);
        setTop((MatrixList *)_invTransBlendMat1.p, inverse1)
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2:
        igMatrix44f_SetIdentity(inverse2);
        _blendMat2->pushPostMultiply(mat);
        igMatrix44f_Invert(inverse2, mat.m);
        igMatrix44f_Transpose(inverse2);
        setTop((MatrixList *)_invTransBlendMat2.p, inverse2)
        break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3:
        igMatrix44f_SetIdentity(inverse3);
        _blendMat3->pushPostMultiply(mat);
        igMatrix44f_Invert(inverse3, mat.m);
        igMatrix44f_Transpose(inverse3);
        setTop((MatrixList *)_invTransBlendMat3.p, inverse3)
        break;
    }
}
}
}

/* The matrix on top of a matrix stack, which a multiply hands back to the context's setMatrix. */
static inline igMatrix44f &stackTop(Gap::Utils::igMatrixStack *stack) {
    return ((MatrixList *)stack)->_data[stack->_count - 1];
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::preMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) {
    switch (which) {
    case 0:
        _projMat->preMultiply(mat);
        setMatrix(which, stackTop(_projMat));
        break;
    case 1:
        _mvMat->preMultiply(mat);
        setMatrix(which, stackTop(_mvMat));
        break;
    case 2:
        _texMat->preMultiply(mat);
        setMatrix(which, stackTop(_texMat));
        break;
    case 10:
        _blendMat0->preMultiply(mat);
        setMatrix(which, stackTop(_blendMat0));
        break;
    case 11:
        _blendMat1->preMultiply(mat);
        setMatrix(which, stackTop(_blendMat1));
        break;
    case 12:
        _blendMat2->preMultiply(mat);
        setMatrix(which, stackTop(_blendMat2));
        break;
    case 13:
        _blendMat3->preMultiply(mat);
        setMatrix(which, stackTop(_blendMat3));
        break;
    }
}

void igPsx2VisualContext::postMultiply(IG_GFX_MATRIX_STACK which, const igMatrix44f &mat) {
    switch (which) {
    case 0:
        _projMat->postMultiply(mat);
        setMatrix(which, stackTop(_projMat));
        break;
    case 1:
        _mvMat->postMultiply(mat);
        setMatrix(which, stackTop(_mvMat));
        break;
    case 2:
        _texMat->postMultiply(mat);
        setMatrix(which, stackTop(_texMat));
        break;
    case 10:
        _blendMat0->postMultiply(mat);
        setMatrix(which, stackTop(_blendMat0));
        break;
    case 11:
        _blendMat1->postMultiply(mat);
        setMatrix(which, stackTop(_blendMat1));
        break;
    case 12:
        _blendMat2->postMultiply(mat);
        setMatrix(which, stackTop(_blendMat2));
        break;
    case 13:
        _blendMat3->postMultiply(mat);
        setMatrix(which, stackTop(_blendMat3));
        break;
    }
}

void igPsx2VisualContext::getMatrix(IG_GFX_MATRIX_STACK which, igMatrix44f &mat) const {
    MatrixList *s;
    switch (which) {
    case IG_GFX_MATRIX_STACK_PROJECTION:  s = (MatrixList *)_projMat.p; igMatrix44f_Copy(mat.m, s->_data[s->_count - 1].m); break;
    case IG_GFX_MATRIX_STACK_MODELVIEW:  s = (MatrixList *)_mvMat.p; igMatrix44f_Copy(mat.m, s->_data[s->_count - 1].m); break;
    case IG_GFX_MATRIX_STACK_TEXTURE_0:  s = (MatrixList *)_texMat.p; igMatrix44f_Copy(mat.m, s->_data[s->_count - 1].m); break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_0: s = (MatrixList *)_blendMat0.p; igMatrix44f_Copy(mat.m, s->_data[s->_count - 1].m); break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_1: s = (MatrixList *)_blendMat1.p; igMatrix44f_Copy(mat.m, s->_data[s->_count - 1].m); break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_2: s = (MatrixList *)_blendMat2.p; igMatrix44f_Copy(mat.m, s->_data[s->_count - 1].m); break;
    case IG_GFX_MATRIX_STACK_VERTEX_BLEND_3: s = (MatrixList *)_blendMat3.p; igMatrix44f_Copy(mat.m, s->_data[s->_count - 1].m); break;
    }
}

void igPsx2VisualContext::setMatrixPsx2(int stack, const float *matrix) {
    igTDataList<igMatrix44f> *texGen;
    int n;
    switch (stack) {
    case 14:
        texGen = (igTDataList<igMatrix44f> *)_texgenMat.p;
        n = texGen->getCount();
        if (n == 0) {
            if (n < texGen->_capacity) texGen->_count = texGen->_count + 1;
            else ((Gap::Core::igDataList *)texGen)->resizeAndSetCount(n + 1, 64);
            igMatrix44f_Copy(texGen->_data[n].m, matrix);
        } else {
            igMatrix44f_Copy(texGen->_data[texGen->_count - 1].m, matrix);
        }
        texGen = (igTDataList<igMatrix44f> *)_texgenMat.p;
        p2SetMatrix(5, texGen->_data[texGen->_count - 1].m);
        break;
    default:
        setMatrix((IG_GFX_MATRIX_STACK)stack, *(const igMatrix44f *)matrix);
        break;
    }
}

void igPsx2VisualContext::getMatrixPsx2(int stack, float *matrix) {
    igTDataList<igMatrix44f> *texGen;
    switch (stack) {
    case 14:
        texGen = (igTDataList<igMatrix44f> *)_texgenMat.p;
        igMatrix44f_Copy(matrix, texGen->_data[texGen->_count - 1].m);
        break;
    default:
        getMatrix((IG_GFX_MATRIX_STACK)stack, *(igMatrix44f *)matrix);
        break;
    }
}

void igPsx2VisualContext::setTextureMatrixState(int stage, bool enable) {
    if (_textureMatrixState == enable) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_TEXTURE_MATRIX_STATE) += 1;
    }
    _textureMatrixState = enable;
    if (enable) {
        p2EnableCapability(P2_CAP_TEXTURE_MATRIX);
        return;
    }
    p2DisableCapability(P2_CAP_TEXTURE_MATRIX);
}

void igPsx2VisualContext::initializeState() {
    setStackSize(IG_GFX_MATRIX_STACK_PROJECTION, 4);
    setStackSize(IG_GFX_MATRIX_STACK_MODELVIEW, 4);
    setStackSize(IG_GFX_MATRIX_STACK_TEXTURE_0, 4);
    setViewport(0, 0, _iDisplayWidth, _iDisplayHeight, 0.0f, 1.0f);
    resetToDefault(-1);
    setMatrixOptimizationState(1);
}

void igPsx2VisualContext::resetToDefault(int which) {
    float m[16];
    float colorScale[4];
    igDecalExt *decalExt;
    igVisualContext::resetToDefault(which);
    if (which & 4) {
        setTextureFuncAndColorComponent(getTextureStageFunc(0), 1);
    }
    if (which & 0x40) {
        decalExt = (igDecalExt *)getExt("igDecalExt");
        if (decalExt != 0) {
            decalExt->setDecalOffset(0);
        }
    }
    if (which & 2) {
        setMaterialSlot(0);
    }
    if (which & 0x20) {
        setRenderSides(2);
    }
    igMatrix44f_SetIdentity(m);
    igMatrix44f_SetIdentity(m);
    setMatrixPsx2(14, m);
    setRenderListMode(0);
    colorScale[3] = 1.0f;
    colorScale[0] = 0.501960754f;
    colorScale[1] = 0.501960754f;
    colorScale[2] = 0.501960754f;
    setColorScalerValue(colorScale);
    setColorScalerState(1);
    setColorClampState(1);
    setMultiPassCount(0);
    p2DisableCapability(P2_CAP_MULTIPASS);
    setAlphaBlendingControl(0);
    setAlphaBlendingCorrection(0);
    setTextureMatrixProjectiveState(0, 0);
    setDitherMatrix(0x71603524 | (0x40712635LL << 32));
    setClippingType(IG_GFX_CLIPPING_TYPE_FULL_PSX2);
    setClearType(IG_GFX_CLEARRENDERDESTINATION_MULTIPLE_PSX2);
    endDraw();
}

void igPsx2VisualContext::setNormalizeNormalsState(bool bEnable) {
    int state;

    state = bEnable & 0xFF;
    if (_bNormalizeNormalsState == state) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_NORMALIZE_NORMALS_STATE) += 1;
    }
    _bNormalizeNormalsState = bEnable;
    if (state == 1) {
        p2EnableCapability(P2_CAP_NORMALIZE_NORMALS);
        return;
    }
    p2DisableCapability(P2_CAP_NORMALIZE_NORMALS);
}

bool igPsx2VisualContext::getNormalizeNormalsState() const {
    return _bNormalizeNormalsState;
}

void igPsx2VisualContext::setVertexBlendingState(bool enable) {
    if (g_igPsx2DisableExt_vertexBlendingDisabled != 0) {
        enable = false;
    }
    if (_bVertexBlendingEnabled == enable) {
        g_redundantVertexBlendingCount += 1;
    }
    _bVertexBlendingEnabled = enable;
}

bool igPsx2VisualContext::getVertexBlendingState() const {
    return _bVertexBlendingEnabled;
}

void igPsx2VisualContext::setBlendingState(bool enable) {
    if (g_igPsx2DisableExt_blendingDisabled != 0) {
        enable = 0;
    }
    if (_bBlendingEnabled == (enable & 0xFF)) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLENDING_ENABLE) += 1;
    }
    _bBlendingEnabled = enable;
    if (_bBlendingEnabled != 0) {
        p2EnableCapability(2);
        return;
    }
    p2DisableCapability(2);
}

bool igPsx2VisualContext::getBlendingState() const {
    return _bBlendingEnabled;
}

void igPsx2VisualContext::setBlendingSource(IG_GFX_BLENDING_FUNCTION srcMode) {
    if (_blendSrcMode[0] == srcMode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_0) += 1;
    }
    _blendSrcMode[0] = srcMode;
    applyBlendEquation(0);
}

void igPsx2VisualContext::setBlendingDestination(IG_GFX_BLENDING_FUNCTION destMode) {
    if (_blendDestMode[0] == destMode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_0) += 1;
    }
    _blendDestMode[0] = destMode;
    applyBlendEquation(0);
}

IG_GFX_BLENDING_FUNCTION igPsx2VisualContext::getBlendingSource() const {
    return _blendSrcMode[0];
}

IG_GFX_BLENDING_FUNCTION igPsx2VisualContext::getBlendingDestination() const {
    return _blendDestMode[0];
}

void igPsx2VisualContext::setBlendingSourceDestination(IG_GFX_BLENDING_FUNCTION srcMode, IG_GFX_BLENDING_FUNCTION destMode) {
    if (_blendSrcMode[0] == srcMode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_0) += 1;
    }
    if (_blendDestMode[0] == destMode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_0) += 1;
    }
    _blendSrcMode[0] = srcMode;
    _blendDestMode[0] = destMode;
    applyBlendEquation(0);
}

void igPsx2VisualContext::setBlendingStageFunc(IG_GFX_BLENDING_FUNCTION source, IG_GFX_BLENDING_FUNCTION destination, unsigned char blendConstant, int stage) {
    int n;
    int j;
    if (stage < 15) {
        n = stage;
    } else {
        n = 15;
    }
    if (n < 8) {
        if (_blendSrcMode[n] == source) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_0 + n) += 1;
        }
        if (_blendDestMode[n] == destination) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_0 + n) += 1;
        }
        if (_blendConst[n] == (blendConstant & 0xFF)) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_0 + n) += 1;
        }
    }
    _blendSrcMode[n] = source;
    _blendDestMode[n] = destination;
    _blendConst[n] = blendConstant & 0xFF;
    if (n > 1) {
        j = n - 1;
    } else {
        j = 0;
    }
    p2CurrentProgram = n;
    p2CurrentGsRegisters = p2GsRegisterSets + j;
    applyBlendEquation(n);
    p2CurrentProgram = 0;
    p2CurrentGsRegisters = p2GsRegisterSets;
}

/* Sets the GS blend equation of a stage from the stage's blend functions and constant. */
void igPsx2VisualContext::applyBlendEquation(int stage) {
    Psx2BlendEquation *table;
    int a = 2, b = 2, c = 2, d = 0, fix = -1;
    Psx2BlendEquation *equation;

    table = g_blendEquationTables[_blendSrcMode[stage]];
    if (table != 0) {
        equation = table + _blendDestMode[stage];
        fix = equation->fix;
        a = equation->a;
        b = equation->b;
        c = equation->c;
        d = equation->d;
        if (fix == -2) {
            fix = _blendConst[stage];
        }
    }
    if (fix == -1) {
        a = 2;
        d = 0;
        b = 2;
        c = 2;
        fix = 0x80;
    }
    p2SetBlendEquation(a, b, c, d, fix);
}

void igPsx2VisualContext::setAlphaTestState(bool enb)
{
    if (g_igPsx2DisableExt_alphaTestDisabled != 0)
        enb = 0;
    if (_alphaEnable == enb)
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_ALPHA_ENABLE) += 1;
    _alphaEnable = enb;
    if (enb) {
        p2EnableCapability(3);
        updateAlphaTest();
    } else {
        p2DisableCapability(3);
    }
}

bool igPsx2VisualContext::getAlphaTestState() const {
    return _alphaEnable;
}

void igPsx2VisualContext::setAlphaFunc(IG_GFX_ALPHA_FUNCTION afunc) {
    if (_alphaFunc == afunc) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_ALPHA_FUNCTION) += 1;
    }
    _alphaFunc = afunc;
    updateAlphaTest();
}

IG_GFX_ALPHA_FUNCTION igPsx2VisualContext::getAlphaFunc() const {
    return _alphaFunc;
}

void igPsx2VisualContext::setAlphaRefValue(float val) {
    if (_alphaVal == val) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_ALPHA_VALUE) += 1;
    }
    _alphaVal = val;
    updateAlphaTest();
}

float igPsx2VisualContext::getAlphaRefValue() const {
    return _alphaVal;
}

void igPsx2VisualContext::updateAlphaTest() {
    if (_alphaEnable == 1) {
        int reference = (int)(128.0f * (float)_alphaVal);
        p2SetAlphaTest(g_p2AlphaTests[_alphaFunc], reference, 0);
    }
}

void igPsx2VisualContext::setMatrixOptimizationState(bool enable) {
    int state;
    if (g_igPsx2DisableExt_matrixOptimizationDisabled != 0) {
        enable = 0;
    }
    state = enable & 0xFF;
    if (_matrixOptimizationEnable == state) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATRIX_OPTIMIZATION_ENABLE) += 1;
    }
    _matrixOptimizationEnable = enable;
    if (state == 1) {
        p2DisableCapability(P2_CAP_SEPARATE_PROGRAMS);
        return;
    }
    p2EnableCapability(P2_CAP_SEPARATE_PROGRAMS);
}

bool igPsx2VisualContext::getMatrixOptimizationState()
{
    return _matrixOptimizationEnable;
}

void igPsx2VisualContext::setViewportClippingState(bool enable) {
    if (g_igPsx2DisableExt_clippingDisabled != 0) enable = 0;
    if (_clippingEnable == enable) g_redundantClippingCount += 1;
    _clippingEnable = enable;
    if (enable == 1) p2EnableCapability(P2_CAP_VIEWPORT_CLIPPING);
    else p2DisableCapability(P2_CAP_VIEWPORT_CLIPPING);
}

bool igPsx2VisualContext::getViewportClippingState() const {
    return _clippingEnable;
}

void igPsx2VisualContext::setClippingType(int type) {
    if (type == IG_GFX_CLIPPING_TYPE_GUARDBAND_PSX2) {
        p2EnableCapability(P2_CAP_GUARD_BAND_CLIPPING);
        return;
    }
    p2DisableCapability(P2_CAP_GUARD_BAND_CLIPPING);
}

void igPsx2VisualContext::setColorMask(bool r, bool g, bool b, bool a) {
    _colorMaskR = r;
    _colorMaskG = g;
    _colorMaskB = b;
    _colorMaskA = a;
    p2SetColourMask(r, g, b, a);
}

void igPsx2VisualContext::getColorMask(bool &r, bool &g, bool &b, bool &a) const {
    r = _colorMaskR;
    g = _colorMaskG;
    b = _colorMaskB;
    a = _colorMaskA;
}

void igPsx2VisualContext::setShadingMode(IG_GFX_SHADING_MODE mode) {
    if (_shadingMode == mode) {
        g_redundantShadeModeCount += 1;
    }
    _shadingMode = mode;
    if (g_p2ShadingModes[mode] == 1) {
        p2DisableCapability(0x11);
        return;
    }
    p2EnableCapability(0x11);
}

IG_GFX_SHADING_MODE igPsx2VisualContext::getShadingMode() const {
    return _shadingMode;
}

void igPsx2VisualContext::setCullFaceState(bool enable) {

    if (g_igPsx2DisableExt_cullFaceDisabled != 0) {
        enable = false;
    }
    if (_cullFaceEnable == enable) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_CULL_FACE_ENABLE) += 1;
    }
    _cullFaceEnable = enable;
    if (enable) {
        p2EnableCapability(g_p2CullFaceCapabilities[_cullFaceMode]);
        return;
    }
    p2DisableCapability(g_p2CullFaceCapabilities[_cullFaceMode]);
}

bool igPsx2VisualContext::getCullFaceState() const {
    return _cullFaceEnable;
}

void igPsx2VisualContext::setCullFaceMode(IG_GFX_CULL_FACE_MODE m) {
    int previousMode;

    previousMode = _cullFaceMode;
    if ((previousMode != m) && (_cullFaceEnable != 0)) {
        p2DisableCapability(g_p2CullFaceCapabilities[previousMode]);
        p2EnableCapability(g_p2CullFaceCapabilities[m]);
    }
    if (_cullFaceMode == m) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_CULL_FACE_MODE) += 1;
    }
    _cullFaceMode = m;
}

IG_GFX_CULL_FACE_MODE igPsx2VisualContext::getCullFaceMode() const {
    return _cullFaceMode;
}

void igPsx2VisualContext::setDepthTestState(bool enable) {
    if (g_igPsx2DisableExt_depthTestDisabled != 0) {
        enable = false;
    }
    if (_depthTestEnable == enable) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_DEPTH_TEST_ENABLE) += 1;
    }
    if (_depthTestEnable != enable) {
        _depthTestEnable = enable;
        if (enable) {
            p2EnableCapability(0);
            updateDepthFunction();
            return;
        }
        p2DisableCapability(0);
    }
}

bool igPsx2VisualContext::getDepthTestState() const {
    return _depthTestEnable;
}

void igPsx2VisualContext::setDepthTestFunction(int func) {
    if (_depthTestFunc == func) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_DEPTH_TEST_FUNCTION) += 1;
    }
    _depthTestFunc = func;
    updateDepthFunction();
    if (_depthTestFunc & 4) {
        _uiClearDepth = (unsigned)(2147483648.0f * _clearDepth);
    } else {
        _uiClearDepth = (unsigned)(2147483648.0f * (1.0f - _clearDepth));
    }
}

int igPsx2VisualContext::getDepthTestFunction() const {
    return _depthTestFunc;
}

void igPsx2VisualContext::setDepthWriteState(bool enable) {
    if (_bDepthWrite == (enable & 0xFF)) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_DEPTH_WRITE) += 1;
    }
    _bDepthWrite = enable;
    updateDepthFunction();
}

bool igPsx2VisualContext::getDepthWriteState() const {
    return _bDepthWrite;
}

void igPsx2VisualContext::updateDepthFunction() {
    if (_bDepthWrite == 1) {
        p2SetDepthFunction(g_p2DepthFunctions[_depthTestFunc], 0);
        return;
    }
    p2SetDepthFunction(g_p2DepthFunctions[_depthTestFunc], 1);
}

void igPsx2VisualContext::setStencilState(bool enable) {
    if (_stencilState == enable) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_STENCIL_STATE) += 1;
    }
    _stencilState = enable;
    if (enable && (_stencilFunc != 7)) {
        p2EnableCapability(4);
    } else {
        p2DisableCapability(4);
    }
}

bool igPsx2VisualContext::getStencilState() const {
    return _stencilState != 0;
}

void igPsx2VisualContext::setStencilRefVal(unsigned int stenRef) {
    if (_stencilRefVal == stenRef) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_STENCIL_REFERENCE_VALUE) += 1;
    }
    _stencilRefVal = stenRef;
    p2SetDestinationAlphaMode(_stencilRefVal & 1);
}

unsigned igPsx2VisualContext::getStencilRefVal() const {
    return _stencilRefVal;
}

void igPsx2VisualContext::setStencilFunc(IG_GFX_STENCIL_FUNCTION stenFunc) {
    switch (stenFunc) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        if ((_stencilState != 0) && (p2IsCapabilityEnabled(4) == 0)) {
            p2EnableCapability(4);
        }
        break;
    case 7:
        p2DisableCapability(4);
        break;
    }
    if (_stencilFunc == stenFunc) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_STENCIL_FUNCTION) += 1;
    }
    _stencilFunc = stenFunc;
}

IG_GFX_STENCIL_FUNCTION igPsx2VisualContext::getStencilFunc() const {
    return _stencilFunc;
}

void igPsx2VisualContext::setStencilOps(IG_GFX_STENCIL_OPERATION sfail, IG_GFX_STENCIL_OPERATION zpass, IG_GFX_STENCIL_OPERATION zfail) {
}

void igPsx2VisualContext::getStencilOps(IG_GFX_STENCIL_OPERATION &sfail, IG_GFX_STENCIL_OPERATION &zpass, IG_GFX_STENCIL_OPERATION &zfail) const {

}

void igPsx2VisualContext::setStencilReadMask(unsigned int stenRef) {
}

unsigned igPsx2VisualContext::getStencilReadMask() const {
    return -1;
}

void igPsx2VisualContext::setStencilWriteMask(unsigned int stenRef) {
}

unsigned igPsx2VisualContext::getStencilWriteMask() const {
    return -1;
}

void igPsx2VisualContext::setRenderMode(IG_GFX_RENDER_MODE mode) {
    if (_renderMode == mode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_RENDER_MODE) += 1;
    }
    _renderMode = mode;
    if (mode == 0) {
        p2SetPolygonMode(2);
    } else if (mode == 1) {
        p2SetPolygonMode(1);
    } else if (mode == 2) {
        p2SetPolygonMode(0);
    }
}

IG_GFX_RENDER_MODE igPsx2VisualContext::getRenderMode() const {
    return _renderMode;
}

void igPsx2VisualContext::setRenderSides(int renderSides) {
    if (_renderSides == renderSides) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_RENDER_SIDES) += 1;
    }
    _renderSides = renderSides;
}

void igPsx2VisualContext::setFogState(bool enable) {
    if (g_igPsx2DisableExt_fogDisabled != 0) {
        enable = false;
    }
    if (_fogEnable == enable) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_FOG_ENABLE) += 1;
    }
    _fogEnable = enable;
    if (enable) {
        p2EnableCapability(P2_CAP_FOG);
        return;
    }
    p2DisableCapability(P2_CAP_FOG);
}

bool igPsx2VisualContext::getFogState() const {
    return _fogEnable;
}

void igPsx2VisualContext::setFogDensity(float density) {
    int mode;
    if (_fogDensity == density) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_FOG_DENSITY) += 1;
    }
    _fogDensity = density;
    mode = _fogMode;
    p2SetFog(g_p2FogModes[mode], mode, _fogNear, _fogFar, _fogDensity, 1.0f, 0.0f, 0.0f);
}

float igPsx2VisualContext::getFogDensity() const {
    return _fogDensity;
}

void igPsx2VisualContext::setFogMode(IG_GFX_FOG_MODE mode) {
    if (_fogMode == mode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_FOG_MODE) += 1;
    }
    _fogMode = mode;
    p2SetFog(g_p2FogModes[_fogMode], _fogMode, _fogNear, _fogFar, _fogDensity, 1.0f, 0.0f, 0.0f);
}

IG_GFX_FOG_MODE igPsx2VisualContext::getFogMode() const {
    return _fogMode;
}

void igPsx2VisualContext::setFogColor(const igVec4f &color) {
    if (_fogColor == color) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_FOG_COLOR) += 1;
    }
    _fogColor = color;
    p2SetFogColour((color)[0], (color)[1], (color)[2]);
}

void igPsx2VisualContext::getFogColor(igVec4f &color) const {
    color.vec[0] = (float) _fogColor[0];
    color.vec[1] = (float) _fogColor[1];
    color.vec[2] = (float) _fogColor[2];
    color.vec[3] = (float) _fogColor[3];
}

void igPsx2VisualContext::setFogNear(float fogNear) {
    int mode;

    if (_fogNear == fogNear) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_FOG_NEAR) += 1;
    }
    _fogNear = fogNear;
    mode = _fogMode;
    p2SetFog(g_p2FogModes[mode], mode, _fogNear, _fogFar, _fogDensity, 1.0f, 0.0f, 0.0f);
}

float igPsx2VisualContext::getFogNear() const {
    return _fogNear;
}

void igPsx2VisualContext::setFogFar(float fogFar) {
    int mode;

    if (_fogFar == fogFar) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_FOG_FAR) += 1;
    }
    _fogFar = fogFar;
    mode = _fogMode;
    p2SetFog(g_p2FogModes[mode], mode, _fogNear, _fogFar, _fogDensity, 1.0f, 0.0f, 0.0f);
}

float igPsx2VisualContext::getFogFar() const {
    return _fogFar;
}

igResult igPsx2VisualContext::setVideoMode(igVideoFormat &pFormat) {
    if (_iContextOpen == 1) {
        return g_resultFailure;
    } else if (&pFormat == 0) {
        return g_resultFailure;
    } else {
        _videoMode._bFullScreen = pFormat._bFullScreen;
        _videoMode._bInterlaced = pFormat._bInterlaced;
        _videoMode._iFieldCount = pFormat._iFieldCount;
        _videoMode._iFieldSize = pFormat._iFieldSize;
        _videoMode._fRefreshRate = pFormat._fRefreshRate;
        _videoMode._iSwapInterval = pFormat._iSwapInterval;
        _videoMode._iVideoType = pFormat._iVideoType;
        return g_resultSuccess;
    }
}

void igPsx2VisualContext::getVideoMode(igVideoFormat &pMode) {
    igVideoFormat *videoMode = &_videoMode;
    pMode._bFullScreen = videoMode->_bFullScreen;
    pMode._bInterlaced = videoMode->_bInterlaced;
    pMode._iFieldCount = videoMode->_iFieldCount;
    pMode._iFieldSize = videoMode->_iFieldSize;
    pMode._fRefreshRate = videoMode->_fRefreshRate;
    pMode._iSwapInterval = videoMode->_iSwapInterval;
    pMode._iVideoType = videoMode->_iVideoType;
}

int igPsx2VisualContext::setColorScalerState(int state) {
    if (_colorScalerState == state) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_COLOR_SCALER_STATE) += 1;
    }
    _colorScalerState = state;
    return p2SetColorScaler(g_p2ColorScalerStates[state], _colorScalerValue.vec) != 0;
}

void igPsx2VisualContext::setColorScalerValue(const float *value) {
    if (colorEqual(_colorScalerValue.vec, value)) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_COLOR_SCALER_VALUE) += 1;
    }
    _colorScalerValue.vec[0] = value[0];
    _colorScalerValue.vec[1] = value[1];
    _colorScalerValue.vec[2] = value[2];
    _colorScalerValue.vec[3] = value[3];
    p2SetColorScaler(g_p2ColorScalerStates[_colorScalerState], _colorScalerValue.vec);
}

void igPsx2VisualContext::setColorClampState(int state) {
    if (_colorClampState == (state & 0xFF)) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_COLOR_CLAMP_STATE) += 1;
    }
    _colorClampState = state;
    if (state != 0) {
        p2SetColourClamp(1);
        return;
    }
    p2SetColourClamp(0);
}

void igPsx2VisualContext::setAlphaBlendingControl(int state) {
    if (_alphaBlendingControl == (unsigned char)state) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_ALPHA_BLENDING_CONTROL) += 1;
    }
    _alphaBlendingControl = state;
    p2SetPixelAlphaBlend(state);
}

void igPsx2VisualContext::setAlphaBlendingCorrection(int state) {
    if (_alphaBlendingCorrection == (unsigned char)state) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_ALPHA_BLENDING_CORRECTION) += 1;
    }
    _alphaBlendingCorrection = state;
    p2SetFrameBufferAlpha(state);
}

void igPsx2VisualContext::setPixelPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE mode) {
    if (_pixelPipelineMode == mode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_PIXEL_PIPELINE_MODE)++;
    }
    _pixelPipelineMode = mode;
    if (_bMultiPassNum > 1 && _pixelPipelineMode == IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE) {
        if (p2IsCapabilityEnabled(P2_CAP_MULTIPASS) == 0) {
            p2EnableCapability(P2_CAP_MULTIPASS);
        }
    } else {
        if (p2IsCapabilityEnabled(P2_CAP_MULTIPASS) != 0) {
            p2DisableCapability(P2_CAP_MULTIPASS);
        }
    }
}

void igPsx2VisualContext::setDitherState(bool enable) {
    if (_ditherState == enable) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_DITHER_STATE) += 1;
    }
    _ditherState = enable;
    if (enable) {
        p2EnableCapability(0xB);
    } else {
        p2DisableCapability(0xB);
    }
}

void igPsx2VisualContext::setDitherMatrix(long long matrix) {
    if (_ditherMatrix == matrix) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_DITHER_MATRIX) += 1;
    }
    _ditherMatrix = matrix;
    p2SetDitherMatrix(matrix);
}

void igPsx2VisualContext::setMultiPassCount(int passCount) {
    if (_bMultiPassNum == passCount) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MULTI_PASS_COUNT) += 1;
    }
    _bMultiPassNum = passCount;
    p2SetPassCount(_bMultiPassNum);
    if (_bMultiPassNum > 1 && _pixelPipelineMode == IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE) {
        if (p2IsCapabilityEnabled(P2_CAP_MULTIPASS) == 0) {
            p2EnableCapability(P2_CAP_MULTIPASS);
        }
    } else if (p2IsCapabilityEnabled(P2_CAP_MULTIPASS) != 0) {
        p2DisableCapability(P2_CAP_MULTIPASS);
    }
}
}
}

