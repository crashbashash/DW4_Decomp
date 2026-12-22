namespace Gap {
namespace Bec {

igMetaEnum *ParticleInfo::IG_PARTICLE_TIME_TYPE_Meta;
static const char *g_ParticleInfo_particleTimeTypeNames[] = {
    "IG_PARTICLE_TIME_NORMAL", "IG_PARTICLE_TIME_LOOP", "IG_PARTICLE_TIME_CONTINUOUS",
};
static int g_ParticleInfo_particleTimeTypeValues[] = {
    0, 1, 2,
};

igMetaEnum *ParticleInfo::getIG_PARTICLE_TIME_TYPEMetaEnum() {
    if (IG_PARTICLE_TIME_TYPE_Meta == 0) {
        IG_PARTICLE_TIME_TYPE_Meta = igMetaEnum::createMetaEnum("IG_PARTICLE_TIME_TYPE", g_ParticleInfo_particleTimeTypeNames, g_ParticleInfo_particleTimeTypeValues, 3);
    }
    return IG_PARTICLE_TIME_TYPE_Meta;
}

igMetaEnum *ParticleInfo::IG_PARTICLE_ALPHA_FUNCTION_Meta;
static const char *g_ParticleInfo_particleAlphaFunctionNames[] = {
    "IG_PARTICLE_ALPHA_BLEND", "IG_PARTICLE_ALPHA_ADDITIVE",
};
static int g_ParticleInfo_particleAlphaFunctionValues[] = {
    0, 1,
};

igMetaEnum *ParticleInfo::getIG_PARTICLE_ALPHA_FUNCTIONMetaEnum() {
    if (IG_PARTICLE_ALPHA_FUNCTION_Meta == 0) {
        IG_PARTICLE_ALPHA_FUNCTION_Meta = igMetaEnum::createMetaEnum("IG_PARTICLE_ALPHA_FUNCTION", g_ParticleInfo_particleAlphaFunctionNames, g_ParticleInfo_particleAlphaFunctionValues, 2);
    }
    return IG_PARTICLE_ALPHA_FUNCTION_Meta;
}

igMetaEnum *ParticleInfo::IG_PARTICLE_ALPHA_TYPE_Meta;
static const char *g_ParticleInfo_particleAlphaTypeNames[] = {
    "IG_PARTICLE_ALPHA_NONE", "IG_PARTICLE_ALPHA_1BIT", "IG_PARTICLE_ALPHA_FULL",
};
static int g_ParticleInfo_particleAlphaTypeValues[] = {
    0, 1, 2,
};

igMetaEnum *ParticleInfo::getIG_PARTICLE_ALPHA_TYPEMetaEnum() {
    if (IG_PARTICLE_ALPHA_TYPE_Meta == 0) {
        IG_PARTICLE_ALPHA_TYPE_Meta = igMetaEnum::createMetaEnum("IG_PARTICLE_ALPHA_TYPE", g_ParticleInfo_particleAlphaTypeNames, g_ParticleInfo_particleAlphaTypeValues, 3);
    }
    return IG_PARTICLE_ALPHA_TYPE_Meta;
}

igMetaEnum *ParticleInfo::IG_PARTICLE_EMITTER_TYPE_Meta;
static const char *g_ParticleInfo_particleEmitterTypeNames[] = {
    "IG_PARTICLE_EMITTER_RECTANGLE", "IG_PARTICLE_EMITTER_SPHERE", "IG_PARTICLE_EMITTER_XY_CYLINDER", "IG_PARTICLE_EMITTER_XZ_CYLINDER",
    "IG_PARTICLE_EMITTER_YZ_CYLINDER",
};
static int g_ParticleInfo_particleEmitterTypeValues[] = {
    0, 1, 2, 3, 4,
};

igMetaEnum *ParticleInfo::getIG_PARTICLE_EMITTER_TYPEMetaEnum() {
    if (IG_PARTICLE_EMITTER_TYPE_Meta == 0) {
        IG_PARTICLE_EMITTER_TYPE_Meta = igMetaEnum::createMetaEnum("IG_PARTICLE_EMITTER_TYPE", g_ParticleInfo_particleEmitterTypeNames, g_ParticleInfo_particleEmitterTypeValues, 5);
    }
    return IG_PARTICLE_EMITTER_TYPE_Meta;
}

igMetaObject *ParticleInfo::_Meta;
igMetaField *ParticleInfo::k_points;
igMetaField *ParticleInfo::k_numControls;
igMetaField *ParticleInfo::k_lifetime;
igMetaField *ParticleInfo::k_count;
igMetaField *ParticleInfo::k_texture;
igMetaField *ParticleInfo::k_alphaType;
igMetaField *ParticleInfo::k_alphaFunction;
igMetaField *ParticleInfo::k_sizeLock;
igMetaField *ParticleInfo::k_sizeWorld;
igMetaField *ParticleInfo::k_timeType;
igMetaField *ParticleInfo::k_particleScene;
igMetaField *ParticleInfo::k_shape;
igMetaField *ParticleInfo::k_maximize;
igMetaField *ParticleInfo::k_xImageCount;
igMetaField *ParticleInfo::k_yImageCount;
igMetaField *ParticleInfo::k_resizeCurves;
igMetaField *ParticleInfo::k_startOffset;
igMetaField *ParticleInfo::k_geometry;

igMetaObject *ParticleInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *ParticleInfo::retrieveVTablePointer()
{
    ParticleInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void ParticleInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *ParticleInfo::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gfx::igImage::arkRegister, Gap::Sg::igGeometry::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igSceneInfo::arkRegisterInternal,
        Gap::Sg::igSceneInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "ParticleInfo",
        sizeof(ParticleInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void ParticleInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igFloatArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_points", "_numControls", "_lifetime", "_count", "_texture", "_alphaType", "_alphaFunction", "_sizeLock", "_sizeWorld", "_timeType", "_particleScene", "_shape", "_maximize", "_xImageCount", "_yImageCount", "_resizeCurves", "_startOffset", "_geometry" };
    static igMetaField **enumStorage[] = { &k_points, &k_numControls, &k_lifetime, &k_count, &k_texture, &k_alphaType, &k_alphaFunction, &k_sizeLock, &k_sizeWorld, &k_timeType, &k_particleScene, &k_shape, &k_maximize, &k_xImageCount, &k_yImageCount, &k_resizeCurves, &k_startOffset, &k_geometry };
    static int offsets[] = { 64, 832, 960, 964, 968, 972, 976, 980, 981, 984, 988, 992, 996, 1000, 1004, 1008, 1012, 1016 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 18);
    {
        igFloatArrayMetaField *metaField = (igFloatArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_num = 192;
        metaField->_resetMethod = 3;
    }
    {
        igIntArrayMetaField *metaField = (igIntArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_num = 32;
        metaField->_resetMethod = 3;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(10.0f);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(10);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Gfx::igImage::getClassTypeLazy();
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Bec::ParticleInfo::getIG_PARTICLE_ALPHA_TYPEMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Bec::ParticleInfo::getIG_PARTICLE_ALPHA_FUNCTIONMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Bec::ParticleInfo::getIG_PARTICLE_TIME_TYPEMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Bec::ParticleInfo::getIG_PARTICLE_EMITTER_TYPEMetaEnum;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 13);
        metaField->setDefault(1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 14);
        metaField->setDefault(1);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 16);
        metaField->setDefault(0.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 17);
        metaField->_metaObject = (int)Gap::Sg::igGeometry::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
