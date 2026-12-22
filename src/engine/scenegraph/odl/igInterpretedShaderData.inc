namespace Gap {
namespace Sg {

igMetaObject *igInterpretedShaderData::_Meta;
igMetaField *igInterpretedShaderData::k_factory;
igMetaField *igInterpretedShaderData::k_objectMappings;

igMetaObject *igInterpretedShaderData::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igInterpretedShaderData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igInterpretedShaderData::retrieveVTablePointer()
{
    igInterpretedShaderData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igInterpretedShaderData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igInterpretedShaderData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igShaderFactory::arkRegister, igObjectStringMap::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igTransientShaderData::arkRegisterInternal,
        igTransientShaderData::getClassMeta,
        getClassMetaSafe,
        "igInterpretedShaderData",
        sizeof(igInterpretedShaderData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igInterpretedShaderData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_factory", "_objectMappings" };
    static igMetaField **enumStorage[] = { &k_factory, &k_objectMappings };
    static int offsets[] = { 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igShaderFactory::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igObjectStringMap::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
