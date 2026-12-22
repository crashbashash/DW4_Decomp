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

namespace Gap {
namespace Gfx {

igMetaObject *igParticleFormat::_Meta;
igMetaField *igParticleFormat::k_position;
igMetaField *igParticleFormat::k_color;
igMetaField *igParticleFormat::k_width;
igMetaField *igParticleFormat::k_height;
igMetaField *igParticleFormat::k_textureCoord;
igMetaField *igParticleFormat::k_primType;
igMetaField *igParticleFormat::k_spriteType;
igMetaField *igParticleFormat::k_spriteSpace;
igMetaField *igParticleFormat::k_rotation;
igMetaField *igParticleFormat::k_lifetime;

igParticleFormat *igParticleFormat::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igParticleFormat *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igParticleFormat::getClassTypeLazy() {
    if (_Meta == 0) {
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    }
    return _Meta;
}

igMetaObject *igParticleFormat::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igParticleFormat::retrieveVTablePointer()
{
    igParticleFormat temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igParticleFormat::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igParticleFormat::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igParticleFormat",
        sizeof(igParticleFormat),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

static int g_igParticleFormat_spriteTypeDefault = 1;

namespace Gap {
namespace Gfx {

void igParticleFormat::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool };
    static const char *names[] = { "_position", "_color", "_width", "_height", "_textureCoord", "_primType", "_spriteType", "_spriteSpace", "_rotation", "_lifetime" };
    static igMetaField **enumStorage[] = { &k_position, &k_color, &k_width, &k_height, &k_textureCoord, &k_primType, &k_spriteType, &k_spriteSpace, &k_rotation, &k_lifetime };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 10);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_PARTICLE_COORD_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_PARTICLE_COORD_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_PARTICLE_COORD_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_PARTICLE_COORD_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_PARTICLE_COORD_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_DRAW_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(1);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_SPRITE_TYPE_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_SPRITE_SIZE_SPACE_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_PARTICLE_COORD_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_PARTICLE_COORD_GetMetaEnum;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

static const char *g_igParticleFormat_textureArgumentNames[] = {
    "IG_MULTITEXTURE_ARGUMENT_PREV_STAGE_OUTPUT", "IG_MULTITEXTURE_ARGUMENT_DIFFUSE", "IG_MULTITEXTURE_ARGUMENT_SPECULAR", "IG_MULTITEXTURE_ARGUMENT_TEXTURE",
};

static int g_igParticleFormat_textureArgumentValues[] = {
    0, 1, 2, 3,
};

igMetaEnum *g_igParticleFormat_textureArgumentMetaEnum;

int TEXTURE_ARGUMENT_GetMetaEnum(void) {
    if (g_igParticleFormat_textureArgumentMetaEnum == 0) {
        g_igParticleFormat_textureArgumentMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("TEXTURE_ARGUMENT", g_igParticleFormat_textureArgumentNames, g_igParticleFormat_textureArgumentValues, 4);
    }
    return (int)g_igParticleFormat_textureArgumentMetaEnum;
}

static const char *g_igParticleFormat_textureStageTypeNames[] = {
    "IG_MULTITEXTURE_STAGE_DISABLE", "IG_MULTITEXTURE_STAGE_COMBINE1", "IG_MULTITEXTURE_STAGE_COMBINE2",
};

static int g_igParticleFormat_textureStageTypeValues[] = {
    0, 1, 2,
};

igMetaEnum *g_igParticleFormat_textureStageTypeMetaEnum;

int TEXTURE_STAGE_TYPE_GetMetaEnum(void) {
    if (g_igParticleFormat_textureStageTypeMetaEnum == 0) {
        g_igParticleFormat_textureStageTypeMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("TEXTURE_STAGE_TYPE", g_igParticleFormat_textureStageTypeNames, g_igParticleFormat_textureStageTypeValues, 3);
    }
    return (int)g_igParticleFormat_textureStageTypeMetaEnum;
}

static const char *g_igParticleFormat_textureFunctionTypeNames[] = {
    "IG_MULTITEXTURE_FUNCTION_TYPE_COLOR", "IG_MULTITEXTURE_FUNCTION_TYPE_ALPHA", "IG_MULTITEXTURE_FUNCTION_TYPE_COLOR_AND_ALPHA",
};

static int g_igParticleFormat_textureFunctionTypeValues[] = {
    0, 1, 2,
};

igMetaEnum *g_igParticleFormat_textureFunctionTypeMetaEnum;
