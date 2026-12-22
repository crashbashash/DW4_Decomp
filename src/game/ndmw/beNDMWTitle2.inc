namespace Gap {
namespace Bec {

igMetaObject *beNDMWTitle2::_Meta;
igMetaField *beNDMWTitle2::k_padManager;
igMetaField *beNDMWTitle2::k_mcUtilCtrl;
igMetaField *beNDMWTitle2::k_isMakeFileOK;
igMetaField *beNDMWTitle2::k_select;

beNDMWTitle2 *beNDMWTitle2::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWTitle2 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWTitle2::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWTitle2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWTitle2::retrieveVTablePointer()
{
    beNDMWTitle2 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWTitle2::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWTitle2::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { bePadManager::arkRegister, beNDMWMcUtilCtrl::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beNDMWTitle2",
        sizeof(beNDMWTitle2),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWTitle2::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_padManager", "_mcUtilCtrl", "_isMakeFileOK", "_select" };
    static igMetaField **enumStorage[] = { &k_padManager, &k_mcUtilCtrl, &k_isMakeFileOK, &k_select };
    static int offsets[] = { 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = bePadManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beNDMWMcUtilCtrl::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

