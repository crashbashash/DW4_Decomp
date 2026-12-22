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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2ParticleArray::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2ParticleArray::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igParticleArray::arkRegisterInternal,
        igParticleArray::getClassMeta,
        getClassMetaSafe,
        "igPsx2ParticleArray",
        sizeof(igPsx2ParticleArray),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPsx2ParticleArray::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_hardwareSupport", "_currentEditIndex", "_ps2ParticleFormat", "_bSynchronize", "_lSequence" };
    static igMetaField **enumStorage[] = { &k_hardwareSupport, &k_currentEditIndex, &k_ps2ParticleFormat, &k_bSynchronize, &k_lSequence };
    static int offsets[] = { 92, 96, 100, 104, 112 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_persistent = 0;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_persistent = 0;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1);
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_writeProxy = igParticleArray::getClassMetaSafe;
}
}
}
