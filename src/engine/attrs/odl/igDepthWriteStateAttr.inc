namespace Gap {
namespace Attrs {

igMetaObject *igDepthWriteStateAttr::_Meta;
igMetaField *igDepthWriteStateAttr::k_enabled;

igMetaObject *igDepthWriteStateAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igDepthWriteStateAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDepthWriteStateAttr::retrieveVTablePointer()
{
    igDepthWriteStateAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDepthWriteStateAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDepthWriteStateAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igDepthWriteStateAttr",
        sizeof(igDepthWriteStateAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igDepthWriteStateAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_enabled" };
    static igMetaField **enumStorage[] = { &k_enabled };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
