namespace Gap {
namespace Core {

igMetaObject *igNonRefCountedObjectList::_Meta;
igMetaField *igNonRefCountedObjectList::k_data;

igMetaObject *igNonRefCountedObjectList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNonRefCountedObjectList::retrieveVTablePointer()
{
    igNonRefCountedObjectList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igNonRefCountedObjectList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNonRefCountedObjectList::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igNonRefCountedObjectList",
        sizeof(igNonRefCountedObjectList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igNonRefCountedObjectList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igObjectRefMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_refCounted = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}

