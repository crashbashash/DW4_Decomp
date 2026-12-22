namespace Gap {
namespace Math {

igMetaObject *igVec2fList::_Meta;
igMetaField *igVec2fList::k_data;

igVec2fList *igVec2fList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVec2fList *)_Meta->createInstance(pool);
}

igMetaObject *igVec2fList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVec2fList::retrieveVTablePointer()
{
    igVec2fList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVec2fList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVec2fList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igVec2fList",
        sizeof(igVec2fList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igVec2fList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igVec2fMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}
