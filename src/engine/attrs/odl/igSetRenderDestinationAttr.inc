namespace Gap {
namespace Attrs {

igMetaObject *igSetRenderDestinationAttr::_Meta;
igMetaField *igSetRenderDestinationAttr::k_pRDAttr;

igMetaObject *igSetRenderDestinationAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igSetRenderDestinationAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igSetRenderDestinationAttr::retrieveVTablePointer()
{
    igSetRenderDestinationAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igSetRenderDestinationAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igSetRenderDestinationAttr::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igRenderDestinationAttr::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igSetRenderDestinationAttr",
        sizeof(igSetRenderDestinationAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igSetRenderDestinationAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_pRDAttr" };
    static igMetaField **enumStorage[] = { &k_pRDAttr };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igRenderDestinationAttr::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
