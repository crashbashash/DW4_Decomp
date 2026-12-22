namespace Gap {
namespace Core {

igMetaObject *igIntList::_Meta;
igMetaField *igIntList::k_data;

igIntList *igIntList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igIntList *)_Meta->createInstance(pool);
}

/* Created with allocation only when missing. */
igMetaObject *igIntList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igIntList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIntList::retrieveVTablePointer()
{
    igIntList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igIntList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igIntList::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igIntList",
        sizeof(igIntList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

static inline void releaseDataField(igMemoryRefMetaField *f) {
    f->release();
}

namespace Gap {
namespace Core {

void igIntList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igIntMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}

