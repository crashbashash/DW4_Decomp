long long g_redundantLightingCount;
int g_maxLights;
int *g_activeLights;

void p2Light::reset() {
    slot = 0;
    position[0] = 0.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    position[3] = 1.0f;
    localDirection[0] = 0.0f;
    localDirection[1] = 0.0f;
    localDirection[2] = 1.0f;
    diffuse[0] = 1.0f;
    diffuse[1] = 1.0f;
    diffuse[2] = 1.0f;
    diffuse[3] = 1.0f;
    ambient[0] = 0.6f;
    ambient[1] = 0.6f;
    ambient[2] = 0.6f;
    ambient[3] = 1.0f;
    specular[0] = 0.0f;
    specular[1] = 0.0f;
    specular[2] = 0.0f;
    specular[3] = 1.0f;
    cutoffAngle = 180.0f;
    attenuation[0] = 1.0f;
    attenuation[1] = 0.0f;
    attenuation[2] = 0.0f;
    falloff = 0.0f;
    enabled = 0;
    lightType = IG_GFX_LIGHT_TYPE_DIRECTIONAL;
    type = P2_LIGHT_DIRECTIONAL;
    direction[0] = 0.0f;
    direction[1] = 0.0f;
    direction[2] = 0.0f;
    eyePosition[0] = 0.0f;
    eyePosition[1] = 0.0f;
    eyePosition[2] = 0.0f;
    flags = P2_LIGHT_CHANGED;
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::initializeLighting() {
    int lightCount = 0x20;
    igGetRegistryValue(ArkCore->getRegistry(), igRegistry::SECTION_GFX, "IG_GFX_VC_LIGHT_ARRAY_SIZE", lightCount, 0x20);
    igPsx2LightPool *pool = new (this->getListMemoryPool()) igPsx2LightPool(lightCount, "IG_GFX_VC_LIGHT_ARRAY_SIZE");
    _pLightList = pool;
    p2Material *material = (p2Material *)Gap::Core::igMemory::igMallocAlignedFromPool(sizeof(p2Material), 0x10, this->getInternalMemoryPool());
    if (material != 0) material->reset();
    _currentMaterial = material;
    _currentMaterial->reset();
    g_maxLights = getCapability(IG_GFX_CAPABILITY_MAX_LIGHTS);
    g_activeLights = (int *)this->getInternalMemoryPool()->malloc(g_maxLights * 4);
    for (int i = 0; i < g_maxLights; i++) {
        g_activeLights[i] = -1;
    }
    g_gfxIdentityMatrix.makeIdentity();
}

void igPsx2VisualContext::uninitializeLighting(int keepStorage) {
    int handle = _pLightList->capacity - 1;
    while (-1 < handle) {
        if (_pLightList->isIndexAllocated(handle)) {
            deleteLight(handle);
        }
        handle--;
    }
    if (keepStorage == 0) {
        igPsx2LightPool *pool = _pLightList;
        delete pool;
        _pLightList = 0;
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)g_activeLights);
        if (_currentMaterial != 0) {
            Gap::Core::igMemory::operator delete(_currentMaterial);
        }
    }
}
}
}

static inline bool vectorEqual(const float *a, const float *b) {
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2];
}

static inline bool colorEqual(const float *a, const float *b) {
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3];
}

static inline void copyColor(float *to, const igVec4f &from) {
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
}

static inline void copyColor(igVec4f &to, const float *from) {
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
}

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::setLightingState(bool enb) {
    if (_bLightingEnabled == (enb & 0xFF)) {
        g_redundantLightingCount += 1;
    }
    if (g_igPsx2DisableExt_lightingDisabled) {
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
    igPsx2LightPool *pool = _pLightList;
    int handle = pool->getFreeElement();
    p2Light *light = &_pLightList->elements[handle];
    light->reset();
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
    p2Light *light = &_pLightList->elements[lighthandle];
    /* matching construct: retail tests the element pointer twice (the pool's element accessor checks it too); one
     * test is 8 bytes shorter */
    if (light != 0 && light != 0) {
        if (light->enabled != 0) {
            setLightState(lighthandle, 0);
        }
        igPsx2LightPool *pool = _pLightList;
        pool->freeElement(lighthandle);
    }
}

bool igPsx2VisualContext::setLightState(int lightHandle, bool enable) {
    int i;
    p2Light *light = &_pLightList->elements[lightHandle];
    if (light == 0) {
        return false;
    }
    if (light->enabled == enable) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT) += 1;
    }
    if (light->enabled == enable) {
        return true;
    }
    if (enable) {
        for (i = 0; i < g_maxLights; i++) {
            if (g_activeLights[i] < 0) {
                light->slot = i;
                g_activeLights[i] = (int)light;
                light->enabled = true;
                commitLight(light);
                p2EnableLight(i);
                return true;
            }
        }
        return false;
    }
    p2DisableLight(light->slot);
    light->enabled = 0;
    g_activeLights[light->slot] = -1;
    return true;
}

