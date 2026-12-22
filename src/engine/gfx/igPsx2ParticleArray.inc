namespace Gap {
namespace Gfx {

igMetaObject *igPsx2ParticleArray::_Meta;
igMetaField *igPsx2ParticleArray::k_hardwareSupport;
igMetaField *igPsx2ParticleArray::k_currentEditIndex;
igMetaField *igPsx2ParticleArray::k_ps2ParticleFormat;
igMetaField *igPsx2ParticleArray::k_bSynchronize;
igMetaField *igPsx2ParticleArray::k_lSequence;
}
}

static const char *g_igPsx2ParticleArray_particleCoordNames[] = {
    "IG_GFX_PARTICLE_COORD_NONE", "IG_GFX_PARTICLE_COORD_CONSTANT", "IG_GFX_PARTICLE_COORD_LINEAR", "IG_GFX_PARTICLE_COORD_QUADRATIC",
};
static int g_igPsx2ParticleArray_particleCoordValues[] = {
    0, 1, 2, 3,
};
igMetaEnum *g_igPsx2ParticleArray_particleCoordMetaEnum;

int IG_GFX_PARTICLE_COORD_GetMetaEnum(void) {
    if (g_igPsx2ParticleArray_particleCoordMetaEnum == 0) {
        g_igPsx2ParticleArray_particleCoordMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("IG_GFX_PARTICLE_COORD", g_igPsx2ParticleArray_particleCoordNames, g_igPsx2ParticleArray_particleCoordValues, 4);
    }
    return (int)g_igPsx2ParticleArray_particleCoordMetaEnum;
}

