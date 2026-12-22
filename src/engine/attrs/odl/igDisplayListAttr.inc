namespace Gap {
namespace Attrs {

igMetaObject *igDisplayListAttr::_Meta;
igMetaField *igDisplayListAttr::k_contents;

igMetaObject *igDisplayListAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igDisplayListAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDisplayListAttr::retrieveVTablePointer()
{
    igDisplayListAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDisplayListAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDisplayListAttr::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNonRefCountedAttrList::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igAttr::arkRegisterInternal,
        igAttr::getClassMeta,
        getClassMetaSafe,
        "igDisplayListAttr",
        sizeof(igDisplayListAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igDisplayListAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_contents" };
    static igMetaField **enumStorage[] = { &k_contents };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNonRefCountedAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