bool igPsx2VisualContext::getLightState(int lightHandle) const {
    p2Light *light = &_pLightList->elements[lightHandle];
    return light->enabled;
}

IG_GFX_LIGHT_TYPE igPsx2VisualContext::getLightType(int handle) const {
    p2Light *light = &_pLightList->elements[handle];
    return (IG_GFX_LIGHT_TYPE)light->lightType;
}

void igPsx2VisualContext::setLightDiffuse(int handle, const igVec4f &diffuse) {
    p2Light *light = &_pLightList->elements[handle];
    if (light != 0) {
        if (colorEqual(light->diffuse, diffuse.vec)) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_DIFFUSE) += 1;
        }
        copyColor(light->diffuse, diffuse);
        commitLight(light);
    }
}

void igPsx2VisualContext::setLightSpecular(int handle, const igVec4f &specular) {
    p2Light *light = &_pLightList->elements[handle];
    if (light != 0) {
        if (colorEqual(light->specular, specular.vec)) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPECULAR) += 1;
        }
        copyColor(light->specular, specular);
        unsigned int oldFlags = light->flags;
        if (specular[0] != 0.0f || specular[1] != 0.0f || specular[2] != 0.0f) {
            light->flags |= P2_LIGHT_SPECULAR;
        } else {
            light->flags = oldFlags & ~P2_LIGHT_SPECULAR;
        }
        if (oldFlags != light->flags) {
            light->flags = light->flags | P2_LIGHT_CHANGED;
        }
        commitLight(light);
    }
}

void igPsx2VisualContext::setLightAmbient(int handle, const igVec4f &ambient) {
    p2Light *light = &_pLightList->elements[handle];
    if (light != 0) {
        if (colorEqual(light->ambient, ambient.vec)) {
            /* A bug of the original: the count is the render sides', not the ambient colour's */
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_RENDER_SIDES) += 1;
        }
        copyColor(light->ambient, ambient);
        unsigned int oldFlags = light->flags;
        if (ambient[0] != 0.0f || ambient[1] != 0.0f || ambient[2] != 0.0f) {
            light->flags |= P2_LIGHT_AMBIENT;
        } else {
            light->flags = oldFlags & ~P2_LIGHT_AMBIENT;
        }
        if (oldFlags != light->flags) {
            light->flags |= P2_LIGHT_CHANGED;
        }
        commitLight(light);
    }
}

void igPsx2VisualContext::setLightDirection(int handle, const igVec3f &direction) {
    p2Light *light = &_pLightList->elements[handle];
    if (light != 0) {
        if (vectorEqual(light->localDirection, direction.vec)) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPOT_DIRECTION) += 1;
        }
        light->localDirection[0] = direction[0];
        light->localDirection[1] = direction[1];
        light->localDirection[2] = direction[2];
        if (light->lightType == IG_GFX_LIGHT_TYPE_DIRECTIONAL) {
            igMatrix44f modelView(0);
            /* matching construct: the y and z components are named through pointers, which retail holds across
             * the matrix call into the normalisation; igVec3f's set and normalize load the components in another order, and
             * with the direction as a reference the function is 12 bytes shorter */
            float *y = &light->direction[1];
            float *z = &light->direction[2];
            light->direction[0] = -direction[0];
            *y = -direction[1];
            *z = -direction[2];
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
            ((igVec3f *)light->direction)->transformVector(direction, modelView);
            ((igVec3f *)light->direction)->normalize();
        }
        commitLight(light);
    }
}

void igPsx2VisualContext::setLightPosition(int handle, const igVec3f &position) {
    igMatrix44f modelView(0);
    p2Light *light = &_pLightList->elements[handle];
    if (light != 0) {
        if (vectorEqual(light->position, position.vec)) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_POSITION) += 1;
        }
        light->position[0] = position[0];
        light->position[1] = position[1];
        light->position[2] = position[2];
        if (light->lightType != IG_GFX_LIGHT_TYPE_DIRECTIONAL) {
            getMatrix(IG_GFX_MATRIX_STACK_MODELVIEW, modelView);
            ((igVec3f *)light->eyePosition)->transformPoint(position, modelView);
        }
        commitLight(light);
    }
}

/* A spot light with this angle has no cone: it lights to all sides. */
#define FULL_CONE 180.0f

