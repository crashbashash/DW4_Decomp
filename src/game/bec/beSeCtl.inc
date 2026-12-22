namespace Gap {
namespace Bec {

igMetaObject *beSeCtl::_Meta;
igMetaField *beSeCtl::k_sndMng;

beSeCtl *beSeCtl::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSeCtl *)_Meta->createInstance(pool);
}

igMetaObject *beSeCtl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSeCtl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSeCtl::retrieveVTablePointer()
{
    beSeCtl temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSeCtl::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSeCtl::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSound::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beSeCtl",
        sizeof(beSeCtl),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSeCtl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_sndMng" };
    static igMetaField **enumStorage[] = { &k_sndMng };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beSound::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

