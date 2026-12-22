namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2::_Meta;
igMetaField *beNDMWLoadIntf2::k_padManager;
igMetaField *beNDMWLoadIntf2::k_system;
igMetaField *beNDMWLoadIntf2::k_kindHard;
igMetaField *beNDMWLoadIntf2::k_difficultMax;

beNDMWLoadIntf2 *beNDMWLoadIntf2::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWLoadIntf2::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWLoadIntf2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2::retrieveVTablePointer()
{
    beNDMWLoadIntf2 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadIntf2::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadIntf2::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { bePadManager::arkRegister, beSystem::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadIntf2",
        sizeof(beNDMWLoadIntf2),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadIntf2::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_padManager", "_system", "_kindHard", "_difficultMax" };
    static igMetaField **enumStorage[] = { &k_padManager, &k_system, &k_kindHard, &k_difficultMax };
    static int offsets[] = { 36, 32, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = bePadManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beSystem::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

