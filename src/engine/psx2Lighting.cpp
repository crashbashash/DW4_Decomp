#include <string.h>
#include "dw4/p2/p2core.h"
#include "dw4/p2/p2dma.h"
#include "dw4/p2/dmaChannel.h"
#include "dw4/p2/p2draw.h"
#include "dw4/p2/p2lighting.h"
#include "dw4/p2/p2packet.h"
#include "dw4/p2/p2vu0.h"
#include "dw4/p2/renderState.h"
#include "dw4/p2/p2viewport.h"
#include <math.h>

/* The lighting features of the VU1 programs. Each is a bit of p2VertexArrayMask, the capabilities the
 * program variant search matches, and a slot of p2VariantSlots, which holds the variant selected. */
enum {
    P2_FEATURE_INFINITE_LIGHTS = 7,      /* at most four directional lights (INFINITE_4) */
    P2_FEATURE_LOCAL_OBJECT_LIGHTS = 8,  /* local lights lit in object space (LOCAL_OBJ) */
    P2_FEATURE_DIRECTIONAL_LIGHTS = 13,  /* more directional lights (LIGHT_N_..._DIRECTIONAL) */
    P2_FEATURE_LOCAL_LIGHTS = 14,        /* local lights lit in eye space (POSITIONAL, LOCAL) */
    P2_FEATURE_SPOT_LIGHTS = 15          /* spot lights (SPOT) */
};

/* p2VertexArrayMask: the bits of the five lighting features, the normal arrays only lighting reads. */
enum {
    P2_NORMAL_ARRAYS = 0xE180
};

/* p2RefreshLightState's light classification: which programs and light record fields the draw takes. */
typedef struct p2LightClassification {
    int useInfiniteProgram;             /* the four-infinite-light program lights the draw */
    int localLightCount;                /* point and spot lights */
    int spotCone;                       /* the light records carry a spot cone, */
    int specular;                       /* a specular colour, */
    int attenuation;                    /* an attenuation */
    int localAmbient;                   /* a local light has an ambient colour */
    int linearAttenuationCount;         /* the local lights that attenuate linearly only */
    char useLocalProgram[5];            /* 1 local, 2 local with infinite lights, 3 spot, 4 spot with infinite lights */
} p2LightClassification;

char p2LightingEnabled;
char p2LightsNeedTransform;
float p2NormalMatrix[16] = {
    1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f
};

/* The variant of each lighting feature, indexed by the colour-material mode (bits 0-2) and: for the
 * infinite lights, specular lighting (bit 3); for the local lights, more than one light (bit 3) and
 * linear attenuation only (bit 4); for the spot lights, one spot light alone (bit 3). */
int p2InfiniteLightVariants[16] = { 0, 2, 1, 0, 3, 4, 0, 0, 5, 7, 6, 10, 8, 9, 5, 5 };
int p2LocalObjectLightVariants[32] = {
    0, 2, 1, 0, 3, 4, 0, 0, 5, 7, 6, 5, 8, 9, 5, 5, 10, 12, 11, 10, 13, 14, 10, 10, 15, 17, 16, 15,
    18, 19, 15, 15
};
int p2LocalLightVariants[32] = {
    1, 3, 2, 1, 4, 5, 1, 1, 7, 9, 8, 7, 10, 11, 7, 7, 12, 14, 13, 12, 15, 16, 12, 12, 17, 19, 18,
    17, 20, 21, 17, 17
};
int p2SpotLightVariants[16] = { 0, 2, 1, 0, 3, 4, 0, 0, 6, 8, 7, 6, 9, 10, 6, 6 };
int p2SpotInfiniteLightVariants[8] = { 11, 13, 12, 11, 14, 15, 11, 11 };

int p2LightsChanged = 1;
int p2MaterialSpecularState = 1;

/* p2UpdateLights' own packet words: the DMA tag, the VIF codes that wait for the last program, unpack three- and
 * four-float vectors, mark the packet and pad it. */
