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
#include "dw4/maths/igMath.h"
#include <math.h>

/* The programs for local lights, by p2LightClassification.useLocalProgram; the ones with infinite lights take four
 * directional lights too. */
enum {
    P2_LOCAL_PROGRAM = 1,
    P2_LOCAL_INFINITE_PROGRAM,
    P2_SPOT_PROGRAM,
    P2_SPOT_INFINITE_PROGRAM,
    P2_LOCAL_PROGRAMS
};

/* Bits of an index into the tables of lighting variants below, beside the colour-material mode in the low three. */
enum {
    P2_VARIANT_SPECULAR = 0x8,          /* infinite lights */
    P2_VARIANT_SPOT_ALONE = 0x8,        /* spot lights */
    P2_VARIANT_WITH_INFINITE = 0x8,     /* local lights */
    P2_VARIANT_LINEAR_ATTENUATION = 0x10
};

/* The lighting block: what the VU1 light programs read from p2VuBuffers.lighting on. Its layout depends on the program;
 * the numbers are quadwords. For LIGHT_INFINITE_4 and LIGHT_INFINITE_4_SPEC: */
enum {
    P2_INFINITE_DIRECTIONS = 0,         /* the x of the four lights' directions, then the y, then the z */
    P2_INFINITE_HALF_VECTORS = 3,       /* the same for the half vectors of the highlights */
    P2_INFINITE_DIFFUSE = 6,            /* one colour a light */
    P2_INFINITE_SPECULAR = 10,          /* one colour a light */
    P2_INFINITE_AMBIENT = 14,           /* all ambient light together */
    P2_INFINITE_EMISSION = 15,          /* only where the vertex colour is the ambient colour */
    P2_INFINITE_SHININESS = 16,
    P2_INFINITE_SIZE = 17
};

/* For the programs for point and spot lights: a header, a record for each light, and with the _INFINITE_4 programs what
 * the directional lights add. */
enum {
    P2_LOCAL_HEADER = 4,                /* emission and light count, ambient, diffuse, the scene's ambient light */
    P2_LOCAL_RECORD = 4,                /* attenuation, position, ambient, diffuse */
    P2_LOCAL_LINEAR_RECORD = 2,         /* position, diffuse */
    P2_SPOT_RECORD = 5,                 /* cone, position, ambient, diffuse, axis */
    P2_DIRECTIONAL_ROWS = 3,            /* directions as in P2_INFINITE_DIRECTIONS */
    P2_DIRECTIONAL_COLOURS = 4,
    P2_DIRECTIONAL_PART = P2_DIRECTIONAL_ROWS + P2_DIRECTIONAL_COLOURS,
    P2_DIRECTIONAL_AMBIENT = 1          /* between the two, only where the vertex colour is the ambient colour */
};

/* For the general programs, which take any light: the light count, the material, and a record for each light. */
enum {
    P2_GENERAL_HEADER = 2,              /* light count; ambient light and emission together */
    P2_GENERAL_MATERIAL_HEADER = 6,     /* with a colour material: light count, the scene's light, the material's four colours */
    P2_GENERAL_MATERIAL_RECORD = 6,
    P2_GENERAL_SPECULAR = 3,            /* a record's parts that are there when a light needs them: colour, shininess, direction */
    P2_GENERAL_CONE = 2,                /* axis with the cosine of the cutoff, falloff */
    P2_GENERAL_ATTENUATION = 1,
    P2_LARGEST_LIGHTING_BLOCK = 78      /* six and nine for each of the eight lights */
};

/* What the general programs take for a light without a cone, in place of the cosine of its cutoff. */
#define P2_NO_CONE 180.0f

/* How many lights the programs take: the directional ones, and those for point lights, which is all there can be. */
#define P2_INFINITE_PROGRAM_LIGHTS 4
#define P2_LOCAL_PROGRAM_LIGHTS 8

#define P2_COLOUR_ONE_BITS 0x437F0000

/* What a VIF code or a quadword of them adds to a DMA tag's count. */
#define P2_VIF_CODES_QWC 1

/* p2AppendLightingPacket's cursor for a packet of its own that only follows a new model-view matrix. */
#define P2_LIGHTING_AFTER_MATRIX ((float *)-1)

/* p2LightingVariantKey: the variant stands behind as many ones as say which feature it belongs to, none for up to four
 * directional lights.
 * A bug of the original: 9 and 10 are too close, so local variant 2n + 1 has the same number as spot variant n. */
enum {
    P2_DIRECTIONAL_ONES = 4,            /* more than four directional lights */
    P2_LOCAL_ONES = 9,                  /* local lights in eye space */
    P2_SPOT_ONES = 10,
    P2_LOCAL_OBJECT_ONES = 15           /* local lights in object space */
};
#define P2_VARIANT_KEY(variant, ones) (((variant) << (ones)) | ((1 << (ones)) - 1))

/* p2RefreshLightState's light classification: which programs and light record fields the draw takes. */
typedef struct p2LightClassification {
    int useInfiniteProgram;             /* the four-infinite-light program lights the draw */
    int localLightCount;                /* point and spot lights */
    int spotCone;                       /* the light records carry a spot cone, */
    int specular;                       /* a specular colour, */
    int attenuation;                    /* an attenuation */
    int localAmbient;                   /* a local light has an ambient colour */
    int linearAttenuationCount;         /* the local lights that attenuate linearly only */
    char useLocalProgram[P2_LOCAL_PROGRAMS]; /* P2_*_PROGRAM; the infinite ones are set beside their plain one */
} p2LightClassification;

char p2LightingEnabled;
char p2LightsNeedTransform;
float p2NormalMatrix[16] = {
    1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f
};

/* The variant of each lighting feature: its number in p2VuProgramList, for the program named beside each row. The columns
 * are the colour-material mode: none, ambient (_MC_A), emission (_MC_E), specular (_MC_S), diffuse (_MC_D), ambient and
 * diffuse (_MC_AD), and two that do not occur; only the specular program has a column for that mode. */
int p2InfiniteLightVariants[16] = {
    0, 2, 1, 0, 3, 4, 0, 0,             /* LIGHT_INFINITE_4 */
    5, 7, 6, 10, 8, 9, 5, 5             /* LIGHT_INFINITE_4_SPEC */
};
int p2LocalObjectLightVariants[32] = {
    0, 2, 1, 0, 3, 4, 0, 0,             /* LIGHT_LOCAL_OBJ_1_NOSPEC */
    5, 7, 6, 5, 8, 9, 5, 5,             /* LIGHT_LOCAL_OBJ_N_INFINITE_4_NOSPEC */
    10, 12, 11, 10, 13, 14, 10, 10,     /* LIGHT_LOCAL_OBJ_1_LINEAR_ATT_NOSPEC */
    15, 17, 16, 15, 18, 19, 15, 15      /* LIGHT_LOCAL_OBJ_N_INFINITE_4_LINEAR_ATT_NOSPEC */
};
int p2LocalLightVariants[32] = {
    1, 3, 2, 1, 4, 5, 1, 1,             /* LIGHT_LOCAL_1_NOSPEC */
    7, 9, 8, 7, 10, 11, 7, 7,           /* LIGHT_LOCAL_N_INFINITE_4_NOSPEC */
    12, 14, 13, 12, 15, 16, 12, 12,     /* LIGHT_LOCAL_1_LINEAR_ATT_NOSPEC */
    17, 19, 18, 17, 20, 21, 17, 17      /* LIGHT_LOCAL_N_INFINITE_4_LINEAR_ATT_NOSPEC */
};
int p2SpotLightVariants[16] = {
    0, 2, 1, 0, 3, 4, 0, 0,             /* LIGHT_N_SPOTLIGHT */
    6, 8, 7, 6, 9, 10, 6, 6             /* LIGHT_SPOT_1_NOSPEC */
};
int p2SpotInfiniteLightVariants[8] = {
    11, 13, 12, 11, 14, 15, 11, 11      /* LIGHT_SPOT_N_INFINITE_4_NOSPEC */
};

int p2LightsChanged = 1;
int p2MaterialSpecularState = 1;

/* p2UpdateLights' own packet words: the DMA tag, the VIF codes that wait for the last program, unpack three- and
 * four-float vectors, mark the packet and pad it. */
