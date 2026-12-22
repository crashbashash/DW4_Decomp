namespace Gap {
namespace Math {

igMetaObject *igVec4ucList::_Meta;
igMetaField *igVec4ucList::k_data;

igVec4ucList *igVec4ucList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVec4ucList *)_Meta->createInstance(pool);
}

igMetaObject *igVec4ucList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVec4ucList::retrieveVTablePointer()
{
    igVec4ucList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVec4ucList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVec4ucList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igVec4ucList",
        sizeof(igVec4ucList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igVec4ucList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igVec4ucMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}
