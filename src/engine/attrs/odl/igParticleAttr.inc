namespace Gap {
namespace Attrs {

igMetaObject *igParticleAttr::_Meta;
igMetaField *igParticleAttr::k_bUseCurrentTime;
igMetaField *igParticleAttr::k_particleArray;
igMetaField *igParticleAttr::k_particleNum;
igMetaField *igParticleAttr::k_particleOffset;
igMetaField *igParticleAttr::k_startTime;
igMetaField *igParticleAttr::k_time;
igMetaField *igParticleAttr::k_offset;

igMetaObject *igParticleAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igParticleAttr::retrieveVTablePointer()
{
    igParticleAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igParticleAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igParticleAttr::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igParticleArray::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igParticleAttr",
        sizeof(igParticleAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igParticleAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_bUseCurrentTime", "_particleArray", "_particleNum", "_particleOffset", "_startTime", "_time", "_offset" };
    static igMetaField **enumStorage[] = { &k_bUseCurrentTime, &k_particleArray, &k_particleNum, &k_particleOffset, &k_startTime, &k_time, &k_offset };
    static int offsets[] = { 12, 16, 20, 24, 32, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igParticleArray::getClassTypeLazy();
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
