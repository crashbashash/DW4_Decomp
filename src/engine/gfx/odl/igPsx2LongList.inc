namespace Gap {
namespace Gfx {

igPsx2LongList *igPsx2LongList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igPsx2LongList *)_Meta->createInstance(pool);
}

igMetaObject *igPsx2LongList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igPsx2LongList::_Meta;

igMetaObject *igPsx2LongList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2LongList::retrieveVTablePointer()
{
    igPsx2LongList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2LongList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2LongList::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igPsx2LongList",
        sizeof(igPsx2LongList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

igMetaField *igPsx2LongList::k_data;

void igPsx2LongList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igLongMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}
