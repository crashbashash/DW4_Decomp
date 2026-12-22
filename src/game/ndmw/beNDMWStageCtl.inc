namespace Gap {
namespace Bec {

igMetaObject *beNDMWStageCtl::_Meta;
igMetaField *beNDMWStageCtl::k_resetTrgTime;

beNDMWStageCtl *beNDMWStageCtl::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStageCtl *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStageCtl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWStageCtl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStageCtl::retrieveVTablePointer()
{
    beNDMWStageCtl temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStageCtl::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStageCtl::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beNDMWStageCtl",
        sizeof(beNDMWStageCtl),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWStageCtl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_resetTrgTime" };
    static igMetaField **enumStorage[] = { &k_resetTrgTime };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

