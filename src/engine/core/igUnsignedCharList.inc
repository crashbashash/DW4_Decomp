namespace Gap {
namespace Core {

igMetaObject *igUnsignedCharList::_Meta;
igMetaField *igUnsignedCharList::k_data;

igUnsignedCharList *igUnsignedCharList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igUnsignedCharList *)_Meta->createInstance(pool);
}

igMetaObject *igUnsignedCharList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igUnsignedCharList::retrieveVTablePointer()
{
    igUnsignedCharList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igUnsignedCharList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igUnsignedCharList::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igUnsignedCharList",
        sizeof(igUnsignedCharList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igUnsignedCharList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}

