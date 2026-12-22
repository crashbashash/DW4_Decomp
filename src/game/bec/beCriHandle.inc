namespace Gap {
namespace Bec {

igMetaObject *beCriHandle::_Meta;
igMetaField *beCriHandle::k_audio;
igMetaField *beCriHandle::k_volume;
igMetaField *beCriHandle::k_playID;
igMetaField *beCriHandle::k_type;
igMetaField *beCriHandle::k_priority;

beCriHandle *beCriHandle::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beCriHandle *)_Meta->createInstance(pool);
}

igMetaObject *beCriHandle::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beCriHandle::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCriHandle::retrieveVTablePointer()
{
    beCriHandle temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beCriHandle::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCriHandle::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beCriAudio::arkRegister, beCriVolume::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beCriHandle",
        sizeof(beCriHandle),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beCriHandle::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool };
    static const char *names[] = { "_audio", "_volume", "_playID", "_type", "_priority" };
    static igMetaField **enumStorage[] = { &k_audio, &k_volume, &k_playID, &k_type, &k_priority };
    static int offsets[] = { 12, 16, 24, 32, 34 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beCriAudio::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beCriVolume::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

