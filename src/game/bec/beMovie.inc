namespace Gap {
namespace Bec {

igMetaObject *beMovie::_Meta;
igMetaField *beMovie::k_movie;
igMetaField *beMovie::k_playingName;

beMovie *beMovie::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beMovie *)_Meta->createInstance(pool);
}

igMetaObject *beMovie::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beMovie::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMovie::retrieveVTablePointer()
{
    beMovie temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMovie::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMovie::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { Gap::igMovieManager::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beMovie",
        sizeof(beMovie),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMovie::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_movie", "_playingName" };
    static igMetaField **enumStorage[] = { &k_movie, &k_playingName };
    static int offsets[] = { 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = Gap::igMovieManager::getClassTypeLazy();
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(0);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

