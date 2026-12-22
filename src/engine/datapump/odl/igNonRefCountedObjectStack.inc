namespace Gap {
namespace Utils {

igMetaObject *igNonRefCountedObjectStack::_Meta;
igMetaField *igNonRefCountedObjectStack::k_data;

igMetaObject *igNonRefCountedObjectStack::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNonRefCountedObjectStack::retrieveVTablePointer()
{
    igNonRefCountedObjectStack temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igNonRefCountedObjectStack::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNonRefCountedObjectStack::arkRegisterInternal()
{
    DataPumpLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igNonRefCountedObjectStack",
        sizeof(igNonRefCountedObjectStack),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igNonRefCountedObjectStack::arkRegisterInitialize()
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
