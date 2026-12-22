namespace Gap {
namespace Gfx {

igMetaObject *igParticleArray::_Meta;
igMetaField *igParticleArray::k_particleFormat;
igMetaField *igParticleArray::k_maxNum;
igMetaField *igParticleArray::k_arrayIndex;
igMetaField *igParticleArray::k_particleLifeStart;
igMetaField *igParticleArray::k_particleLifeEnd;
igMetaField *igParticleArray::k_currentTime;
igMetaField *igParticleArray::k_particleDataSize;
igMetaField *igParticleArray::k_particleArray;
igMetaField *igParticleArray::k_internalVertexArray;
igMetaField *igParticleArray::k_context;
igMetaField *igParticleArray::k_pointSpriteInterface;
igMetaField *igParticleArray::k_particleOffset;
igMetaField *igParticleArray::k_particleNum;
igMetaField *igParticleArray::k_primLengthArrayNum;
igMetaField *igParticleArray::k_primLengthArrayOffset;
igMetaField *igParticleArray::k_primLengthArray;
igMetaField *igParticleArray::k_setConstant;
igMetaField *igParticleArray::k_configured;
igMetaField *igParticleArray::k_updateFunction;
igMetaField *igParticleArray::k_timeControlState;
igMetaField *igParticleArray::k_particleLifetimeEndOffset;
igMetaField *igParticleArray::k_aliveParticleNum;
}
}

static const char *g_igParticleArray_particleArrayLifeControlNames[] = {
    "IG_GFX_PARTICLE_ARRAY_NONE", "IG_GFX_PARTICLE_ARRAY_LOOP", "IG_GFX_PARTICLE_ARRAY_START_END",
};

static int g_igParticleArray_particleArrayLifeControlValues[] = {
    0, 1, 2,
};

igMetaEnum *g_igParticleArray_particleArrayLifeControlMetaEnum;

int IG_GFX_PARTICLE_ARRAY_LIFE_CONTROL_GetMetaEnum(void) {
    if (g_igParticleArray_particleArrayLifeControlMetaEnum == 0) {
        g_igParticleArray_particleArrayLifeControlMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("IG_GFX_PARTICLE_ARRAY_LIFE_CONTROL", g_igParticleArray_particleArrayLifeControlNames, g_igParticleArray_particleArrayLifeControlValues, 3);
    }
    return (int)g_igParticleArray_particleArrayLifeControlMetaEnum;
}

namespace Gap {
namespace Gfx {

igMetaObject *igParticleArray::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igParticleArray::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igParticleArray::retrieveVTablePointer()
{
    igParticleArray temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igParticleArray::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igParticleArray::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gfx::igParticleFormat::arkRegister, Gap::Gfx::igVertexArray::arkRegister, Gap::Gfx::igVisualContext::arkRegister, Gap::Gfx::igPointSpriteExt::arkRegister, Gap::Gfx::igPrimLengthArray::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igParticleArray",
        sizeof(igParticleArray),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igParticleArray::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_particleFormat", "_maxNum", "_arrayIndex", "_particleLifeStart", "_particleLifeEnd", "_currentTime", "_particleDataSize", "_particleArray", "_internalVertexArray", "_context", "_pointSpriteInterface", "_particleOffset", "_particleNum", "_primLengthArrayNum", "_primLengthArrayOffset", "_primLengthArray", "_setConstant", "_configured", "_updateFunction", "_timeControlState", "_particleLifetimeEndOffset", "_aliveParticleNum" };
    static igMetaField **enumStorage[] = { &k_particleFormat, &k_maxNum, &k_arrayIndex, &k_particleLifeStart, &k_particleLifeEnd, &k_currentTime, &k_particleDataSize, &k_particleArray, &k_internalVertexArray, &k_context, &k_pointSpriteInterface, &k_particleOffset, &k_particleNum, &k_primLengthArrayNum, &k_primLengthArrayOffset, &k_primLengthArray, &k_setConstant, &k_configured, &k_updateFunction, &k_timeControlState, &k_particleLifetimeEndOffset, &k_aliveParticleNum };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 73, 76, 80, 84, 88 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 22);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gfx::igParticleFormat::getClassTypeLazy();
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(1.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_persistent = 0;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_memType = (int)Gap::Core::igFloatMetaField::getMetaField();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Gfx::igVertexArray::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)Gap::Gfx::igVisualContext::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->_metaObject = (int)Gap::Gfx::igPointSpriteExt::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 15);
        metaField->_metaObject = (int)Gap::Gfx::igPrimLengthArray::getClassTypeLazy();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 16);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 17);
        metaField->_persistent = 0;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 18);
        metaField->_persistent = 0;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 19);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_GFX_PARTICLE_ARRAY_LIFE_CONTROL_GetMetaEnum;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 21);
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_abstractProxy = (void (*)())Gap::Gfx::igPsx2ParticleArray::getClassMetaSafe;
}
}
}
