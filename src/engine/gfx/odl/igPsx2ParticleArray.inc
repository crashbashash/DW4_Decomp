namespace Gap {
namespace Gfx {

igMetaObject *igPsx2ParticleArray::_Meta;
igMetaField *igPsx2ParticleArray::k_hardwareSupport;
igMetaField *igPsx2ParticleArray::k_currentEditIndex;
igMetaField *igPsx2ParticleArray::k_ps2ParticleFormat;
igMetaField *igPsx2ParticleArray::k_bSynchronize;
igMetaField *igPsx2ParticleArray::k_lSequence;

igMetaObject *igPsx2ParticleArray::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2ParticleArray::retrieveVTablePointer()
{
    igPsx2ParticleArray temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2ParticleArray::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2ParticleArray::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gfx::igParticleArray::arkRegisterInternal,
        Gap::Gfx::igParticleArray::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2ParticleArray",
        sizeof(igPsx2ParticleArray),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPsx2ParticleArray::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_hardwareSupport", "_currentEditIndex", "_ps2ParticleFormat", "_bSynchronize", "_lSequence" };
    static igMetaField **enumStorage[] = { &k_hardwareSupport, &k_currentEditIndex, &k_ps2ParticleFormat, &k_bSynchronize, &k_lSequence };
    static int offsets[] = { 92, 96, 100, 104, 112 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 5);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_persistent = 0;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_persistent = 0;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(1);
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_writeProxy = (void (*)())Gap::Gfx::igParticleArray::getClassMetaSafe;
}
}
}
