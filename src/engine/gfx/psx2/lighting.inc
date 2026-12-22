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
    g_activeLights = (int *)((igMemoryPoolView *)this->getInternalMemoryPool())->malloc(g_maxLights * 4);
    for (i = 0; i < g_maxLights; i++) {
        g_activeLights[i] = -1;
    }
    g_gfxIdentityMatrix.makeIdentity();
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
    /* matching construct: retail tests the element pointer twice (the pool's element accessor checks it too); one
     * test is 8 bytes shorter */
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
            igMatrix44f modelView(0);
            /* matching construct: the y and z components are named through pointers, which retail holds across
             * the matrix call into the normalisation; igVec3f's set and normalize load the components in another order, and
             * with the direction as a reference the function is 12 bytes shorter */
            float *y = &light->direction[1];
            float *z = &light->direction[2];
            light->direction[0] = -d[0];
            *y = -d[1];
            *z = -d[2];
            getMatrix(IG_GFX_MATRIX_STACK_MODELVIEW, modelView);
            ((igVec3f *)light->direction)->transformVector(*(igVec3f *)light->direction, modelView);
            const float length = ((igVec3f *)light->direction)->length();
            const float inv = 1.0f / length;
            light->direction[0] *= inv;
            *y *= inv;
            *z *= inv;
        } else if (light->lightType == IG_GFX_LIGHT_TYPE_SPOT) {
            igMatrix44f modelView(0);
            getMatrix(IG_GFX_MATRIX_STACK_MODELVIEW, modelView);
            ((igVec3f *)light->direction)->transformVector(d, modelView);
            ((igVec3f *)light->direction)->normalize();
        }
        commitLight(light);
    }
}

void igPsx2VisualContext::setLightPosition(int handle, const igVec3f &p) {
    igMatrix44f modelView(0);
    p2Light *light = lightAt(this, handle);
    if (light != 0) {
        if (vectorEqual(light->position, p.vec)) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_POSITION) += 1;
        }
        light->position[0] = p[0];
        light->position[1] = p[1];
        light->position[2] = p[2];
        if (light->lightType != IG_GFX_LIGHT_TYPE_DIRECTIONAL) {
            getMatrix(IG_GFX_MATRIX_STACK_MODELVIEW, modelView);
            ((igVec3f *)light->eyePosition)->transformPoint(p, modelView);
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