p2DmaTag p2LightsTag = { 0, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2LightsFlush = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2LightsUnpackVec3 = { 0, 0, P2_VIF_UNPACK_V3 };
p2VifCode p2LightsUnpackVec4 = { 0, 0, P2_VIF_UNPACK_V4 };
p2VifCode p2LightsMark = { P2_MARK_LIGHTS, 0, P2_VIF_MARK };

p2DmaTag p2LightingTag = { 0, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2LightingFlush = { 0, 0, P2_VIF_FLUSHE };
p2VifCode p2LightingUnpack = { 0, 0, P2_VIF_UNPACK_V4 };
p2VifCode p2LightingMark = { P2_MARK_LIGHTS, 0, P2_VIF_MARK };

/* by p2SetMatrix's slot; nothing sets the last two */
unsigned short p2MatrixAddresses[8] = {
    P2_VU_MODEL_VIEW, P2_VU_MODEL_VIEW_PROJECTION, P2_VU_NORMAL_MATRIX, P2_VU_PROJECTION, P2_VU_TEXTURE_MATRIX,
    P2_VU_TEXGEN_MATRIX, 0, 0
};
p2VifCode p2MatrixFlush = { 0, 0, P2_VIF_FLUSHE };
p2DmaTag p2MatrixTag = { 5, 0, 0, P2_DMA_TAG_CNT };
p2VifCode p2MatrixUnpack = { 0, 4, P2_VIF_UNPACK_V4 };
p2VifCode p2MatrixMark = { P2_MARK_MATRIX, 0, P2_VIF_MARK };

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
int p2LightingVariantKey;
int p2LightingFeatures;

float p2UnusedLightVector[4]; /* nothing refers to it */
p2LightClassification p2LightState;
p2VifCode p2LightsNop;
p2VifCode p2LightingNop;
int p2MatricesChanged;
float p2LightMatrix[16];
p2VifCode p2MatrixNop;

void p2InitLighting(void) {
    for (int i = 0; i < P2_LIGHT_SLOTS; i++) {
        p2Lights[i] = 0;
    }
    p2Materials[0] = 0;
    p2Materials[1] = 0;
    p2DirtyFlags |= P2_DIRTY_LIGHTS;
    p2DisableCapability(P2_CAP_COLOUR_MATERIAL);
    p2LightsChanged = 1;
    p2LightsNeedTransform = 0;
    p2LightingProgramBits = 0;
    p2LightingVariantKey = 0;
    p2LightingFeatures = 0;
    p2DisableLighting();
}

void p2EnableLight(int slot) {
    int *active;

    p2Light **light = &p2Lights[slot];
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
    p2DirtyFlags |= P2_DIRTY_LIGHTS | P2_DIRTY_VU_BUFFERS;
}

void p2DisableLight(int slot) {
    p2Light **light = &p2Lights[slot];
    int *active = &(*light)->active;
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
    p2DirtyFlags |= P2_DIRTY_LIGHTS | P2_DIRTY_VU_BUFFERS;
}

void p2EnableLighting(void) {
    if (p2LightingEnabled != 1) {
        p2LightingEnabled = 1;
        p2LightsChanged = 1;
        p2StatLightingSwitches += 1;
        p2DirtyFlags |= P2_DIRTY_LIGHTS | P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_LIGHTING_FUNCTIONS |
                        P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_VU_BUFFERS;
    }
}

void p2DisableLighting(void) {
    if (p2LightingEnabled != 0) {
        p2LightingEnabled = 0;
        p2StatLightingSwitches += 1;
        p2VertexArrayMask &= ~P2_LIGHT_FEATURES;
        p2LightsChanged = 1;
        p2DirtyFlags |= P2_DIRTY_LIGHTS | P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_LIGHTING_FUNCTIONS |
                        P2_DIRTY_VERTEX_FORMAT | P2_DIRTY_VU_BUFFERS;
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

static inline bool p2ColourIsAmbient(void) {
    return p2LightingMode == P2_COLOUR_IS_AMBIENT || p2LightingMode == P2_COLOUR_IS_AMBIENT_AND_DIFFUSE;
}

static inline bool p2ColourIsDiffuse(void) {
    return p2LightingMode == P2_COLOUR_IS_DIFFUSE || p2LightingMode == P2_COLOUR_IS_AMBIENT_AND_DIFFUSE;
}

static inline bool p2NoLocalAmbient(void) {
    return !p2LightState.localAmbient;
}

/* Every local light attenuates linearly only and none has an ambient colour: the LINEAR_ATT programs
 * then take a record of two quadwords for each light instead of four. */
static inline bool p2AllLinearAttenuation(void) {
    return p2LightState.linearAttenuationCount == p2LightState.localLightCount && !p2LightState.localAmbient;
}

/* Chooses the VU1 programs that light the next draws, when a light, the material or the mode changed. First it counts
 * the lights that are on and what they need (p2LightState, and the slots of the directional and the local lights),
 * then it picks the fastest light program that can do that: a feature in p2VertexArrayMask with a variant in
 * p2VariantSlots. For lights that a VU1 program has to bring into the object's space it picks that one as well
 * (p2LightingProgramBits), unless the CPU does it. */
void p2RefreshLightState(void) {
    int cpuLightLoading;
    int colorMaterial;
    char fastSpotLight;
    p2Light *light;
    int found;

    cpuLightLoading = (p2ProgramFlags[p2CurrentProgram] >> P2_CAP_CPU_LIGHT_LOADING) & 1;
    colorMaterial = (p2ProgramFlags[p2CurrentProgram] >> P2_CAP_COLOUR_MATERIAL) & 1;
    fastSpotLight = (p2ProgramFlags[p2CurrentProgram] >> P2_CAP_FAST_SPOT_LIGHTS) & 1;
    if (p2LightingEnabled == 0 || ((p2ProgramFlags[p2CurrentProgram] >> P2_CAP_ARRAY_FORMAT) & 1)) {
        p2LightingVariantKey = 0;
        p2LightingFeatures = 0;
        if (p2LightingProgramBits != 0 && cpuLightLoading == 0) {
            p2LightingProgramBits = 0;
            p2DirtyFlags |= P2_DIRTY_LIGHTING_FUNCTIONS;
        }
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES;
        p2DirtyFlags &= ~P2_DIRTY_LIGHTS;
        p2VertexArrayMask &= ~P2_LIGHT_FEATURES;
        return;
    }
    if (p2LightsChanged == 0) {
        return;
    }
    p2LightState.localLightCount = 0;
    p2LightState.spotCone = 0;
    p2LightState.specular = colorMaterial && p2LightingMode == P2_COLOUR_IS_SPECULAR && p2MaterialSpecularState;
    p2LightState.attenuation = 0;
    p2LightState.linearAttenuationCount = 0;
    p2LightState.localAmbient = 0;
    p2DirectionalLightCount = 0;
    int slot;
    for (slot = 0, found = 0; slot < P2_LIGHT_SLOTS && found < p2ActiveLightCount; slot++) {
        light = p2Lights[slot];
        if (light != 0 && light->active != 0) {
            found++;
            /* A fifth directional light only counts in `found`, which sends a draw without local lights to the general
             * program. */
            switch (light->type) {
            case P2_LIGHT_DIRECTIONAL:
                if (p2DirectionalLightCount < P2_INFINITE_PROGRAM_LIGHTS) {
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
    p2LightState.useLocalProgram[P2_LOCAL_PROGRAM] = 0;
    p2LightState.useLocalProgram[P2_LOCAL_INFINITE_PROGRAM] = 0;
    p2LightState.useLocalProgram[P2_SPOT_PROGRAM] = 0;
    p2LightState.useLocalProgram[P2_SPOT_INFINITE_PROGRAM] = 0;
    p2LightState.useLocalProgram[0] = 0;
    p2VertexArrayMask &= ~P2_LIGHT_FEATURES;
    int colorMode;
    int variant;
    bool linearOnly;
    if (p2LightState.localLightCount != 0) {
        int eyeLocalLight = (p2ProgramFlags[p2CurrentProgram] >> P2_CAP_EYE_LOCAL_LIGHTS) & 1;
        if (found == 1 && p2LightState.specular == 0 && p2LightState.spotCone == 0) {
            /* a point light alone: LIGHT_LOCAL_1 */
            colorMode = colorMaterial != 0 ? p2LightingMode : 0;
            linearOnly = p2NoLocalAmbient() && p2LightState.linearAttenuationCount == p2LightState.localLightCount;
            if (linearOnly) {
                variant = colorMode | P2_VARIANT_LINEAR_ATTENUATION;
            } else {
                variant = colorMode;
            }
            p2LightState.useLocalProgram[P2_LOCAL_PROGRAM] = 1;
            if (eyeLocalLight == 0) {
                p2VertexArrayMask |= 1 << P2_FEATURE_LOCAL_OBJECT_LIGHTS;
                p2VariantSlots[P2_FEATURE_LOCAL_OBJECT_LIGHTS].index = p2LocalObjectLightVariants[variant];
                if (cpuLightLoading == 0) {
                    p2LightingProgramBits = linearOnly ? P2_LIGHT_CALC_POINT_N_LINEAR : P2_LIGHT_CALC_POINT_N;
                    p2DirtyFlags |= P2_DIRTY_LIGHTING_FUNCTIONS;
                }
            } else {
                p2VertexArrayMask |= 1 << P2_FEATURE_LOCAL_LIGHTS;
                p2VariantSlots[P2_FEATURE_LOCAL_LIGHTS].index = p2LocalLightVariants[variant];
            }
        } else if (p2LightState.localLightCount <= P2_LOCAL_PROGRAM_LIGHTS && p2LightState.spotCone == 0 &&
                   p2LightState.specular == 0) {
            /* point lights with others: LIGHT_LOCAL_N_INFINITE_4 */
            colorMode = colorMaterial != 0 ? p2LightingMode : 0;
            linearOnly = p2NoLocalAmbient() && p2LightState.linearAttenuationCount == p2LightState.localLightCount;
            if (linearOnly) {
                variant = colorMode | P2_VARIANT_WITH_INFINITE | P2_VARIANT_LINEAR_ATTENUATION;
            } else {
                variant = colorMode | P2_VARIANT_WITH_INFINITE;
            }
            p2LightState.useLocalProgram[P2_LOCAL_PROGRAM] = 1;
            p2LightState.useLocalProgram[P2_LOCAL_INFINITE_PROGRAM] = 1;
            if (eyeLocalLight == 0) {
                p2VertexArrayMask |= 1 << P2_FEATURE_LOCAL_OBJECT_LIGHTS;
                p2VariantSlots[P2_FEATURE_LOCAL_OBJECT_LIGHTS].index = p2LocalObjectLightVariants[variant];
                if (cpuLightLoading == 0) {
                    p2LightingProgramBits = linearOnly ? P2_LIGHT_CALC_POINT_N_LINEAR_INFINITE_4 : P2_LIGHT_CALC_POINT_N_INFINITE_4;
                    p2DirtyFlags |= P2_DIRTY_LIGHTING_FUNCTIONS;
                }
            } else {
                p2VertexArrayMask |= 1 << P2_FEATURE_LOCAL_LIGHTS;
                p2VariantSlots[P2_FEATURE_LOCAL_LIGHTS].index = p2LocalLightVariants[variant];
            }
        } else if (fastSpotLight && p2LightState.spotCone != 0) {
            /* a cone: LIGHT_SPOT_1 or LIGHT_SPOT_N_INFINITE_4, which know neither highlights nor attenuation */
            p2VertexArrayMask |= 1 << P2_FEATURE_SPOT_LIGHTS;
            if (p2LightState.localLightCount == 1 && p2DirectionalLightCount == 0) {
                p2VariantSlots[P2_FEATURE_SPOT_LIGHTS].index = p2SpotLightVariants[p2LightingMode | P2_VARIANT_SPOT_ALONE];
            } else {
                p2VariantSlots[P2_FEATURE_SPOT_LIGHTS].index = p2SpotInfiniteLightVariants[p2LightingMode];
                p2LightState.useLocalProgram[P2_SPOT_INFINITE_PROGRAM] = 1;
            }
            p2LightState.specular = 0;
            p2LightState.useLocalProgram[P2_SPOT_PROGRAM] = 1;
            p2LightState.attenuation = 0;
        } else if (colorMaterial != 0) {
            /* The rest goes to the general program, by three ways: with a colour material LIGHT_N_SPOTLIGHT_MC, whose
             * records always have everything, */
            p2VertexArrayMask |= 1 << P2_FEATURE_SPOT_LIGHTS;
            p2VariantSlots[P2_FEATURE_SPOT_LIGHTS].index = p2SpotLightVariants[p2LightingMode];
            p2LightState.specular = 1;
            p2LightState.attenuation = 1;
        } else if (p2LightState.spotCone != 0) {
            /* with a cone LIGHT_N_SPOTLIGHT, */
            p2VariantSlots[P2_FEATURE_SPOT_LIGHTS].index = 0;
            p2LightState.specular = 1;
            p2LightState.attenuation = 1;
            p2VertexArrayMask |= 1 << P2_FEATURE_SPOT_LIGHTS;
        } else {
            /* with highlights LIGHT_N_POSITIONAL, which is the same program */
            p2VariantSlots[P2_FEATURE_LOCAL_LIGHTS].index = 0;
            p2LightState.specular = 1;
            p2LightState.attenuation = 1;
            p2LightState.spotCone = 1;
            p2VertexArrayMask |= 1 << P2_FEATURE_LOCAL_LIGHTS;
        }
    } else if (found <= P2_INFINITE_PROGRAM_LIGHTS) {
        /* directional lights only: LIGHT_INFINITE_4 */
        p2LightState.useInfiniteProgram = 1;
        p2VertexArrayMask |= 1 << P2_FEATURE_INFINITE_LIGHTS;
        p2VariantSlots[P2_FEATURE_INFINITE_LIGHTS].index =
            p2InfiniteLightVariants[(p2LightState.specular << 3) | (colorMaterial != 0 ? p2LightingMode : 0)];
        if (cpuLightLoading == 0) {
            p2LightingProgramBits = p2LightState.specular != 0 ? P2_LIGHT_CALC_INFINITE_4_SPEC : P2_LIGHT_CALC_INFINITE_4;
            p2DirtyFlags |= P2_DIRTY_LIGHTING_FUNCTIONS;
        }
    } else {
        /* more than four: LIGHT_N_SPECULAR_DIRECTIONAL or LIGHT_N_DIFFUSE_AMBIENT_DIRECTIONAL */
        p2VertexArrayMask |= 1 << P2_FEATURE_DIRECTIONAL_LIGHTS;
        if (p2LightState.specular != 0) {
            p2VariantSlots[P2_FEATURE_DIRECTIONAL_LIGHTS].index = 1;
        } else {
            p2VariantSlots[P2_FEATURE_DIRECTIONAL_LIGHTS].index = 0;
        }
    }
    /* The feature and its variant in one number, which the state cache keeps drawing states apart by. */
    int oldKey = p2LightingVariantKey;
    p2LightingFeatures = (int)(p2VertexArrayMask & P2_LIGHT_FEATURES);
    if (p2VertexArrayMask & (1 << P2_FEATURE_INFINITE_LIGHTS)) {
        p2LightingVariantKey = p2VariantSlots[P2_FEATURE_INFINITE_LIGHTS].index;
    } else if (p2VertexArrayMask & (1 << P2_FEATURE_DIRECTIONAL_LIGHTS)) {
        p2LightingVariantKey = P2_VARIANT_KEY(p2VariantSlots[P2_FEATURE_DIRECTIONAL_LIGHTS].index, P2_DIRECTIONAL_ONES);
    } else if (p2VertexArrayMask & (1 << P2_FEATURE_LOCAL_LIGHTS)) {
        p2LightingVariantKey = P2_VARIANT_KEY(p2VariantSlots[P2_FEATURE_LOCAL_LIGHTS].index, P2_LOCAL_ONES);
    } else if (p2VertexArrayMask & (1 << P2_FEATURE_SPOT_LIGHTS)) {
        p2LightingVariantKey = P2_VARIANT_KEY(p2VariantSlots[P2_FEATURE_SPOT_LIGHTS].index, P2_SPOT_ONES);
    } else if (p2VertexArrayMask & (1 << P2_FEATURE_LOCAL_OBJECT_LIGHTS)) {
        p2LightingVariantKey = P2_VARIANT_KEY(p2VariantSlots[P2_FEATURE_LOCAL_OBJECT_LIGHTS].index, P2_LOCAL_OBJECT_ONES);
    }
    if (oldKey != p2LightingVariantKey) {
        p2DirtyFlags |= P2_DIRTY_FUNCTION_TABLES | P2_DIRTY_VU_BUFFERS;
    }
    p2LightsChanged = 0;
}

/* Each writes at the cursor and steps it: a VIF code, */
static inline void p2PutCode(float *&cursor, const p2VifCode &code) {
    *(p2VifCode *)cursor++ = code;
}

/* a word in all four places, */
static inline void p2PutCount(float *&cursor, const int &count) {
    *(int *)cursor++ = count;
    *(int *)cursor++ = count;
    *(int *)cursor++ = count;
    *(int *)cursor++ = count;
}

/* the first three floats of a vector, */
static inline void p2PutVector3(float *&cursor, const float *vector) {
    *cursor++ = vector[0];
    *cursor++ = vector[1];
    *cursor++ = vector[2];
}

/* the first three floats of a vector and a fourth of its own, */
static inline void p2PutVector4(float *&cursor, const float *vector, float w) {
    *cursor++ = vector[0];
    *cursor++ = vector[1];
    *cursor++ = vector[2];
    *cursor++ = w;
}

/* three zeros, */
static inline void p2PutZero3(float *&cursor) {
    *cursor++ = 0.0f;
    *cursor++ = 0.0f;
    *cursor++ = 0.0f;
}

/* a colour from 0 to 1 as the GS counts it, from 0 to 255, */
static inline void p2PutGsColour(float *&cursor, const float *colour) {
    *cursor++ = P2_COLOUR_ONE * colour[0];
    *cursor++ = P2_COLOUR_ONE * colour[1];
    *cursor++ = P2_COLOUR_ONE * colour[2];
}

/* the four floats of a vector, */
static inline void p2PutQuad(float *&cursor, const float *vector) {
    *(__int128 *)cursor = *(const __int128 *)vector;
    cursor += 4;
}

/* a colour cut off at 255, */
static inline void p2PutCappedColour(float *&cursor, const float *colour) {
    *cursor++ = P2_COLOUR_ONE < colour[0] ? P2_COLOUR_ONE : colour[0];
    *cursor++ = P2_COLOUR_ONE < colour[1] ? P2_COLOUR_ONE : colour[1];
    *cursor++ = P2_COLOUR_ONE < colour[2] ? P2_COLOUR_ONE : colour[2];
}

/* the colour a material has in a light's colour. */
static inline void p2PutLitColour(float *&cursor, const float *material, const float *light) {
    *cursor++ = material[0] * light[0];
    *cursor++ = material[1] * light[1];
    *cursor++ = material[2] * light[2];
}

/* Sends the lights and the material to the VU1 light program that p2RefreshLightState chose: one packet that fills the
 * lighting block. Each program wants another block, so there is a part for each:
 *   up to four directional lights        LIGHT_INFINITE_4, _SPEC
 *   point lights                         LIGHT_LOCAL_*, written by p2AppendLightingPacket
 *   spot lights, fast                    LIGHT_SPOT_*
 *   any lights, with a colour material   LIGHT_N_SPOTLIGHT_MC_*: lights and material apart, as the vertex colour
 *                                        takes the place of one of the material's colours
 *   any lights                           LIGHT_N_*: each light's colours already multiplied with the material's
 * matching construct: the locals the parts share are declared in the order MWCC hands out the registers. */
void p2UpdateLights(void) {
    p2Light *light;
    p2Material *material;
    char colorIsAmbient;
    int eyeLocalLight;

    unsigned int flags = p2ProgramFlags[p2CurrentProgram];
    eyeLocalLight = (flags >> P2_CAP_EYE_LOCAL_LIGHTS) & 1;
    int colorMaterial = (flags >> P2_CAP_COLOUR_MATERIAL) & 1;
    material = p2Materials[0];
    if (!p2LightingEnabled || ((flags >> P2_CAP_ARRAY_FORMAT) & 1)) {
        return;
    }
    float *cursor = (float *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2LightsNeedTransform = p2LightState.useInfiniteProgram || (p2LightState.useLocalProgram[P2_LOCAL_PROGRAM] && !eyeLocalLight);
    if (p2LightState.useInfiniteProgram != 0) {
        /* Up to four directional lights. The VIF codes and the unpacks that do not end on a quadword make up the packet's
         * length, so the tag gets it at the end. */
        int i;
        float *diffuse;
        int fullBits;
        int halfBits;
        int unlitBits;
        float color[4];

        colorIsAmbient = p2LightingMode == P2_COLOUR_IS_AMBIENT || p2LightingMode == P2_COLOUR_IS_AMBIENT_AND_DIFFUSE;
        char colorIsDiffuse = p2LightingMode == P2_COLOUR_IS_DIFFUSE || p2LightingMode == P2_COLOUR_IS_AMBIENT_AND_DIFFUSE;
        int colorIsEmission = p2LightingMode == P2_COLOUR_IS_EMISSION;
        char colorIsSpecular = p2LightingMode == P2_COLOUR_IS_SPECULAR && p2LightState.specular;
        p2DmaTag *tag = (p2DmaTag *)cursor;
        p2DmaTag *header = (p2DmaTag *)cursor;
        cursor += 4;
        *header = p2LightsTag;
        /* The light that does not depend on the normal: emission and ambient light. What the vertex colour stands for is
         * left out, as the program puts it in. */
        if (colorMaterial && (colorIsAmbient || colorIsEmission)) {
            if (colorIsAmbient) {
                *(__int128 *)color = *(__int128 *)p2LightingColor;
            } else {
                float *result = color;
                float *lightingColor = p2LightingColor;
                int scaleBits = P2_COLOUR_ONE_BITS;
                /* result = 255 * ambient * p2LightingColor; vi21 is the register I */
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
            float scale = P2_COLOUR_ONE;
            int scaleBits;
            /* result = 255 * (emission + ambient * p2LightingColor) */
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
                    /* sum += lightAmbient */
                    asm volatile {
                        lqc2 vf1, 0(sum)
                        lqc2 vf2, 0(lightAmbient)
                        vadd.xyz vf1, vf1, vf2
                        sqc2 vf1, 0(sum)
                    }
                } else {
                    float *sum = color;
                    float *lightAmbient = light->ambient;
                    float full = P2_COLOUR_ONE;
                    int fullBits;
                    /* sum += 255 * ambient * lightAmbient */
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
        cursor = p2AppendLightingPacket(cursor);        /* the lights' directions */
        /* Each light's diffuse colour. Its w is the vertex's alpha; the program takes the first light's, so the places
         * without a light get it too. */
        p2LightsUnpackVec4.num = P2_INFINITE_PROGRAM_LIGHTS;
        p2LightsUnpackVec4.immediate = p2VuBuffers.lighting + P2_INFINITE_DIFFUSE;
        p2PutCode(cursor, p2LightsNop);
        p2PutCode(cursor, p2LightsNop);
        p2PutCode(cursor, p2LightsNop);
        p2PutCode(cursor, p2LightsUnpackVec4);
        for (i = 0; i < P2_INFINITE_PROGRAM_LIGHTS; i++) {
            light = p2Lights[p2DirectionalLights[i]];
            diffuse = material->diffuse;
            if (light != 0 && i < p2DirectionalLightCount) {
                if (colorMaterial && colorIsDiffuse) {
                    p2PutQuad(cursor, light->diffuse);
                } else {
                    float *lightDiffuse = light->diffuse;
                    float half = P2_ALPHA_ONE;
                    float full = P2_COLOUR_ONE;
                    /* xyz = 255 * diffuse * lightDiffuse, w = 128 * diffuse.w */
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
                float half = P2_ALPHA_ONE;
                /* xyz = 0, w = 128 * diffuse.w */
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
        /* Three floats each: the specular colours, then the ambient light and the emission. */
        if (p2LightState.specular != 0) {
            p2LightsUnpackVec3.num = P2_INFINITE_PROGRAM_LIGHTS + 2;
            p2LightsUnpackVec3.immediate = p2VuBuffers.lighting + P2_INFINITE_SPECULAR;
            p2PutCode(cursor, p2LightsUnpackVec3);
            for (i = 0; i < P2_INFINITE_PROGRAM_LIGHTS; i++) {
                light = p2Lights[p2DirectionalLights[i]];
                if (light != 0 && i < p2DirectionalLightCount) {
                    if (colorMaterial && colorIsSpecular) {
                        p2PutVector3(cursor, light->specular);
                    } else {
                        *cursor++ = P2_COLOUR_ONE * (material->specular[0] * light->specular[0]);
                        *cursor++ = P2_COLOUR_ONE * (material->specular[1] * light->specular[1]);
                        *cursor++ = P2_COLOUR_ONE * (material->specular[2] * light->specular[2]);
                    }
                } else {
                    p2PutZero3(cursor);
                }
            }
        } else {
            p2LightsUnpackVec3.num = 2;
            p2LightsUnpackVec3.immediate = p2VuBuffers.lighting + P2_INFINITE_AMBIENT;
            p2PutCode(cursor, p2LightsUnpackVec3);
        }
        p2PutCappedColour(cursor, color);
        if (colorMaterial && colorIsAmbient) {
            p2PutGsColour(cursor, material->emission);
        } else {
            p2PutZero3(cursor);
        }
        if (p2LightState.specular != 0) {
            /* The program has the cosine's powers 2, 4, 8 and 16 only: a shininess between two of them is a mixture of
             * both, one beyond them the nearest. */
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
            p2LightsUnpackVec4.immediate = p2VuBuffers.lighting + P2_INFINITE_SHININESS;
            p2PutCode(cursor, p2LightsUnpackVec4);
            *cursor++ = weight2;
            *cursor++ = weight4;
            *cursor++ = weight8;
            *cursor++ = weight16;
        }
        while ((unsigned int)cursor & 0xF) {    /* a DMA packet ends on a quadword */
            p2PutCode(cursor, p2LightsNop);
        }
        tag->qwc = ((int)cursor - (int)tag) / 16 - 1;
        p2EndVif1Write((unsigned int *)cursor);
    } else if (p2LightState.useLocalProgram[P2_LOCAL_PROGRAM] != 0) {
        p2AppendLightingPacket(0);
    } else if (p2LightState.useLocalProgram[P2_SPOT_PROGRAM] != 0) {
        /* Spot lights, with or without directional lights beside them. */
        int i;

        colorIsAmbient = p2LightingMode == P2_COLOUR_IS_AMBIENT || p2LightingMode == P2_COLOUR_IS_AMBIENT_AND_DIFFUSE;
        p2LightsTag.qwc = p2LightState.localLightCount * P2_SPOT_RECORD + P2_LOCAL_HEADER + P2_VIF_CODES_QWC;
        p2LightsUnpackVec4.num = p2LightState.localLightCount * P2_SPOT_RECORD + P2_LOCAL_HEADER;
        if (p2LightState.useLocalProgram[P2_SPOT_INFINITE_PROGRAM] != 0) {
            p2LightsTag.qwc += P2_DIRECTIONAL_PART;
            p2LightsUnpackVec4.num += P2_DIRECTIONAL_PART;
            if (colorMaterial && colorIsAmbient) {
                p2LightsTag.qwc += P2_DIRECTIONAL_AMBIENT;
                p2LightsUnpackVec4.num += P2_DIRECTIONAL_AMBIENT;
            }
        }
        p2DmaTag *tag = (p2DmaTag *)cursor;
        cursor += 4;
        *tag = p2LightsTag;
        p2LightsUnpackVec4.immediate = p2VuBuffers.lighting;
        p2PutCode(cursor, p2LightsFlush);
        p2PutCode(cursor, p2LightsMark);
        p2PutCode(cursor, p2LightsNop);
        p2PutCode(cursor, p2LightsUnpackVec4);
        /* the header: the emission, with the directional lights' ambient light, and the light count in its w */
        float *out = cursor;
        *(__int128 *)out = *(__int128 *)material->emission;
        ((int *)out)[3] = p2LightState.localLightCount;
        if (p2LightState.useLocalProgram[P2_SPOT_INFINITE_PROGRAM] != 0 && (!colorMaterial || !colorIsAmbient)) {
            for (i = 0; i < p2DirectionalLightCount; i++) {
                light = p2Lights[p2DirectionalLights[i]];
                if (light != 0) {
                    float *record = out;
                    float *ambient = light->ambient;
                    /* record += the material's ambient * the light's */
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
        p2PutQuad(out, material->ambient);
        p2PutQuad(out, material->diffuse);
        p2PutQuad(out, p2LightingColor);
        for (i = 0; i < p2LightState.localLightCount; i++) {
            light = p2Lights[p2LocalLights[i]];
            if (light != 0) {
                /* The program lights a vertex by max(z, min(1, x + y * c)), c the cosine between the light's axis and
                 * the ray. x and y make that 0 at the cone's edge and 1 at the cosine (1 + 1 / falloff) times as large; z is
                 * 1 for a light that has no cone. The smallest falloff and range only keep the divisions from 0. */
                float falloff = 0.01f;
                float range = 0.001f;
                float edge = light->falloff;
                float cosine = cosf(IGPI * light->cutoffAngle / 180);

                falloff = edge < falloff ? falloff : edge;
                float spread = cosine * (1.0f + 1.0f / falloff);
                if (!(spread <= 1.0f)) {
                    spread = 1.0f;
                }
                spread = spread - cosine;
                range = spread < range ? range : spread;
                float scale = 1.0f / range;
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
                p2PutQuad(out, light->eyePosition);
                p2PutQuad(out, light->ambient);
                p2PutQuad(out, light->diffuse);
                float *direction = light->direction;
                float *record = out;
                /* the axis: record = -direction, w = 0 */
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
        if (p2LightState.useLocalProgram[P2_SPOT_INFINITE_PROGRAM] != 0) {
            p2WriteDirectionalLightColors(&out, colorIsAmbient);
        }
        p2EndVif1Write((unsigned int *)out);
    } else if (colorMaterial && p2LightState.localLightCount != 0) {
        /* Any lights, with a colour material: the material's colours, then six quadwords for each light. */
        p2DmaTag *header;
        int count;
        int i;

        header = (p2DmaTag *)cursor;
        cursor += 4;
        int lightSize = p2ActiveLightCount * 3;
        p2LightsUnpackVec4.immediate = p2VuBuffers.lighting;
        p2LightsUnpackVec4.num = lightSize * 2 + P2_GENERAL_MATERIAL_HEADER;
        p2LightsTag.qwc = p2LightsUnpackVec4.num + P2_VIF_CODES_QWC;
        *header = p2LightsTag;
        p2PutCode(cursor, p2LightsFlush);
        p2PutCode(cursor, p2LightsMark);
        p2PutCode(cursor, p2LightsNop);
        p2PutCode(cursor, p2LightsUnpackVec4);
        p2PutCount(cursor, p2ActiveLightCount);
        p2PutVector4(cursor, p2LightingColor, 0.0f);
        p2PutGsColour(cursor, material->ambient);
        *cursor++ = 0.0f;
        p2PutGsColour(cursor, material->diffuse);
        *cursor++ = P2_ALPHA_ONE * material->diffuse[3];
        if (p2LightState.specular != 0) {
            p2PutGsColour(cursor, material->specular);
        } else {
            p2PutZero3(cursor);
        }
        *cursor++ = material->shininess;
        p2PutGsColour(cursor, material->emission);
        *cursor++ = 0.0f;
        for (i = 0, count = 0; i < P2_LIGHT_SLOTS && count < p2ActiveLightCount; i++) {
            light = p2Lights[i];
            if (light != 0 && light->active != 0) {
                count++;
                /* w tells the program which it is */
                if (light->type != P2_LIGHT_DIRECTIONAL) {
                    p2PutVector4(cursor, light->eyePosition, 1.0f);
                } else {
                    p2PutVector4(cursor, light->direction, 0.0f);
                }
                p2PutVector4(cursor, light->ambient, 0.0f);
                p2PutVector3(cursor, light->localDirection);
                if (light->flags & P2_LIGHT_SPOT_CONE) {
                    *cursor++ = cosf(IGPI * light->cutoffAngle / 180);
                } else {
                    *cursor++ = P2_NO_CONE;
                }
                p2PutVector3(cursor, light->attenuation);
                *cursor++ = ceilf(light->falloff);
                p2PutVector3(cursor, light->diffuse);
                *cursor++ = light->diffuse[3];
                p2PutVector4(cursor, light->specular, 0.0f);
            }
        }
        p2EndVif1Write((unsigned int *)cursor);
    } else {
        /* Any lights: the general programs. A light's record holds its position or direction and its diffuse colour, and
         * what the lights of this draw need beyond that; p2LightingBlockQuadwords counts the same. */
        int size = P2_GENERAL_HEADER;
        int recordSize = 1;
        p2DmaTag *header;
        p2VifCode *flush;
        p2VifCode *mark;
        p2VifCode *nop;
        int count;
        int i;

        if (p2LightState.spotCone != 0 || p2LightState.attenuation != 0) {
            recordSize++;
        }
        recordSize++;
        if (p2LightState.specular != 0) {
            recordSize += P2_GENERAL_SPECULAR;
        }
        if (p2LightState.spotCone != 0) {
            recordSize += P2_GENERAL_CONE;
        }
        if (p2LightState.attenuation != 0) {
            recordSize += P2_GENERAL_ATTENUATION;
        }
        header = (p2DmaTag *)cursor;
        cursor += 4;
        flush = (p2VifCode *)cursor++;
        mark = (p2VifCode *)cursor++;
        nop = (p2VifCode *)cursor++;
        p2VifCode *unpack = (p2VifCode *)cursor++;
        int lightSize = p2ActiveLightCount * recordSize;
        p2LightsUnpackVec4.immediate = p2VuBuffers.lighting;
        p2LightsUnpackVec4.num = size + lightSize;
        p2LightsTag.qwc = p2LightsUnpackVec4.num + P2_VIF_CODES_QWC;
        *header = p2LightsTag;
        *flush = p2LightsFlush;
        *mark = p2LightsMark;
        *nop = p2LightsNop;
        *unpack = p2LightsUnpackVec4;
        p2PutCount(cursor, p2ActiveLightCount);
        /* The light that does not depend on the normal, 1 at most, and the alpha. Where the lights fade with distance or a
         * cone, their ambient colours fade with them and go into the records. */
        cursor[0] = material->emission[0] + material->ambient[0] * p2LightingColor[0];
        cursor[1] = material->emission[1] + material->ambient[1] * p2LightingColor[1];
        cursor[2] = material->emission[2] + material->ambient[2] * p2LightingColor[2];
        if (p2LightState.attenuation == 0 && p2LightState.spotCone == 0) {
            for (i = 0, count = 0; i < P2_LIGHT_SLOTS && count < p2ActiveLightCount; i++) {
                light = p2Lights[i];
                if (light != 0) {
                    count++;
                    cursor[0] += material->ambient[0] * light->ambient[0];
                    cursor[1] += material->ambient[1] * light->ambient[1];
                    cursor[2] += material->ambient[2] * light->ambient[2];
                }
            }
        }
        cursor[0] = cursor[0] < 1.0f ? cursor[0] : 1.0f;
        cursor[1] = cursor[1] < 1.0f ? cursor[1] : 1.0f;
        cursor[2] = cursor[2] < 1.0f ? cursor[2] : 1.0f;
        cursor[3] = material->diffuse[3];
        cursor += 4;
        for (i = 0, count = 0; i < P2_LIGHT_SLOTS && count < p2ActiveLightCount; i++) {
            light = p2Lights[i];
            if (light != 0) {
                count++;
                if (light->type != P2_LIGHT_DIRECTIONAL) {
                    p2PutVector4(cursor, light->eyePosition, 1.0f);
                } else {
                    p2PutVector4(cursor, light->direction, 0.0f);
                }
                if (p2LightState.attenuation != 0 || p2LightState.spotCone != 0) {
                    p2PutLitColour(cursor, material->ambient, light->ambient);
                    *cursor++ = 0.0f;
                }
                if (p2LightState.attenuation != 0) {
                    p2PutVector4(cursor, light->attenuation, 1.0f);
                }
                if (p2LightState.spotCone != 0) {
                    p2PutVector3(cursor, light->direction);
                    if (light->flags & P2_LIGHT_SPOT_CONE) {
                        *cursor++ = cosf(IGPI * light->cutoffAngle / 180);
                        *cursor++ = light->falloff;
                        *cursor++ = light->falloff;
                        *cursor++ = light->falloff;
                        *cursor++ = 0.0f;
                    } else {
                        *cursor++ = P2_NO_CONE;
                        p2PutZero3(cursor);
                        *cursor++ = 0.0f;
                    }
                }
                p2PutLitColour(cursor, material->diffuse, light->diffuse);
                *cursor++ = material->diffuse[3];
                /* the highlight: colour, shininess, and for a directional light the direction it is measured from */
                if (p2LightState.specular != 0) {
                    if (p2MaterialSpecularState != 0) {
                        p2PutLitColour(cursor, material->specular, light->specular);
                    } else {
                        p2PutZero3(cursor);
                    }
                    *cursor++ = 0.0f;
                    *cursor++ = material->shininess;
                    *cursor++ = material->shininess;
                    *cursor++ = material->shininess;
                    *cursor++ = material->shininess;
                    if (light->type == P2_LIGHT_DIRECTIONAL) {
                        p2PutVector4(cursor, light->direction, 0.0f);
                    } else {
                        p2PutZero3(cursor);
                        *cursor++ = 0.0f;
                    }
                }
            }
        }
        p2EndVif1Write((unsigned int *)cursor);
    }
}

/* The size of the block p2UpdateLights would send now, in quadwords, for p2LayoutVuBuffers to place what follows it. A
 * draw whose format follows the bound arrays, as in a display list, gets room for any lights: which ones light it later
 * is not known. */
int p2LightingBlockQuadwords(void) {

    unsigned int flags = p2ProgramFlags[p2CurrentProgram];
    int arrayFormat = (flags >> P2_CAP_ARRAY_FORMAT) & 1;
    int colorMaterial = (flags >> P2_CAP_COLOUR_MATERIAL) & 1;
    int perLight;
    int size;
    unsigned char colorIsAmbient;
    if ((p2VertexFormat & P2_FORMAT_RECORDING) || arrayFormat) {
        size = P2_LARGEST_LIGHTING_BLOCK;
    } else if (p2LightState.useInfiniteProgram != 0) {
        size = P2_INFINITE_SIZE;
    } else if (p2LightState.useLocalProgram[P2_LOCAL_PROGRAM] != 0) {
        unsigned char linearAttenuation = p2AllLinearAttenuation();
        /* matching construct: the unused perLight numbers the flag before the light count. Without it the function is 4 bytes
         * shorter, or, with the flag an int, loads the light count to the flag's register */
        perLight = linearAttenuation ? P2_LOCAL_LINEAR_RECORD : P2_LOCAL_RECORD;
        size = P2_LOCAL_HEADER;
        size += p2LightState.localLightCount * (linearAttenuation ? P2_LOCAL_LINEAR_RECORD : P2_LOCAL_RECORD);
        if (p2LightState.useLocalProgram[P2_LOCAL_INFINITE_PROGRAM] != 0) {
            colorIsAmbient = p2ColourIsAmbient();
            size += P2_DIRECTIONAL_PART;
            if (colorMaterial && colorIsAmbient) {
                size += P2_DIRECTIONAL_AMBIENT;
            }
        }
    } else if (p2LightState.useLocalProgram[P2_SPOT_PROGRAM] != 0) {
        size = P2_LOCAL_HEADER;
        size += p2LightState.localLightCount * P2_SPOT_RECORD;
        if (p2LightState.useLocalProgram[P2_SPOT_INFINITE_PROGRAM] != 0) {
            colorIsAmbient = p2ColourIsAmbient();
            size += P2_DIRECTIONAL_PART;
            if (colorMaterial && colorIsAmbient) {
                size += P2_DIRECTIONAL_AMBIENT;
            }
        }
    } else if (colorMaterial && p2LightState.localLightCount != 0) {
        size = p2ActiveLightCount * P2_GENERAL_MATERIAL_RECORD + P2_GENERAL_MATERIAL_HEADER;
    } else {
        /* the position, the ambient colour where it is apart, the diffuse colour, and the parts beyond that */
        perLight = 1;
        if (p2LightState.spotCone != 0 || p2LightState.attenuation != 0) {
            perLight++;
        }
        perLight++;
        if (p2LightState.specular != 0) {
            perLight += P2_GENERAL_SPECULAR;
        }
        if (p2LightState.spotCone != 0) {
            perLight += P2_GENERAL_CONE;
        }
        if (p2LightState.attenuation != 0) {
            perLight += P2_GENERAL_ATTENUATION;
        }
        size = p2ActiveLightCount * perLight + P2_GENERAL_HEADER;
    }
    return size;
}

void p2SetLightingMode(int mode) {
    p2LightingMode = mode;
    p2LightsChanged = 1;
    p2StatLightingModeSets += 1;
    p2DirtyFlags |= P2_DIRTY_LIGHTS | P2_DIRTY_FUNCTION_TABLES;
}

/* Writes the part of the lighting block that depends on the model-view matrix, as it is brought into the object's space:
 * the directions of up to four directional lights, or the whole block of the point lights. It goes behind `cursor`,
 * which it returns stepped. With 0 it makes a packet of its own; with P2_LIGHTING_AFTER_MATRIX too, unless
 * p2UpdateLights will send the lights anyway. For the other light programs it does nothing. */
float *p2AppendLightingPacket(float *cursor) {
    int words;

    if (p2LightingEnabled != 0) {
        int refresh = cursor == P2_LIGHTING_AFTER_MATRIX;
        unsigned char newPacket = cursor == 0 || refresh;
        p2DmaTag *tag = 0;
        int colorMaterial = (p2ProgramFlags[p2CurrentProgram] >> P2_CAP_COLOUR_MATERIAL) & 1;
        int colorIsAmbient = p2ColourIsAmbient();
        int linearAttenuation = p2AllLinearAttenuation();
        if ((refresh && (p2DirtyFlags & P2_DIRTY_LIGHTS)) ||
            (p2LightState.useInfiniteProgram == 0 && p2LightState.useLocalProgram[P2_LOCAL_PROGRAM] == 0)) {
            return 0;
        }
        if (newPacket) {
            cursor = (float *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
            tag = (p2DmaTag *)cursor;
            cursor += 4;
        }
        if (p2LightState.useLocalProgram[P2_LOCAL_PROGRAM] != 0) {
            p2LightingTag.qwc =
                p2LightState.localLightCount * (linearAttenuation ? P2_LOCAL_LINEAR_RECORD : P2_LOCAL_RECORD) +
                P2_LOCAL_HEADER + P2_VIF_CODES_QWC;
            p2LightingUnpack.num =
                p2LightState.localLightCount * (linearAttenuation ? P2_LOCAL_LINEAR_RECORD : P2_LOCAL_RECORD) +
                P2_LOCAL_HEADER;
            words = p2LightingUnpack.num * 4;
            if (p2LightState.useLocalProgram[P2_LOCAL_INFINITE_PROGRAM] != 0) {
                p2LightingTag.qwc += P2_DIRECTIONAL_PART;
                p2LightingUnpack.num += P2_DIRECTIONAL_PART;
                words += P2_DIRECTIONAL_PART * 4;
                if (colorMaterial && colorIsAmbient) {
                    words += P2_DIRECTIONAL_AMBIENT * 4;
                    p2LightingTag.qwc += P2_DIRECTIONAL_AMBIENT;
                    p2LightingUnpack.num += P2_DIRECTIONAL_AMBIENT;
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
                p2LightingUnpack.num = P2_INFINITE_DIFFUSE;
                p2LightingTag.qwc = P2_INFINITE_DIFFUSE + P2_VIF_CODES_QWC;
                words = P2_INFINITE_DIFFUSE * 4;
            } else {
                p2LightingUnpack.num = P2_INFINITE_HALF_VECTORS;
                p2LightingTag.qwc = P2_INFINITE_HALF_VECTORS + P2_VIF_CODES_QWC;
                words = P2_INFINITE_HALF_VECTORS * 4;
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
            *tag = p2LightingTag;
            p2EndVif1Write((unsigned int *)cursor);
        }
    }
    return cursor;
}

/* Writes the first four directional lights' directions as three rows (x, y, z of each light),
 * and with specular lighting three more rows of their half vectors toward a viewer on +z. */
void p2WriteDirectionalLights(float rows[][4]) {
    int cpuLightLoading;

    cpuLightLoading = p2ProgramHas(p2CurrentProgram, P2_CAP_CPU_LIGHT_LOADING);
    float zero = 0.0f;
    float *matrix = p2LightMatrix;
    if (p2LightsNeedTransform != 0 && cpuLightLoading == 0) {
        p2LightCalcPending = 1;
    }
    float *column;
    for (int i = 0; i < P2_INFINITE_PROGRAM_LIGHTS; i++) {
        p2Light *light = p2Lights[p2DirectionalLights[i]];
        column = &rows[0][i];
        if (light != 0 && i < p2DirectionalLightCount) {
            if (p2LightsNeedTransform != 0 && cpuLightLoading != 0) {
                float x = light->direction[0], y = light->direction[1], z = light->direction[2];
                float tx = x * matrix[0] + y * matrix[1] + z * matrix[2];
                float ty = x * matrix[4] + y * matrix[5] + z * matrix[6];
                float tz = x * matrix[8] + y * matrix[9] + z * matrix[10];
                float scale = 1.0f / sqrtf(tx * tx + ty * ty + tz * tz);
                column[0] = tx * scale;
                column[4] = ty * scale;
                column[8] = tz * scale;
                if (p2LightState.specular != 0) {
                    float hz;
                    float halfScale;
                    z = z + 1.0f;
                    float hx = x * matrix[0] + y * matrix[1] + z * matrix[2];
                    float hy = x * matrix[4] + y * matrix[5] + z * matrix[6];
                    hz = x * matrix[8] + y * matrix[9] + z * matrix[10];
                    float length2 = hx * hx + hy * hy + hz * hz;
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
float *p2WriteLights(float *packet, int linearAttenuation) {
    p2Light *light;
    p2Material *material;
    int cpuLightLoading;
    int eyeLocalLight;
    float inverse[16];

    material = p2Materials[0];
    cpuLightLoading = p2ProgramHas(p2CurrentProgram, P2_CAP_CPU_LIGHT_LOADING);
    eyeLocalLight = p2ProgramHas(p2CurrentProgram, P2_CAP_EYE_LOCAL_LIGHTS);
    int colorMaterial = p2ProgramHas(p2CurrentProgram, P2_CAP_COLOUR_MATERIAL);
    bool colorIsAmbient = p2ColourIsAmbient();
    float *cursor = packet;

    *(__int128 *)cursor = *(__int128 *)material->emission;
    ((int *)cursor)[3] = p2LightState.localLightCount;
    int i;
    if (p2LightState.useLocalProgram[P2_LOCAL_INFINITE_PROGRAM] && (!colorMaterial || !colorIsAmbient)) {
        for (i = 0; i < p2DirectionalLightCount; i++) {
            light = p2Lights[p2DirectionalLights[i]];
            if (light != 0) {
                /* the cursor is address-taken (p2WriteDirectionalLightColors advances it), so the block reads a copy */
                float *record = cursor;
                float *ambient = light->ambient;
                /* record += the material's ambient * the light's.
                 * volatile: retail reloads the cursor and p2DirectionalLightCount every pass and keeps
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
    p2PutQuad(cursor, material->ambient);
    p2PutQuad(cursor, material->diffuse);
    p2PutQuad(cursor, p2LightingColor);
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
                p2LockVu0("p2lighting");
                vector = position;
                float *rows = inverse;
                result = eye;
                /* result = vector * rows, divided by w */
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
                p2PutVector4(cursor, eye, 1.0f);
            } else {
                p2PutQuad(cursor, light->eyePosition);
            }
            if (!linearAttenuation) {
                p2PutQuad(cursor, light->ambient);
            }
            *(__int128 *)cursor = *(__int128 *)light->diffuse;
            cursor[3] = linearAttenuation ? light->attenuation[1] : light->diffuse[3];
            cursor += 4;
        }
    }
    if (p2LightState.useLocalProgram[P2_LOCAL_INFINITE_PROGRAM]) {
        p2WriteDirectionalLightColors(&cursor, (char)colorIsAmbient);
    }
    return cursor;
}

/* Writes the directional lights' rows at the cursor and one colour record per directional slot: the light's
 * diffuse scaled by the material's, or the light's own when the vertex colour is the diffuse. When the vertex
 * colour is the ambient, the lights' summed ambient goes between them. */
void p2WriteDirectionalLightColors(float **cursor, char colorIsAmbient) {
    int i;
    int colorMaterial = p2ProgramHas(p2CurrentProgram, P2_CAP_COLOUR_MATERIAL);
    bool colorIsDiffuse = p2ColourIsDiffuse();
    p2Material *material = p2Materials[0];

    p2WriteDirectionalLights((float (*)[4])*cursor);
    *cursor += P2_DIRECTIONAL_ROWS * 4;
    float *ambient = *cursor;
    if (colorMaterial && colorIsAmbient) {
        asm volatile {
            vmulx.xyzw vf1, vf0, vf0x
            sqc2 vf1, 0(ambient)
        }
        *cursor += 4;
    }
    for (i = 0; i < P2_INFINITE_PROGRAM_LIGHTS; i++) {
        p2Light *light = p2Lights[p2DirectionalLights[i]];
        float *materialDiffuse = material->diffuse;
        if (light != 0 && i < p2DirectionalLightCount) {
            if (colorMaterial && colorIsDiffuse) {
                *(*(__int128 **)cursor)++ = *(__int128 *)light->diffuse;
            } else {
                float *record = *cursor;
                float *diffuse = light->diffuse;
                float full = P2_COLOUR_ONE;
                float half = P2_ALPHA_ONE;
                int fullBits;
                int halfBits;
                /* xyz = 255 * materialDiffuse * diffuse, w = 128 * materialDiffuse.w */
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
                /* ambient += lightAmbient */
                asm volatile {
                    lqc2 vf1, 0(ambient)
                    lqc2 vf2, 0(lightAmbient)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(ambient)
                }
            }
        } else {
            float *record = *cursor;
            float half = P2_ALPHA_ONE;
            int halfBits;
            /* xyz = 0, w = 128 * materialDiffuse.w */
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
    if ((((unsigned int)dst | (unsigned int)src) & 0xF) == 0) {
        __asm__("lq $6, 0(%1)\n\t"
                "lq $7, 16(%1)\n\t"
                "sq $6, 0(%0)\n\t"
                "sq $7, 16(%0)\n\t"
                "lq $6, 32(%1)\n\t"
                "lq $7, 48(%1)\n\t"
                "sq $6, 32(%0)\n\t"
                "sq $7, 48(%0)"
                : : "r"(dst), "r"(src) : "$6", "$7", "memory");
    } else {
        for (int i = 0; i < 16; i++) {
            *dst++ = *src++;
        }
    }
}

/* p2MatricesChanged, as far as the places that set it show: what follows from a matrix sent since. A normal matrix that is
 * sent itself takes its two bits off again. Why it has two is not known. */
enum {
    P2_CHANGED_NORMAL = 0x3,
    P2_CHANGED_PROJECTION = 0x4,
    P2_CHANGED_TEXTURE = 0x8
};

/* Sends a matrix to its place in VU1 memory (p2MatrixAddresses). The projection's x and y are made smaller by the
 * viewport scale, which is how many times the screen the clip volume is wide, so that clipping leaves what the GS cuts
 * off by itself. Lighting keeps the model-view and the normal matrix, and a new model-view matrix sends the lights
 * again, as they are brought into the object's space with it. Nothing reads p2MatricesChanged. */
void p2SetMatrix(int slot, const float *matrix) {
    p2PacketQuad *packet = (p2PacketQuad *)p2DmaCurrentPacket[P2_DMA_VIF1]->cursor;
    p2MatrixUnpack.immediate = p2MatrixAddresses[slot];
    packet->tag = p2MatrixTag;
    packet++;
    packet->code[0] = p2MatrixMark;
    packet->code[1] = p2MatrixFlush;
    packet->code[2] = p2MatrixNop;
    packet->code[3] = p2MatrixUnpack;
    packet++;
    p2CopyMatrix(packet->real, matrix);
    if (slot == P2_MATRIX_PROJECTION) {
        float scale = 1.0f / p2ViewportScale;
        packet->real[0] *= scale;
        packet[1].real[0] *= scale;
        packet[2].real[0] *= scale;
        packet[3].real[0] *= scale;
        packet->real[1] *= scale;
        packet[1].real[1] *= scale;
        packet[2].real[1] *= scale;
        packet[3].real[1] *= scale;
    }
    packet += 4;
    p2EndVif1Write(packet->word);
    switch (slot) {
    case P2_MATRIX_MODEL_VIEW:
        p2MatricesChanged |= P2_CHANGED_NORMAL | P2_CHANGED_PROJECTION | P2_CHANGED_TEXTURE;
        p2CopyMatrix(p2LightMatrix, matrix);
        p2AppendLightingPacket(P2_LIGHTING_AFTER_MATRIX);
        break;
    case P2_MATRIX_PROJECTION:
        p2MatricesChanged |= P2_CHANGED_PROJECTION;
        break;
    case P2_MATRIX_TEXTURE:
        p2MatricesChanged |= P2_CHANGED_TEXTURE;
        break;
    case P2_MATRIX_TEXGEN:
        p2MatricesChanged |= P2_CHANGED_TEXTURE;
        break;
    case P2_MATRIX_NORMAL:
        p2CopyMatrix(p2NormalMatrix, matrix);
        p2MatricesChanged &= ~P2_CHANGED_NORMAL;
        break;
    }
    p2LightCalcPending = 1;
}

/* Works out the adjoint of a 4 x 4 matrix, which is its inverse times its determinant, and returns what is meant to be
 * the determinant. Each element is the determinant of the 3 x 3 matrix that is left without its row and column, by the
 * 2 x 2 determinants that several of them share.
 * A bug of the original: the elements have their signs already, but the sum at the end takes m1's and m3's term off
 * again. For a turn about z by 60 degrees it returns -0.5, not 1. p2InvertMatrix is wrong by that factor; its only user
 * divides the point it gets by w, which takes the factor out again unless the sum is 0. */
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
    float r12c03;
    float r23c23;
    float r12c02;
    float r23c03;
    float r23c13;
    float r23c02;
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
    float r23c12 = m9*m14 - m13*m10;
    adjoint[0] = m5*r23c23 - m6*r23c13 + m7*r23c12;
    r23c03 = m8*m15 - m12*m11;
    r23c02 = m8*m14 - m12*m10;
    adjoint[4] = -(m4*r23c23 - m6*r23c03 + m7*r23c02);
    float r23c01 = m8*m13 - m12*m9;
    adjoint[8] = m4*r23c13 - m5*r23c03 + m7*r23c01;
    adjoint[12] = -(m4*r23c12 - m5*r23c02 + m6*r23c01);
    adjoint[1] = -(m1*r23c23 - m2*r23c13 + m3*r23c12);
    adjoint[5] = m0*r23c23 - m2*r23c03 + m3*r23c02;
    adjoint[9] = -(m0*r23c13 - m1*r23c03 + m3*r23c01);
    adjoint[13] = m0*r23c12 - m1*r23c02 + m2*r23c01;
    float r13c13 = m5*m15 - m13*m7;
    float r13c23 = m6*m15 - m14*m7;
    float r13c12 = m5*m14 - m13*m6;
    adjoint[2] = m1*r13c23 - m2*r13c13 + m3*r13c12;
    float r13c03 = m4*m15 - m12*m7;
    float r13c02 = m4*m14 - m12*m6;
    adjoint[6] = -(m0*r13c23 - m2*r13c03 + m3*r13c02);
    float r13c01 = m4*m13 - m12*m5;
    adjoint[10] = m0*r13c13 - m1*r13c03 + m3*r13c01;
    adjoint[14] = -(m0*r13c12 - m1*r13c02 + m2*r13c01);
    float r12c13 = m5*m11 - m9*m7;
    float r12c23 = m6*m11 - m10*m7;
    float r12c12 = m5*m10 - m9*m6;
    adjoint[3] = -(m1*r12c23 - m2*r12c13 + m3*r12c12);
    r12c03 = m4*m11 - m8*m7;
    r12c02 = m4*m10 - m8*m6;
    adjoint[7] = m0*r12c23 - m2*r12c03 + m3*r12c02;
    float r12c01 = m4*m9 - m8*m5;
    adjoint[11] = -(m0*r12c13 - m1*r12c03 + m3*r12c01);
    adjoint[15] = m0*r12c12 - m1*r12c02 + m2*r12c01;
    return m0 * adjoint[0] - m1 * adjoint[4] + m2 * adjoint[8] - m3 * adjoint[12];
}

void p2InvertMatrix(const float *m, float *inverse) {
    float adjoint[16];
    float scale = 1.0f / p2AdjointMatrix(m, adjoint);

    for (int i = 0; i < 16; i++) {
        inverse[i] = scale * adjoint[i];
    }
}