/* The angle between the axis of a spot light and the edge of its cone. */
void igPsx2VisualContext::setLightCutoffAngle(int handle, float degrees) {
    p2Light *light = &_pLightList->elements[handle];

    if (light != 0) {
        unsigned int oldFlags = light->flags;
        if (light->cutoffAngle == degrees) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPOT_CUTOFF) += 1;
        }
        light->cutoffAngle = degrees;
        if (light->lightType == IG_GFX_LIGHT_TYPE_SPOT && degrees != FULL_CONE) {
            light->flags |= P2_LIGHT_SPOT_CONE;
        } else {
            light->flags &= ~P2_LIGHT_SPOT_CONE;
        }
        if (oldFlags != light->flags) {
            light->flags |= P2_LIGHT_CHANGED;
        }
        commitLight(light);
    }
}

/* How fast a spot light falls off towards the edge of its cone; the renderer has the rate times 128. */
#define P2_LIGHT_FALLOFF_SCALE 128.0f
void igPsx2VisualContext::setLightFalloffRate(int handle, float rate) {
    p2Light *light = &_pLightList->elements[handle];
    if (light != 0) {
        float scaled = P2_LIGHT_FALLOFF_SCALE * rate;
        if (light->falloff == scaled) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_SPOT_EXPONENT) += 1;
        }
        light->falloff = scaled;
        commitLight(light);
    }
}

/* How a light fades with the distance: divided by a constant, a linear and a quadratic part. The light's
 * flags say whether it fades at all, and whether by the linear part alone. */
void igPsx2VisualContext::setLightAttenuation(int handle, const igVec3f &attenuation) {
    p2Light *light = &_pLightList->elements[handle];
    if (light != 0) {
        if (light->attenuation[0] == attenuation[0]) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_CONSTANT_ATTENUATION) += 1;
        }
        if (light->attenuation[1] == attenuation[1]) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_LINEAR_ATTENUATION) += 1;
        }
        if (light->attenuation[2] == attenuation[2]) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_LIGHT_QUADRATIC_ATTENUATION) += 1;
        }
        light->attenuation[0] = attenuation[0];
        light->attenuation[1] = attenuation[1];
        light->attenuation[2] = attenuation[2];
        unsigned int oldFlags = light->flags;
        if (attenuation[0] != 1.0f || attenuation[1] != 0.0f || attenuation[2] != 0.0f) {
            light->flags |= P2_LIGHT_ATTENUATED;
            if (attenuation[0] == 0.0f && attenuation[1] != 0.0f && attenuation[2] == 0.0f) {
                light->flags |= P2_LIGHT_LINEAR_ATTENUATION;
            } else {
                light->flags &= ~P2_LIGHT_LINEAR_ATTENUATION;
            }
        } else {
            light->flags = oldFlags & ~(P2_LIGHT_ATTENUATED | P2_LIGHT_LINEAR_ATTENUATION);
        }
        if (oldFlags != light->flags) {
            light->flags |= P2_LIGHT_CHANGED;
        }
        commitLight(light);
    }
}

void igPsx2VisualContext::getLightDiffuse(int handle, igVec4f &diffuse) const {
    const p2Light *light = &_pLightList->elements[handle];
    copyColor(diffuse, light->diffuse);
}

void igPsx2VisualContext::getLightAmbient(int handle, igVec4f &ambient) const {
    const p2Light *light = &_pLightList->elements[handle];
    copyColor(ambient, light->ambient);
}

void igPsx2VisualContext::getLightSpecular(int handle, igVec4f &specular) const {
    const p2Light *light = &_pLightList->elements[handle];
    copyColor(specular, light->specular);
}

void igPsx2VisualContext::getLightPosition(int handle, igVec3f &position) const {
    const p2Light *light = &_pLightList->elements[handle];
    position[0] = light->position[0];
    position[1] = light->position[1];
    position[2] = light->position[2];
}

void igPsx2VisualContext::getLightDirection(int handle, igVec3f &direction) const {
    const p2Light *light = &_pLightList->elements[handle];
    direction[0] = light->localDirection[0];
    direction[1] = light->localDirection[1];
    direction[2] = light->localDirection[2];
}

float igPsx2VisualContext::getLightFalloffRate(int handle) const {
    return 0.0f;
}

void igPsx2VisualContext::getLightAttenuation(int handle, igVec3f &attenuation) const {
    const p2Light *light = &_pLightList->elements[handle];
    float constant, linear, quadratic;
    quadratic = light->attenuation[2];
    linear = light->attenuation[1];
    constant = light->attenuation[0];
    attenuation.vec[0] = constant;
    attenuation.vec[1] = linear;
    attenuation.vec[2] = quadratic;
}

float igPsx2VisualContext::getLightCutoffAngle(int handle) const {
    p2Light *light = &_pLightList->elements[handle];
    return light->cutoffAngle;
}

void igPsx2VisualContext::commitLight(p2Light *light) {
    if (light->enabled) {
        p2SetLight(light->slot, light);
    }
}
}
}