p2DmaTag p2LightsTag = { 0, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2LightsFlush = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2LightsUnpackVec3 = { 0, 0, P2_VIF_UNPACK_V3 };
p2VifCode p2LightsUnpackVec4 = { 0, 0, P2_VIF_UNPACK_V4 };
p2VifCode p2LightsMark = { 9, 0, P2_VIF_MARK };

p2DmaTag p2LightingTag = { 0, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2LightingFlush = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2LightingUnpack = { 0, 0, P2_VIF_UNPACK_V4 };
p2VifCode p2LightingMark = { 9, 0, P2_VIF_MARK };

unsigned short p2MatrixAddresses[8] = { 0, 4, 6, 0xC, 0x10, 0x14, 0, 0 };
p2VifCode p2MatrixFlush = { 0, 0, P2_VIF_FLUSHE };
p2DmaTag p2MatrixTag = { 5, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2MatrixUnpack = { 0, 4, P2_VIF_UNPACK_V4 };
p2VifCode p2MatrixMark = { 7, 0, P2_VIF_MARK };

int p2LightingMode;
float p2LightingColor[4];
int p2ActiveLightCount;
int p2ActivePointLightCount;
int p2DirectionalLightCount;
long long p2StatLightingSwitches;
long long p2StatMaterialSets;
long long p2StatLightingModeSets;
long long p2StatLightSets;
long long p2StatLightSwitches;
unsigned char p2DirectionalLights[P2_LIGHT_SLOTS];

/* The slots of the local lights. */
unsigned char p2LocalLights[P2_LIGHT_SLOTS];
p2Light *p2Lights[P2_LIGHT_SLOTS];
p2Material *p2Materials[P2_MATERIAL_SLOTS];
int p2NormalArraySource;
int p2NormalArrayMask;

p2LightClassification p2LightState;
p2VifCode p2LightsNop;
p2VifCode p2LightingNop;
int p2MatricesChanged;
float p2LightMatrix[16];
p2VifCode p2MatrixNop;

void p2InitLighting(void) {
    int i;

    for (i = 0; i < P2_LIGHT_SLOTS; i++) {
        p2Lights[i] = 0;
    }
    p2Materials[0] = 0;
    p2Materials[1] = 0;
    p2DirtyFlags |= P2_DIRTY_LIGHTS;
    p2DisableCapability(12);
    p2LightsChanged = 1;
    p2LightsNeedTransform = 0;
    p2LightingProgramBits = 0;
    p2NormalArraySource = 0;
    p2NormalArrayMask = 0;
    p2DisableLighting();
}

void p2EnableLight(int slot) {
    int *active;
    p2Light **light;

    light = &p2Lights[slot];
    active = &(*light)->active;
    if (*active == 0) {
        *active = 1;
        p2ActiveLightCount += 1;
        if ((*light)->type == P2_LIGHT_POINT) {
            p2ActivePointLightCount += 1;
        }
    }
    p2LightsChanged = 1;
    p2StatLightSwitches += 1;
    p2DirtyFlags |= P2_DIRTY_LIGHTS | 0x80;
}

void p2DisableLight(int slot) {
    p2Light **light;
    int *active;

    light = &p2Lights[slot];
    active = &(*light)->active;
    if (*active != 0) {
        *active = 0;
        p2ActiveLightCount -= 1;
        if ((*light)->type == P2_LIGHT_POINT) {
            p2ActivePointLightCount -= 1;
        }
    }
    *light = 0;
    p2LightsChanged = 1;
    p2StatLightSwitches += 1;
    p2DirtyFlags |= P2_DIRTY_LIGHTS | 0x80;
}

void p2EnableLighting(void) {
    if (p2LightingEnabled != 1) {
        p2LightingEnabled = 1;
        p2LightsChanged = 1;
        p2StatLightingSwitches += 1;
        p2DirtyFlags |= P2_DIRTY_LIGHTS | 0x93;
    }
}

void p2DisableLighting(void) {
    if (p2LightingEnabled != 0) {
        p2LightingEnabled = 0;
        p2StatLightingSwitches += 1;
        p2VertexArrayMask &= ~P2_NORMAL_ARRAYS;
        p2LightsChanged = 1;
        p2DirtyFlags |= P2_DIRTY_LIGHTS | 0x93;
    }
}

void p2SetLight(int slot, p2Light *light) {
    if (light->flags & P2_LIGHT_CHANGED) {
        p2LightsChanged = 1;
        light->flags &= ~P2_LIGHT_CHANGED;
    }
    p2StatLightSets += 1;
    p2Lights[slot] = light;
    p2DirtyFlags |= P2_DIRTY_LIGHTS;
}

void p2SetLightingColor(const float *color) {
    memcpy(p2LightingColor, color, sizeof(p2LightingColor));
    p2DirtyFlags |= P2_DIRTY_LIGHTS;
}

void p2SetMaterial(int slot, p2Material *material) {
    p2StatMaterialSets += 1;
    if (material->flags & P2_MATERIAL_CHANGED) {
        p2LightsChanged = 1;
        material->flags &= ~P2_MATERIAL_CHANGED;
    }
    p2Materials[slot] = material;
    p2DirtyFlags |= P2_DIRTY_LIGHTS;
}

static inline bool p2IsMode51(void) {
    return p2LightingMode == 1 || p2LightingMode == 5;
}

static inline bool p2IsMode45(void) {
    return p2LightingMode == 4 || p2LightingMode == 5;
}

static inline bool p2NoLocalAmbient(void) {
    return !p2LightState.localAmbient;
}

/* Every local light attenuates linearly only and none has an ambient colour: the LINEAR_ATT programs
 * take two records per light instead of four. */
static inline bool p2AllLinearAttenuation(void) {
    return p2LightState.linearAttenuationCount == p2LightState.localLightCount && !p2LightState.localAmbient;
}

/* Rebuilds the light tables when a light, the material or the mode changed: the slots of the
 * directional and the local lights, what the lights need, and the lighting features and variants the
 * VU1 programs are chosen by. */
void p2RefreshLightState(void) {
    int cpuLightLoading;
    int colorMaterial;
    char fastSpotLight;
    p2Light *light;
    int found;
    int slot;
    int eyeLocalLight;
    int colorMode;
    int variant;
    unsigned char linearOnly;
    int oldSource;

    cpuLightLoading = (p2ProgramFlags[p2CurrentProgram] >> 21) & 1;
    colorMaterial = (p2ProgramFlags[p2CurrentProgram] >> 12) & 1;
    fastSpotLight = (p2ProgramFlags[p2CurrentProgram] >> 24) & 1;
    if (p2LightingEnabled == 0 || ((p2ProgramFlags[p2CurrentProgram] >> 22) & 1)) {
        p2NormalArraySource = 0;
        p2NormalArrayMask = 0;
        if (p2LightingProgramBits != 0 && cpuLightLoading == 0) {
            p2LightingProgramBits = 0;
            p2DirtyFlags |= 2;
        }
        p2DirtyFlags |= 1;
        p2DirtyFlags &= ~P2_DIRTY_LIGHTS;
        p2VertexArrayMask &= ~P2_NORMAL_ARRAYS;
        return;
    }
    if (p2LightsChanged == 0) {
        return;
    }
    p2LightState.localLightCount = 0;
    p2LightState.spotCone = 0;
    p2LightState.specular = colorMaterial && p2LightingMode == 3 && p2MaterialSpecularState;
    p2LightState.attenuation = 0;
    p2LightState.linearAttenuationCount = 0;
    p2LightState.localAmbient = 0;
    p2DirectionalLightCount = 0;
    for (slot = 0, found = 0; slot < P2_LIGHT_SLOTS && found < p2ActiveLightCount; slot++) {
        light = p2Lights[slot];
        if (light != 0 && light->active != 0) {
            found++;
            switch (light->type) {
            case P2_LIGHT_DIRECTIONAL:
                if (p2DirectionalLightCount < 4) {
                    p2DirectionalLights[p2DirectionalLightCount] = slot;
                    p2DirectionalLightCount++;
                }
                break;
            case P2_LIGHT_SPOT:
                if (light->flags & P2_LIGHT_SPOT_CONE) {
                    p2LightState.spotCone = 1;
                }
                /* fall through: a spot light is a local light */
            case P2_LIGHT_POINT:
                p2LocalLights[p2LightState.localLightCount] = slot;
                p2LightState.localLightCount++;
                if (light->flags & P2_LIGHT_LINEAR_ATTENUATION) {
                    p2LightState.linearAttenuationCount++;
                }
                if (light->flags & P2_LIGHT_AMBIENT) {
                    p2LightState.localAmbient = 1;
                }
                break;
            }
            if (light->flags & P2_LIGHT_ATTENUATED) {
                p2LightState.attenuation = 1;
            }
            if ((light->flags & P2_LIGHT_SPECULAR) && (p2Materials[0]->flags & P2_MATERIAL_SPECULAR) &&
                p2MaterialSpecularState != 0) {
                p2LightState.specular = 1;
            }
        }
    }
    p2LightingProgramBits = 0;
    p2LightState.useInfiniteProgram = 0;
    p2LightState.useLocalProgram[1] = 0;
    p2LightState.useLocalProgram[2] = 0;
    p2LightState.useLocalProgram[3] = 0;
    p2LightState.useLocalProgram[4] = 0;
    p2LightState.useLocalProgram[0] = 0;
    p2VertexArrayMask &= ~P2_NORMAL_ARRAYS;
    if (p2LightState.localLightCount != 0) {
        eyeLocalLight = (p2ProgramFlags[p2CurrentProgram] >> 20) & 1;
        if (found == 1 && p2LightState.specular == 0 && p2LightState.spotCone == 0) {
            colorMode = colorMaterial != 0 ? p2LightingMode : 0;
            linearOnly = p2NoLocalAmbient() && p2LightState.linearAttenuationCount == p2LightState.localLightCount;
            if (linearOnly) {
                variant = colorMode | 0x10;
            } else {
                variant = colorMode;
            }
            p2LightState.useLocalProgram[1] = 1;
            if (eyeLocalLight == 0) {
                p2VertexArrayMask |= 1 << P2_FEATURE_LOCAL_OBJECT_LIGHTS;
                p2VariantSlots[P2_FEATURE_LOCAL_OBJECT_LIGHTS].index = p2LocalObjectLightVariants[variant];
                if (cpuLightLoading == 0) {
                    p2LightingProgramBits = linearOnly ? 0x1000 : 0xC00;
                    p2DirtyFlags |= 2;
                }
            } else {
                p2VertexArrayMask |= 1 << P2_FEATURE_LOCAL_LIGHTS;
                p2VariantSlots[P2_FEATURE_LOCAL_LIGHTS].index = p2LocalLightVariants[variant];
            }
        } else if (p2LightState.localLightCount < 9 && p2LightState.spotCone == 0 && p2LightState.specular == 0) {
            colorMode = colorMaterial != 0 ? p2LightingMode : 0;
            linearOnly = p2NoLocalAmbient() && p2LightState.linearAttenuationCount == p2LightState.localLightCount;
            if (linearOnly) {
                variant = colorMode | 0x18;
            } else {
                variant = colorMode | 8;
            }
            p2LightState.useLocalProgram[1] = 1;
            p2LightState.useLocalProgram[2] = 1;
            if (eyeLocalLight == 0) {
                p2VertexArrayMask |= 1 << P2_FEATURE_LOCAL_OBJECT_LIGHTS;
                p2VariantSlots[P2_FEATURE_LOCAL_OBJECT_LIGHTS].index = p2LocalObjectLightVariants[variant];
                if (cpuLightLoading == 0) {
                    p2LightingProgramBits = linearOnly ? 0x1800 : 0x1400;
                    p2DirtyFlags |= 2;
                }
            } else {
                p2VertexArrayMask |= 1 << P2_FEATURE_LOCAL_LIGHTS;
                p2VariantSlots[P2_FEATURE_LOCAL_LIGHTS].index = p2LocalLightVariants[variant];
            }
        } else if (fastSpotLight && p2LightState.spotCone != 0) {
            p2VertexArrayMask |= 1 << P2_FEATURE_SPOT_LIGHTS;
            if (p2LightState.localLightCount == 1 && p2DirectionalLightCount == 0) {
                p2VariantSlots[P2_FEATURE_SPOT_LIGHTS].index = p2SpotLightVariants[p2LightingMode | 8];
            } else {
                p2VariantSlots[P2_FEATURE_SPOT_LIGHTS].index = p2SpotInfiniteLightVariants[p2LightingMode];
                p2LightState.useLocalProgram[4] = 1;
            }
            p2LightState.specular = 0;
            p2LightState.useLocalProgram[3] = 1;
            p2LightState.attenuation = 0;
        } else if (colorMaterial != 0) {
            p2VertexArrayMask |= 1 << P2_FEATURE_SPOT_LIGHTS;
            p2VariantSlots[P2_FEATURE_SPOT_LIGHTS].index = p2SpotLightVariants[p2LightingMode];
            p2LightState.specular = 1;
            p2LightState.attenuation = 1;
        } else if (p2LightState.spotCone != 0) {
            p2VariantSlots[P2_FEATURE_SPOT_LIGHTS].index = 0;
            p2LightState.specular = 1;
            p2LightState.attenuation = 1;
            p2VertexArrayMask |= 1 << P2_FEATURE_SPOT_LIGHTS;
        } else {
            p2VariantSlots[P2_FEATURE_LOCAL_LIGHTS].index = 0;
            p2LightState.specular = 1;
            p2LightState.attenuation = 1;
            p2LightState.spotCone = 1;
            p2VertexArrayMask |= 1 << P2_FEATURE_LOCAL_LIGHTS;
        }
    } else if (found < 5) {
        p2LightState.useInfiniteProgram = 1;
        p2VertexArrayMask |= 1 << P2_FEATURE_INFINITE_LIGHTS;
        p2VariantSlots[P2_FEATURE_INFINITE_LIGHTS].index =
            p2InfiniteLightVariants[(p2LightState.specular << 3) | (colorMaterial != 0 ? p2LightingMode : 0)];
        if (cpuLightLoading == 0) {
            p2LightingProgramBits = p2LightState.specular != 0 ? 0x800 : 0x400;
            p2DirtyFlags |= 2;
        }
    } else {
        p2VertexArrayMask |= 1 << P2_FEATURE_DIRECTIONAL_LIGHTS;
        if (p2LightState.specular != 0) {
            p2VariantSlots[P2_FEATURE_DIRECTIONAL_LIGHTS].index = 1;
        } else {
            p2VariantSlots[P2_FEATURE_DIRECTIONAL_LIGHTS].index = 0;
        }
    }
    oldSource = p2NormalArraySource;
    p2NormalArrayMask = (int)(p2VertexArrayMask & P2_NORMAL_ARRAYS);
    if (p2VertexArrayMask & (1 << P2_FEATURE_INFINITE_LIGHTS)) {
        p2NormalArraySource = p2VariantSlots[P2_FEATURE_INFINITE_LIGHTS].index;
    } else if (p2VertexArrayMask & (1 << P2_FEATURE_DIRECTIONAL_LIGHTS)) {
        p2NormalArraySource = (p2VariantSlots[P2_FEATURE_DIRECTIONAL_LIGHTS].index << 4) | 0xF;
    } else if (p2VertexArrayMask & (1 << P2_FEATURE_LOCAL_LIGHTS)) {
        p2NormalArraySource = (p2VariantSlots[P2_FEATURE_LOCAL_LIGHTS].index << 9) | 0x1FF;
    } else if (p2VertexArrayMask & (1 << P2_FEATURE_SPOT_LIGHTS)) {
        p2NormalArraySource = (p2VariantSlots[P2_FEATURE_SPOT_LIGHTS].index << 10) | 0x3FF;
    } else if (p2VertexArrayMask & (1 << P2_FEATURE_LOCAL_OBJECT_LIGHTS)) {
        p2NormalArraySource = (p2VariantSlots[P2_FEATURE_LOCAL_OBJECT_LIGHTS].index << 15) | 0x7FFF;
    }
    if (oldSource != p2NormalArraySource) {
        p2DirtyFlags |= 0x81;
    }
    p2LightsChanged = 0;
}

/* Sends the lights to the VU1 light programs. Up to four directional lights go through p2AppendLightingPacket's rows
 * and a colour record each, with the scene colour (summed with the lights' ambient) and the shininess weights;
 * the local-light program 1 through p2AppendLightingPacket alone; the fast spot-light program 3 as a cone,
 * position, ambient, diffuse and direction record per light; every other set as the general program's records,
 * unscaled colours and the materials apart with colour material on, their products without.
 * Byte-only order: the locals shared by the paths are declared in the order the registers take. */
void p2UpdateLights(void) {
    char colorIsDiffuse;
    char colorIsSpecular;
    unsigned int *tag;
    p2Light *light;
    p2Material *material;
    char colorIsAmbient;
    int colorMaterial;
    unsigned int *cursor;
    int eyeLocalLight;
    unsigned int flags;

    flags = p2ProgramFlags[p2CurrentProgram];
    eyeLocalLight = (flags >> 20) & 1;
    colorMaterial = (flags >> 12) & 1;
    material = p2Materials[0];
    if (!p2LightingEnabled || ((flags >> 22) & 1)) {
        return;
    }
    cursor = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2LightsNeedTransform = p2LightState.useInfiniteProgram || (p2LightState.useLocalProgram[1] && !eyeLocalLight);
    if (p2LightState.useInfiniteProgram != 0) {
        int i;
        float *diffuse;
        int fullBits;
        int halfBits;
        int unlitBits;
        float color[4];
        int colorIsEmission;

        colorIsAmbient = p2LightingMode == 1 || p2LightingMode == 5;
        colorIsDiffuse = p2LightingMode == 4 || p2LightingMode == 5;
        colorIsEmission = p2LightingMode == 2;
        colorIsSpecular = p2LightingMode == 3 && p2LightState.specular;
        tag = cursor;
        *p2NextTag(cursor) = p2LightsTag;
        if (colorMaterial && (colorIsAmbient || colorIsEmission)) {
            if (colorIsAmbient) {
                *(__int128 *)color = *(__int128 *)p2LightingColor;
            } else {
                float *result = color;
                float *lightingColor = p2LightingColor;
                int scaleBits = 0x437F0000;
                asm volatile {
                    ctc2 scaleBits, vi21
                    lqc2 vf1, 0(material)
                    lqc2 vf2, 0(lightingColor)
                    vmuli.xyz vf3, vf1, I
                    vmul.xyz vf4, vf3, vf2
                    sqc2 vf4, 0(result)
                }
            }
        } else {
            float *result = color;
            float *emission = material->emission;
            float *lightingColor = p2LightingColor;
            float scale = 255.0f;
            int scaleBits;
            asm volatile {
                lqc2 vf1, 0(emission)
                lqc2 vf2, 0(material)
                lqc2 vf3, 0(lightingColor)
                mfc1 scaleBits, scale
                ctc2 scaleBits, vi21
                vmulaw.xyz ACC, vf1, vf0w
                vmadd.xyz vf5, vf2, vf3
                vmuli.xyz vf6, vf5, I
                sqc2 vf6, 0(result)
            }
        }
        for (i = 0; i < p2DirectionalLightCount; i++) {
            light = p2Lights[p2DirectionalLights[i]];
            if (light != 0 && light->active != 0) {
                if (colorMaterial && colorIsAmbient) {
                    float *sum = color;
                    float *lightAmbient = light->ambient;
                    asm volatile {
                        lqc2 vf1, 0(sum)
                        lqc2 vf2, 0(lightAmbient)
                        vadd.xyz vf1, vf1, vf2
                        sqc2 vf1, 0(sum)
                    }
                } else {
                    float *sum = color;
                    float *lightAmbient = light->ambient;
                    float full = 255.0f;
                    int fullBits;
                    asm volatile {
                        lqc2 vf1, 0(sum)
                        lqc2 vf2, 0(material)
                        lqc2 vf3, 0(lightAmbient)
                        mfc1 fullBits, full
                        ctc2 fullBits, vi21
                        vmulaw.xyz ACC, vf1, vf0w
                        vmuli.xyz vf4, vf2, I
                        vmadd.xyz vf1, vf3, vf4
                        sqc2 vf1, 0(sum)
                    }
                }
            }
        }
        cursor = p2AppendLightingPacket(cursor);
        p2LightsUnpackVec4.num = 4;
        p2LightsUnpackVec4.immediate = p2VuBuffers.lighting + 6;
        *(p2VifCode *)cursor++ = p2LightsNop;
        *(p2VifCode *)cursor++ = p2LightsNop;
        *(p2VifCode *)cursor++ = p2LightsNop;
        *(p2VifCode *)cursor++ = p2LightsUnpackVec4;
        for (i = 0; i < 4; i++) {
            light = p2Lights[p2DirectionalLights[i]];
            diffuse = material->diffuse;
            if (light != 0 && i < p2DirectionalLightCount) {
                if (colorMaterial && colorIsDiffuse) {
                    *(__int128 *)cursor = *(__int128 *)light->diffuse;
                    cursor += 4;
                } else {
                    float *lightDiffuse = light->diffuse;
                    float half = 128.0f;
                    float full = 255.0f;
                    asm volatile {
                        mfc1 fullBits, full
                        ctc2 fullBits, vi21
                        lqc2 vf1, 0(diffuse)
                        lqc2 vf2, 0(lightDiffuse)
                        vmuli.xyz vf3, vf1, I
                        mfc1 halfBits, half
                        ctc2 halfBits, vi21
                        vmul.xyz vf4, vf3, vf2
                        vmuli.w vf4, vf1, I
                        sqc2 vf4, 0(cursor)
                    }
                    cursor += 4;
                }
            } else {
                float half = 128.0f;
                asm volatile {
                    lqc2 vf1, 0(diffuse)
                    mfc1 unlitBits, half
                    ctc2 unlitBits, vi21
                    vmulx.xyz vf2, vf0, vf0x
                    vmuli.w vf2, vf1, I
                    sqc2 vf2, 0(cursor)
                }
                cursor += 4;
            }
        }
        if (p2LightState.specular != 0) {
            p2LightsUnpackVec3.num = 6;
            p2LightsUnpackVec3.immediate = p2VuBuffers.lighting + 10;
            *(p2VifCode *)cursor++ = p2LightsUnpackVec3;
            for (i = 0; i < 4; i++) {
                light = p2Lights[p2DirectionalLights[i]];
                if (light != 0 && i < p2DirectionalLightCount) {
                    if (colorMaterial && colorIsSpecular) {
                        *(float *)cursor++ = light->specular[0];
                        *(float *)cursor++ = light->specular[1];
                        *(float *)cursor++ = light->specular[2];
                    } else {
                        *(float *)cursor++ = 255.0f * (material->specular[0] * light->specular[0]);
                        *(float *)cursor++ = 255.0f * (material->specular[1] * light->specular[1]);
                        *(float *)cursor++ = 255.0f * (material->specular[2] * light->specular[2]);
                    }
                } else {
                    *(float *)cursor++ = 0.0f;
                    *(float *)cursor++ = 0.0f;
                    *(float *)cursor++ = 0.0f;
                }
            }
        } else {
            p2LightsUnpackVec3.num = 2;
            p2LightsUnpackVec3.immediate = p2VuBuffers.lighting + 14;
            *(p2VifCode *)cursor++ = p2LightsUnpackVec3;
        }
        *(float *)cursor++ = 255.0f < color[0] ? 255.0f : color[0];
        *(float *)cursor++ = 255.0f < color[1] ? 255.0f : color[1];
        *(float *)cursor++ = 255.0f < color[2] ? 255.0f : color[2];
        if (colorMaterial && colorIsAmbient) {
            *(float *)cursor++ = 255.0f * material->emission[0];
            *(float *)cursor++ = 255.0f * material->emission[1];
            *(float *)cursor++ = 255.0f * material->emission[2];
        } else {
            *(float *)cursor++ = 0.0f;
            *(float *)cursor++ = 0.0f;
            *(float *)cursor++ = 0.0f;
        }
        if (p2LightState.specular != 0) {
            /* the shininess blended between the four exponents 2, 4, 8 and 16 */
            float shininess = material->shininess;
            float weight2 = 0.0f;
            float weight4 = weight2;
            float weight8 = weight2;
            float weight16 = weight2;
            if (shininess <= 2.0f) {
                weight2 = 1.0f;
            } else if (shininess <= 4.0f) {
                weight2 = (4.0f - shininess) / 2.0f;
                weight4 = (shininess - 2.0) / 2.0;
            } else if (shininess <= 8.0f) {
                weight4 = (8.0f - shininess) / 4.0f;
                weight8 = (shininess - 4.0) / 4.0;
            } else if (shininess <= 16.0f) {
                weight8 = (16.0f - shininess) / 8.0f;
                weight16 = (shininess - 8.0) / 8.0;
            } else {
                weight16 = 1.0f;
            }
            p2LightsUnpackVec4.num = 1;
            p2LightsUnpackVec4.immediate = p2VuBuffers.lighting + 16;
            *(p2VifCode *)cursor++ = p2LightsUnpackVec4;
            *(float *)cursor++ = weight2;
            *(float *)cursor++ = weight4;
            *(float *)cursor++ = weight8;
            *(float *)cursor++ = weight16;
        }
        while ((unsigned int)cursor & 0xF) {
            *(p2VifCode *)cursor++ = p2LightsNop;
        }
        *(unsigned short *)tag = ((int)cursor - (int)tag) / 16 - 1;
        p2EndVif1Write(cursor);
    } else if (p2LightState.useLocalProgram[1] != 0) {
        p2AppendLightingPacket(0);
    } else if (p2LightState.useLocalProgram[3] != 0) {
        int i;
        float *out;

        colorIsAmbient = p2LightingMode == 1 || p2LightingMode == 5;
        p2LightsTag.qwc = p2LightState.localLightCount * 5 + 5;
        p2LightsUnpackVec4.num = p2LightState.localLightCount * 5 + 4;
        if (p2LightState.useLocalProgram[4] != 0) {
            p2LightsTag.qwc += 7;
            p2LightsUnpackVec4.num += 7;
            if (colorMaterial && colorIsAmbient) {
                p2LightsTag.qwc += 1;
                p2LightsUnpackVec4.num += 1;
            }
        }
        *p2NextTag(cursor) = p2LightsTag;
        p2LightsUnpackVec4.immediate = p2VuBuffers.lighting;
        *(p2VifCode *)cursor++ = p2LightsFlush;
        *(p2VifCode *)cursor++ = p2LightsMark;
        *(p2VifCode *)cursor++ = p2LightsNop;
        *(p2VifCode *)cursor++ = p2LightsUnpackVec4;
        out = (float *)cursor;
        *(__int128 *)out = *(__int128 *)material->emission;
        ((int *)out)[3] = p2LightState.localLightCount;
        if (p2LightState.useLocalProgram[4] != 0 && (!colorMaterial || !colorIsAmbient)) {
            for (i = 0; i < p2DirectionalLightCount; i++) {
                light = p2Lights[p2DirectionalLights[i]];
                if (light != 0) {
                    float *record = out;
                    float *ambient = light->ambient;
                    asm volatile {
                        lqc2 vf1, 0(record)
                        lqc2 vf2, 0(material)
                        lqc2 vf3, 0(ambient)
                        vmulaw.xyz ACC, vf1, vf0w
                        vmadd.xyz vf1, vf3, vf2
                        sqc2 vf1, 0(record)
                    }
                }
            }
        }
        out += 4;
        *(__int128 *)out = *(__int128 *)material->ambient;
        out += 4;
        *(__int128 *)out = *(__int128 *)material->diffuse;
        out += 4;
        *(__int128 *)out = *(__int128 *)p2LightingColor;
        out += 4;
        for (i = 0; i < p2LightState.localLightCount; i++) {
            light = p2Lights[p2LocalLights[i]];
            if (light != 0) {
                float falloff = 0.01f;
                float range = 0.001f;
                float edge = light->falloff;
                float cosine = cosf(3.141592653589793 * light->cutoffAngle / 180);
                float scale;
                float spread;
                float *direction;
                float *record;

                falloff = edge < falloff ? falloff : edge;
                spread = cosine * (1.0f + 1.0f / falloff);
                if (!(spread <= 1.0f)) {
                    spread = 1.0f;
                }
                spread = spread - cosine;
                range = spread < range ? range : spread;
                scale = 1.0f / range;
                if (scale < 0.0f) {
                    scale = 0.0f;
                }
                *out = -cosine * scale;
                out++;
                *out = scale;
                out++;
                *out = light->cutoffAngle == 180.0f ? 1.0f : 0.0f;
                out++;
                *out = 0.0f;
                out++;
                *(__int128 *)out = *(__int128 *)light->eyePosition;
                out += 4;
                *(__int128 *)out = *(__int128 *)light->ambient;
                out += 4;
                *(__int128 *)out = *(__int128 *)light->diffuse;
                out += 4;
                direction = light->direction;
                record = out;
                asm volatile {
                    lqc2 vf1, 0(direction)
                    vsubw.xyz vf2, vf0, vf0w
                    vmulx.w vf3, vf0, vf0x
                    vmul.xyz vf3, vf2, vf1
                    sqc2 vf3, 0(record)
                }
                out += 4;
            }
        }
        if (p2LightState.useLocalProgram[4] != 0) {
            p2WriteDirectionalLightColors(&out, colorIsAmbient);
        }
        p2EndVif1Write((unsigned int *)out);
    } else if (colorMaterial && p2LightState.localLightCount != 0) {
        p2DmaTag *header;
        int lightSize;
        int count;
        int i;

        header = p2NextTag(cursor);
        lightSize = p2ActiveLightCount * 3;
        p2LightsUnpackVec4.immediate = p2VuBuffers.lighting;
        p2LightsUnpackVec4.num = lightSize * 2 + 6;
        p2LightsTag.qwc = p2LightsUnpackVec4.num + 1;
        *header = p2LightsTag;
        *(p2VifCode *)cursor++ = p2LightsFlush;
        *(p2VifCode *)cursor++ = p2LightsMark;
        *(p2VifCode *)cursor++ = p2LightsNop;
        *(p2VifCode *)cursor++ = p2LightsUnpackVec4;
        *(int *)cursor++ = p2ActiveLightCount;
        *(int *)cursor++ = p2ActiveLightCount;
        *(int *)cursor++ = p2ActiveLightCount;
        *(int *)cursor++ = p2ActiveLightCount;
        *(float *)cursor++ = p2LightingColor[0];
        *(float *)cursor++ = p2LightingColor[1];
        *(float *)cursor++ = p2LightingColor[2];
        *(float *)cursor++ = 0.0f;
        *(float *)cursor++ = 255.0f * material->ambient[0];
        *(float *)cursor++ = 255.0f * material->ambient[1];
        *(float *)cursor++ = 255.0f * material->ambient[2];
        *(float *)cursor++ = 0.0f;
        *(float *)cursor++ = 255.0f * material->diffuse[0];
        *(float *)cursor++ = 255.0f * material->diffuse[1];
        *(float *)cursor++ = 255.0f * material->diffuse[2];
        *(float *)cursor++ = 128.0f * material->diffuse[3];
        if (p2LightState.specular != 0) {
            *(float *)cursor++ = 255.0f * material->specular[0];
            *(float *)cursor++ = 255.0f * material->specular[1];
            *(float *)cursor++ = 255.0f * material->specular[2];
        } else {
            *(float *)cursor++ = 0.0f;
            *(float *)cursor++ = 0.0f;
            *(float *)cursor++ = 0.0f;
        }
        *(float *)cursor++ = material->shininess;
        *(float *)cursor++ = 255.0f * material->emission[0];
        *(float *)cursor++ = 255.0f * material->emission[1];
        *(float *)cursor++ = 255.0f * material->emission[2];
        *(float *)cursor++ = 0.0f;
        for (i = 0, count = 0; i < P2_LIGHT_SLOTS && count < p2ActiveLightCount; i++) {
            light = p2Lights[i];
            if (light != 0 && light->active != 0) {
                count++;
                if (light->type != 0) {
                    *(float *)cursor++ = light->eyePosition[0];
                    *(float *)cursor++ = light->eyePosition[1];
                    *(float *)cursor++ = light->eyePosition[2];
                    *(float *)cursor++ = 1.0f;
                } else {
                    *(float *)cursor++ = light->direction[0];
                    *(float *)cursor++ = light->direction[1];
                    *(float *)cursor++ = light->direction[2];
                    *(float *)cursor++ = 0.0f;
                }
                *(float *)cursor++ = light->ambient[0];
                *(float *)cursor++ = light->ambient[1];
                *(float *)cursor++ = light->ambient[2];
                *(float *)cursor++ = 0.0f;
                *(float *)cursor++ = light->localDirection[0];
                *(float *)cursor++ = light->localDirection[1];
                *(float *)cursor++ = light->localDirection[2];
                if (light->flags & 4) {
                    *(float *)cursor++ = cosf(3.141592653589793 * light->cutoffAngle / 180);
                } else {
                    *(float *)cursor++ = 180.0f;
                }
                *(float *)cursor++ = light->attenuation[0];
                *(float *)cursor++ = light->attenuation[1];
                *(float *)cursor++ = light->attenuation[2];
                *(float *)cursor++ = ceilf(light->falloff);
                *(float *)cursor++ = light->diffuse[0];
                *(float *)cursor++ = light->diffuse[1];
                *(float *)cursor++ = light->diffuse[2];
                *(float *)cursor++ = light->diffuse[3];
                *(float *)cursor++ = light->specular[0];
                *(float *)cursor++ = light->specular[1];
                *(float *)cursor++ = light->specular[2];
                *(float *)cursor++ = 0.0f;
            }
        }
        p2EndVif1Write(cursor);
    } else {
        int size = 2;
        int recordSize = 1;
        p2DmaTag *header;
        p2VifCode *flush;
        p2VifCode *mark;
        p2VifCode *nop;
        p2VifCode *unpack;
        int lightSize;
        int count;
        int i;

        if (p2LightState.spotCone != 0 || p2LightState.attenuation != 0) {
            recordSize++;
        }
        recordSize++;
        if (p2LightState.specular != 0) {
            recordSize += 3;
        }
        if (p2LightState.spotCone != 0) {
            recordSize += 2;
        }
        if (p2LightState.attenuation != 0) {
            recordSize += 1;
        }
        header = p2NextTag(cursor);
        flush = (p2VifCode *)cursor++;
        mark = (p2VifCode *)cursor++;
        nop = (p2VifCode *)cursor++;
        unpack = (p2VifCode *)cursor++;
        lightSize = p2ActiveLightCount * recordSize;
        p2LightsUnpackVec4.immediate = p2VuBuffers.lighting;
        p2LightsUnpackVec4.num = size + lightSize;
        p2LightsTag.qwc = p2LightsUnpackVec4.num + 1;
        *header = p2LightsTag;
        *flush = p2LightsFlush;
        *mark = p2LightsMark;
        *nop = p2LightsNop;
        *unpack = p2LightsUnpackVec4;
        *(int *)cursor++ = p2ActiveLightCount;
        *(int *)cursor++ = p2ActiveLightCount;
        *(int *)cursor++ = p2ActiveLightCount;
        *(int *)cursor++ = p2ActiveLightCount;
        ((float *)cursor)[0] = material->emission[0] + material->ambient[0] * p2LightingColor[0];
        ((float *)cursor)[1] = material->emission[1] + material->ambient[1] * p2LightingColor[1];
        ((float *)cursor)[2] = material->emission[2] + material->ambient[2] * p2LightingColor[2];
        if (p2LightState.attenuation == 0 && p2LightState.spotCone == 0) {
            for (i = 0, count = 0; i < P2_LIGHT_SLOTS && count < p2ActiveLightCount; i++) {
                light = p2Lights[i];
                if (light != 0) {
                    count++;
                    ((float *)cursor)[0] += material->ambient[0] * light->ambient[0];
                    ((float *)cursor)[1] += material->ambient[1] * light->ambient[1];
                    ((float *)cursor)[2] += material->ambient[2] * light->ambient[2];
                }
            }
        }
        ((float *)cursor)[0] = ((float *)cursor)[0] < 1.0f ? ((float *)cursor)[0] : 1.0f;
        ((float *)cursor)[1] = ((float *)cursor)[1] < 1.0f ? ((float *)cursor)[1] : 1.0f;
        ((float *)cursor)[2] = ((float *)cursor)[2] < 1.0f ? ((float *)cursor)[2] : 1.0f;
        ((float *)cursor)[3] = material->diffuse[3];
        cursor += 4;
        for (i = 0, count = 0; i < P2_LIGHT_SLOTS && count < p2ActiveLightCount; i++) {
            light = p2Lights[i];
            if (light != 0) {
                count++;
                if (light->type != 0) {
                    *(float *)cursor++ = light->eyePosition[0];
                    *(float *)cursor++ = light->eyePosition[1];
                    *(float *)cursor++ = light->eyePosition[2];
                    *(float *)cursor++ = 1.0f;
                } else {
                    *(float *)cursor++ = light->direction[0];
                    *(float *)cursor++ = light->direction[1];
                    *(float *)cursor++ = light->direction[2];
                    *(float *)cursor++ = 0.0f;
                }
                if (p2LightState.attenuation != 0 || p2LightState.spotCone != 0) {
                    *(float *)cursor++ = material->ambient[0] * light->ambient[0];
                    *(float *)cursor++ = material->ambient[1] * light->ambient[1];
                    *(float *)cursor++ = material->ambient[2] * light->ambient[2];
                    *(float *)cursor++ = 0.0f;
                }
                if (p2LightState.attenuation != 0) {
                    *(float *)cursor++ = light->attenuation[0];
                    *(float *)cursor++ = light->attenuation[1];
                    *(float *)cursor++ = light->attenuation[2];
                    *(float *)cursor++ = 1.0f;
                }
                if (p2LightState.spotCone != 0) {
                    *(float *)cursor++ = light->direction[0];
                    *(float *)cursor++ = light->direction[1];
                    *(float *)cursor++ = light->direction[2];
                    if (light->flags & 4) {
                        *(float *)cursor++ = cosf(3.141592653589793 * light->cutoffAngle / 180);
                        *(float *)cursor++ = light->falloff;
                        *(float *)cursor++ = light->falloff;
                        *(float *)cursor++ = light->falloff;
                        *(float *)cursor++ = 0.0f;
                    } else {
                        *(float *)cursor++ = 180.0f;
                        *(float *)cursor++ = 0.0f;
                        *(float *)cursor++ = 0.0f;
                        *(float *)cursor++ = 0.0f;
                        *(float *)cursor++ = 0.0f;
                    }
                }
                *(float *)cursor++ = material->diffuse[0] * light->diffuse[0];
                *(float *)cursor++ = material->diffuse[1] * light->diffuse[1];
                *(float *)cursor++ = material->diffuse[2] * light->diffuse[2];
                *(float *)cursor++ = material->diffuse[3];
                if (p2LightState.specular != 0) {
                    if (p2MaterialSpecularState != 0) {
                        *(float *)cursor++ = material->specular[0] * light->specular[0];
                        *(float *)cursor++ = material->specular[1] * light->specular[1];
                        *(float *)cursor++ = material->specular[2] * light->specular[2];
                    } else {
                        *(float *)cursor++ = 0.0f;
                        *(float *)cursor++ = 0.0f;
                        *(float *)cursor++ = 0.0f;
                    }
                    *(float *)cursor++ = 0.0f;
                    *(float *)cursor++ = material->shininess;
                    *(float *)cursor++ = material->shininess;
                    *(float *)cursor++ = material->shininess;
                    *(float *)cursor++ = material->shininess;
                    if (light->type == 0) {
                        *(float *)cursor++ = light->direction[0];
                        *(float *)cursor++ = light->direction[1];
                        *(float *)cursor++ = light->direction[2];
                        *(float *)cursor++ = 0.0f;
                    } else {
                        *(float *)cursor++ = 0.0f;
                        *(float *)cursor++ = 0.0f;
                        *(float *)cursor++ = 0.0f;
                        *(float *)cursor++ = 0.0f;
                    }
                }
            }
        }
        p2EndVif1Write(cursor);
    }
}

int p2LightingBlockQuadwords(void) {
    unsigned int flags;
    int colorMaterial;
    int unlit;
    unsigned char linearAttenuation;
    unsigned char mode51;
    int size;
    int perLight;

    flags = p2ProgramFlags[p2CurrentProgram];
    unlit = (flags >> 22) & 1;
    colorMaterial = (flags >> 12) & 1;
    if ((p2VertexFormat & P2_FORMAT_RECORDING) || unlit) {
        size = 78;
    } else if (p2LightState.useInfiniteProgram != 0) {
        size = 17;
    } else if (p2LightState.useLocalProgram[1] != 0) {
        linearAttenuation = p2AllLinearAttenuation();
        /* matching construct: the unused perLight numbers the flag before the light count. Without it the function is 4 bytes
         * shorter, or, with the flag an int, loads the light count to the flag's register */
        perLight = linearAttenuation ? 2 : 4;
        size = 4;
        size += p2LightState.localLightCount * (linearAttenuation ? 2 : 4);
        if (p2LightState.useLocalProgram[2] != 0) {
            mode51 = p2IsMode51();
            size += 7;
            if (colorMaterial && mode51) {
                size += 1;
            }
        }
    } else if (p2LightState.useLocalProgram[3] != 0) {
        size = 4;
        size += p2LightState.localLightCount * 5;
        if (p2LightState.useLocalProgram[4] != 0) {
            mode51 = p2IsMode51();
            size += 7;
            if (colorMaterial && mode51) {
                size += 1;
            }
        }
    } else if (colorMaterial && p2LightState.localLightCount != 0) {
        size = p2ActiveLightCount * 6 + 6;
    } else {
        perLight = 1;
        if (p2LightState.spotCone != 0 || p2LightState.attenuation != 0) {
            perLight++;
        }
        perLight++;
        if (p2LightState.specular != 0) {
            perLight += 3;
        }
        if (p2LightState.spotCone != 0) {
            perLight += 2;
        }
        if (p2LightState.attenuation != 0) {
            perLight += 1;
        }
        size = p2ActiveLightCount * perLight + 2;
    }
    return size;
}

void p2SetLightingMode(int mode) {
    p2LightingMode = mode;
    p2LightsChanged = 1;
    p2StatLightingModeSets += 1;
    p2DirtyFlags |= P2_DIRTY_LIGHTS | 0x01;
}

unsigned int *p2AppendLightingPacket(unsigned int *cursor) {
    unsigned char newPacket;
    int refresh;
    unsigned int *tag;
    int colorMaterial;
    int mode51;
    int linearAttenuation;
    int words;

    if (p2LightingEnabled != 0) {
        refresh = cursor == (unsigned int *)-1;
        newPacket = cursor == 0 || refresh;
        tag = 0;
        colorMaterial = (p2ProgramFlags[p2CurrentProgram] >> 12) & 1;
        mode51 = p2IsMode51();
        linearAttenuation = p2AllLinearAttenuation();
        if ((refresh && (p2DirtyFlags & P2_DIRTY_LIGHTS)) ||
            (p2LightState.useInfiniteProgram == 0 && p2LightState.useLocalProgram[1] == 0)) {
            return 0;
        }
        if (newPacket) {
            cursor = (unsigned int *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
            tag = cursor;
            cursor += 4;
        }
        if (p2LightState.useLocalProgram[1] != 0) {
            p2LightingTag.qwc = p2LightState.localLightCount * (linearAttenuation ? 2 : 4) + 5;
            p2LightingUnpack.num = p2LightState.localLightCount * (linearAttenuation ? 2 : 4) + 4;
            words = p2LightingUnpack.num * 4;
            if (p2LightState.useLocalProgram[2] != 0) {
                p2LightingTag.qwc += 7;
                p2LightingUnpack.num += 7;
                words += 28;
                if (colorMaterial && mode51) {
                    words += 4;
                    p2LightingTag.qwc += 1;
                    p2LightingUnpack.num += 1;
                }
            }
            p2LightingUnpack.immediate = p2VuBuffers.lighting;
            *(p2VifCode *)cursor++ = p2LightingFlush;
            *(p2VifCode *)cursor++ = p2LightingMark;
            *(p2VifCode *)cursor++ = p2LightingNop;
            *(p2VifCode *)cursor++ = p2LightingUnpack;
            p2WriteLights(cursor, linearAttenuation);
            cursor += words;
        } else {
            if (p2LightState.specular != 0) {
                p2LightingUnpack.num = 6;
                p2LightingTag.qwc = 7;
                words = 24;
            } else {
                p2LightingUnpack.num = 3;
                p2LightingTag.qwc = 4;
                words = 12;
            }
            p2LightingUnpack.immediate = p2VuBuffers.lighting;
            *(p2VifCode *)cursor++ = p2LightingFlush;
            *(p2VifCode *)cursor++ = p2LightingNop;
            *(p2VifCode *)cursor++ = p2LightingMark;
            *(p2VifCode *)cursor++ = p2LightingUnpack;
            p2WriteDirectionalLights((float (*)[4])cursor);
            cursor += words;
        }
        if (newPacket) {
            *(p2DmaTag *)tag = p2LightingTag;
            p2EndVif1Write(cursor);
        }
    }
    return cursor;
}

/* Writes the first four directional lights' directions as three rows (x, y, z of each light),
 * and with specular lighting three more rows of their half vectors toward a viewer on +z. */
void p2WriteDirectionalLights(float rows[][4]) {
    int cpuLightLoading;
    float *m;
    float zero;
    float *column;
    int i;
    p2Light *light;

    cpuLightLoading = (p2ProgramFlags[p2CurrentProgram] >> 21) & 1;
    zero = 0.0f;
    m = p2LightMatrix;
    if (p2LightsNeedTransform != 0 && cpuLightLoading == 0) {
        p2LightCalcPending = 1;
    }
    for (i = 0; i < 4; i++) {
        light = p2Lights[p2DirectionalLights[i]];
        column = &rows[0][i];
        if (light != 0 && i < p2DirectionalLightCount) {
            if (p2LightsNeedTransform != 0 && cpuLightLoading != 0) {
                float x = light->direction[0], y = light->direction[1], z = light->direction[2];
                float tx = x * m[0] + y * m[1] + z * m[2];
                float ty = x * m[4] + y * m[5] + z * m[6];
                float tz = x * m[8] + y * m[9] + z * m[10];
                float scale = 1.0f / sqrtf(tx * tx + ty * ty + tz * tz);
                column[0] = tx * scale;
                column[4] = ty * scale;
                column[8] = tz * scale;
                if (p2LightState.specular != 0) {
                    float hx, hy, hz, length2, halfScale;
                    z = z + 1.0f;
                    hx = x * m[0] + y * m[1] + z * m[2];
                    hy = x * m[4] + y * m[5] + z * m[6];
                    hz = x * m[8] + y * m[9] + z * m[10];
                    length2 = hx * hx + hy * hy + hz * hz;
                    if (length2 != zero) halfScale = 1.0f / sqrtf(length2); else halfScale = zero;
                    column[12] = hx * halfScale;
                    column[16] = hy * halfScale;
                    column[20] = hz * halfScale;
                }
            } else {
                column[0] = light->direction[0];
                column[4] = light->direction[1];
                column[8] = light->direction[2];
                if (p2LightState.specular != 0) {
                    column[12] = light->direction[0];
                    column[16] = light->direction[1];
                    column[20] = 1.0f + light->direction[2];
                }
            }
        } else {
            column[0] = 0.0f;
            column[4] = 0.0f;
            column[8] = 0.0f;
            if (p2LightState.specular != 0) {
                column[12] = 0.0f;
                column[16] = 0.0f;
                column[20] = 0.0f;
            }
        }
    }
}

/* Writes the lit path's constant block for the VU1 light programs and returns the advanced cursor: the
 * material's emission (plus each directional light's ambient times the material ambient when the
 * infinite-light program lights the draw) with the local-light count, the material ambient and diffuse,
 * the scene colour, then per local light its attenuation and the shininess, its eye position, its
 * ambient and its diffuse colour. With linear attenuation only, a light's record is the eye position
 * and the diffuse colour with the linear term in w.
 * Byte-only order: the locals are declared light first and i last, the order the saved registers take
 * (s4 light, s3 material, s2 and s1 the two flags, s0 i). */
float *p2WriteLights(unsigned int *packet, int linearAttenuation) {
    p2Light *light;
    p2Material *material;
    int cpuLightLoading;
    int eyeLocalLight;
    int colorMaterial;
    unsigned char mode51;
    float *cursor;
    float inverse[16];
    int i;

    material = p2Materials[0];
    cpuLightLoading = (p2ProgramFlags[p2CurrentProgram] >> 21) & 1;
    eyeLocalLight = (p2ProgramFlags[p2CurrentProgram] >> 20) & 1;
    colorMaterial = (p2ProgramFlags[p2CurrentProgram] >> 12) & 1;
    mode51 = p2IsMode51();
    cursor = (float *)packet;

    *(__int128 *)cursor = *(__int128 *)material->emission;
    ((int *)cursor)[3] = p2LightState.localLightCount;
    if (p2LightState.useLocalProgram[2] && (!colorMaterial || !mode51)) {
        for (i = 0; i < p2DirectionalLightCount; i++) {
            light = p2Lights[p2DirectionalLights[i]];
            if (light != 0) {
                /* the cursor is address-taken (p2WriteDirectionalLightColors advances it), so the block reads a copy */
                float *record = cursor;
                float *ambient = light->ambient;
                /* volatile: retail reloads the cursor and p2DirectionalLightCount every pass and keeps
                 * i and light in their saved registers, as only a volatile block gives */
                asm volatile {
                    lqc2 vf1, 0(record)
                    lqc2 vf2, 0(material)
                    lqc2 vf3, 0(ambient)
                    vmulaw.xyz ACC, vf1, vf0w
                    vmadd.xyz vf1, vf3, vf2
                    sqc2 vf1, 0(record)
                }
            }
        }
    }
    cursor += 4;
    *(__int128 *)cursor = *(__int128 *)material->ambient;
    cursor += 4;
    *(__int128 *)cursor = *(__int128 *)material->diffuse;
    cursor += 4;
    *(__int128 *)cursor = *(__int128 *)p2LightingColor;
    cursor += 4;
    if (!eyeLocalLight && p2LightState.localLightCount != 0) {
        if (cpuLightLoading) {
            p2InvertMatrix(p2LightMatrix, inverse);
        } else {
            p2LightCalcPending = 1;
        }
    }
    for (i = 0; i < p2LightState.localLightCount; i++) {
        light = p2Lights[p2LocalLights[i]];
        if (light != 0) {
            if (!linearAttenuation) {
                *(__int128 *)cursor = *(__int128 *)light->attenuation;
                cursor[3] = material->shininess;
                cursor += 4;
            }
            if (!eyeLocalLight && cpuLightLoading) {
                /* a homogeneous point: the light's eye position with w 1 */
                float position[4] = { light->eyePosition[0], light->eyePosition[1], light->eyePosition[2], 1.0f };
                float eye[4];
                /* array operands cannot be asm registers; byte-only order: result declared first */
                float *result;
                float *vector;
                float *rows;
                p2LockVu0("p2lighting");
                vector = position;
                rows = inverse;
                result = eye;
                asm volatile {
                    lqc2 vf3, 0(vector)
                    lqc2 vf4, 0(rows)
                    lqc2 vf5, 16(rows)
                    lqc2 vf6, 32(rows)
                    lqc2 vf7, 48(rows)
                    vmulax.xyzw ACC, vf4, vf3x
                    vmadday.xyzw ACC, vf5, vf3y
                    vmaddaz.xyzw ACC, vf6, vf3z
                    vmaddw.xyzw vf3, vf7, vf3w
                    vdiv Q, vf0w, vf3w
                    vwaitq
                    vmulq.xyz vf3, vf3, Q
                    sqc2 vf3, 0(result)
                }
                p2UnlockVu0();
                *cursor++ = eye[0];
                *cursor++ = eye[1];
                *cursor++ = eye[2];
                *cursor++ = 1.0f;
            } else {
                *(__int128 *)cursor = *(__int128 *)light->eyePosition;
                cursor += 4;
            }
            if (!linearAttenuation) {
                *(__int128 *)cursor = *(__int128 *)light->ambient;
                cursor += 4;
            }
            *(__int128 *)cursor = *(__int128 *)light->diffuse;
            cursor[3] = linearAttenuation ? light->attenuation[1] : light->diffuse[3];
            cursor += 4;
        }
    }
    if (p2LightState.useLocalProgram[2]) {
        p2WriteDirectionalLightColors(&cursor, (char)mode51);
    }
    return cursor;
}

/* Writes the directional lights' rows at the cursor and one colour record per directional slot: the light's
 * diffuse scaled by the material's, or the light's own when the vertex colour is the diffuse. When the vertex
 * colour is the ambient, the lights' summed ambient goes between them. */
void p2WriteDirectionalLightColors(float **cursor, char colorIsAmbient) {
    int i;
    int colorMaterial = (p2ProgramFlags[p2CurrentProgram] >> 12) & 1;
    unsigned char colorIsDiffuse = p2IsMode45();
    p2Material *material = p2Materials[0];
    float *ambient;

    p2WriteDirectionalLights((float (*)[4])*cursor);
    *cursor += 12;
    ambient = *cursor;
    if (colorMaterial && colorIsAmbient) {
        asm volatile {
            vmulx.xyzw vf1, vf0, vf0x
            sqc2 vf1, 0(ambient)
        }
        *cursor += 4;
    }
    for (i = 0; i < 4; i++) {
        p2Light *light = p2Lights[p2DirectionalLights[i]];
        float *materialDiffuse = material->diffuse;
        if (light != 0 && i < p2DirectionalLightCount) {
            if (colorMaterial && colorIsDiffuse) {
                *(*(__int128 **)cursor)++ = *(__int128 *)light->diffuse;
            } else {
                float *record = *cursor;
                float *diffuse = light->diffuse;
                float full = 255.0f;
                float half = 128.0f;
                int fullBits;
                int halfBits;
                asm volatile {
                    mfc1 fullBits, full
                    ctc2 fullBits, vi21
                    lqc2 vf1, 0(materialDiffuse)
                    lqc2 vf2, 0(diffuse)
                    vmuli.xyz vf3, vf1, I
                    mfc1 halfBits, half
                    ctc2 halfBits, vi21
                    vmul.xyz vf4, vf3, vf2
                    vmuli.w vf4, vf1, I
                    sqc2 vf4, 0(record)
                }
                *cursor += 4;
            }
            if (colorMaterial && colorIsAmbient) {
                float *lightAmbient = light->ambient;
                asm volatile {
                    lqc2 vf1, 0(ambient)
                    lqc2 vf2, 0(lightAmbient)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(ambient)
                }
            }
        } else {
            float *record = *cursor;
            float half = 128.0f;
            int halfBits;
            asm volatile {
                lqc2 vf1, 0(materialDiffuse)
                mfc1 halfBits, half
                ctc2 halfBits, vi21
                vmulx.xyz vf2, vf0, vf0x
                vmuli.w vf2, vf1, I
                sqc2 vf2, 0(record)
            }
            *cursor += 4;
        }
    }
}

/* Copies a 4x4 matrix: four quadwords through a2 and a3 when both are 16-byte aligned, else word by word. */
static inline void p2CopyMatrix(float *dst, const float *src) {
    int i;

    if ((((unsigned int)dst | (unsigned int)src) & 0xF) == 0) {
        __asm__("lq $6, 0(%1)\n\tlq $7, 16(%1)\n\tsq $6, 0(%0)\n\tsq $7, 16(%0)\n\tlq $6, 32(%1)\n\tlq $7, 48(%1)\n\tsq $6, 32(%0)\n\tsq $7, 48(%0)" : : "r"(dst), "r"(src) : "$6", "$7", "memory");
    } else {
        for (i = 0; i < 16; i++) {
            *dst++ = *src++;
        }
    }
}

/* Uploads one matrix of the VU1 matrix stack: a packet that unpacks it to p2MatrixAddresses[slot] (the
 * projection, slot 3, scaled by the viewport), then marks the slot changed in p2MatricesChanged and keeps
 * the copies lighting reads (slot 0 in p2LightMatrix, slot 2 in p2NormalMatrix). */
void p2SetMatrix(int slot, const float *matrix) {
    unsigned __int128 *q;
    float scale;

    q = (unsigned __int128 *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2MatrixUnpack.immediate = p2MatrixAddresses[slot];
    *(p2DmaTag *)q = p2MatrixTag;
    q++;
    ((p2VifCode *)q)[0] = p2MatrixMark;
    ((p2VifCode *)q)[1] = p2MatrixFlush;
    ((p2VifCode *)q)[2] = p2MatrixNop;
    ((p2VifCode *)q)[3] = p2MatrixUnpack;
    q++;
    p2CopyMatrix((float *)q, matrix);
    if (slot == 3) {
        scale = 1.0f / p2ViewportScale;
        ((float *)q)[0] *= scale;
        ((float *)q)[4] *= scale;
        ((float *)q)[8] *= scale;
        ((float *)q)[12] *= scale;
        ((float *)q)[1] *= scale;
        ((float *)q)[5] *= scale;
        ((float *)q)[9] *= scale;
        ((float *)q)[13] *= scale;
    }
    q += 4;
    p2EndVif1Write((unsigned int *)q);
    switch (slot) {
    case 0:
        p2MatricesChanged |= 0xF;
        p2CopyMatrix(p2LightMatrix, matrix);
        p2AppendLightingPacket((unsigned int *)-1);
        break;
    case 3:
        p2MatricesChanged |= 4;
        break;
    case 4:
        p2MatricesChanged |= 8;
        break;
    case 5:
        p2MatricesChanged |= 8;
        break;
    case 2:
        p2CopyMatrix(p2NormalMatrix, matrix);
        p2MatricesChanged &= ~3;
        break;
    }
    p2LightCalcPending = 1;
}

float p2AdjointMatrix(const float *m, float *adjoint) {
    /* matching construct: MWCC hands out the float registers in the order of the declarations; with the elements set where
     * they are declared, the loads of m11 and m13 swap */
    float m0;
    float m4;
    float m8;
    float m12;
    float m1;
    float m5;
    float m9;
    float m13;
    float m2;
    float m6;
    float m10;
    float m14;
    float m3;
    float m7;
    float m11;
    float m15;
    /* rRRcCC: the 2x2 determinant of rows RR and columns CC */
    float r13c01;
    float r12c23;
    float r12c03;
    float r13c12;
    float r13c23;
    float r13c13;
    float r23c23;
    float r12c02;
    float r23c03;
    float r13c03;
    float r23c13;
    float r12c13;
    float r13c02;
    float r23c02;
    float r12c12;
    float r12c01;
    float r23c12;
    float r23c01;
    m9 = m[9];
    m15 = m[15];
    m11 = m[11];
    m13 = m[13];
    m10 = m[10];
    m14 = m[14];
    m5 = m[5];
    m6 = m[6];
    m4 = m[4];
    m7 = m[7];
    m8 = m[8];
    m0 = m[0];
    m1 = m[1];
    m2 = m[2];
    m3 = m[3];
    m12 = m[12];
    r23c13 = m9*m15 - m13*m11;
    r23c23 = m10*m15 - m14*m11;
    r23c12 = m9*m14 - m13*m10;
    adjoint[0] = (((m5*r23c23) - (m6*r23c13)) + m7*r23c12);
    r23c03 = m8*m15 - m12*m11;
    r23c02 = m8*m14 - m12*m10;
    adjoint[4] = -(((m4*r23c23) - (m6*r23c03)) + m7*r23c02);
    r23c01 = m8*m13 - m12*m9;
    adjoint[8] = (((m4*r23c13) - (m5*r23c03)) + m7*r23c01);
    adjoint[12] = -(((m4*r23c12) - (m5*r23c02)) + m6*r23c01);
    adjoint[1] = -(((m1*r23c23) - (m2*r23c13)) + m3*r23c12);
    adjoint[5] = (((m0*r23c23) - (m2*r23c03)) + m3*r23c02);
    adjoint[9] = -(((m0*r23c13) - (m1*r23c03)) + m3*r23c01);
    adjoint[13] = (((m0*r23c12) - (m1*r23c02)) + m2*r23c01);
    r13c13 = m5*m15 - m13*m7;
    r13c23 = m6*m15 - m14*m7;
    r13c12 = m5*m14 - m13*m6;
    adjoint[2] = (((m1*r13c23) - (m2*r13c13)) + m3*r13c12);
    r13c03 = m4*m15 - m12*m7;
    r13c02 = m4*m14 - m12*m6;
    adjoint[6] = -(((m0*r13c23) - (m2*r13c03)) + m3*r13c02);
    r13c01 = m4*m13 - m12*m5;
    adjoint[10] = (((m0*r13c13) - (m1*r13c03)) + m3*r13c01);
    adjoint[14] = -(((m0*r13c12) - (m1*r13c02)) + m2*r13c01);
    r12c13 = m5*m11 - m9*m7;
    r12c23 = m6*m11 - m10*m7;
    r12c12 = m5*m10 - m9*m6;
    adjoint[3] = -(((m1*r12c23) - (m2*r12c13)) + m3*r12c12);
    r12c03 = m4*m11 - m8*m7;
    r12c02 = m4*m10 - m8*m6;
    adjoint[7] = (((m0*r12c23) - (m2*r12c03)) + m3*r12c02);
    r12c01 = m4*m9 - m8*m5;
    adjoint[11] = -(((m0*r12c13) - (m1*r12c03)) + m3*r12c01);
    adjoint[15] = (((m0*r12c12) - (m1*r12c02)) + m2*r12c01);
    return m0 * adjoint[0] - m1 * adjoint[4] + m2 * adjoint[8] - m3 * adjoint[12];
}

void p2InvertMatrix(const float *m, float *inverse) {
    float adjoint[16];
    int i;
    float scale = 1.0f / p2AdjointMatrix(m, adjoint);

    for (i = 0; i < 16; i++) {
        inverse[i] = scale * adjoint[i];
    }
}
