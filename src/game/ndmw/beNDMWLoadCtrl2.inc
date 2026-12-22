namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadCtrl2::_Meta;
igMetaField *beNDMWLoadCtrl2::k_padManager;
igMetaField *beNDMWLoadCtrl2::k_cameraMode;
igMetaField *beNDMWLoadCtrl2::k_lightMode;

beNDMWLoadCtrl2 *beNDMWLoadCtrl2::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLoadCtrl2 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWLoadCtrl2::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWLoadCtrl2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadCtrl2::retrieveVTablePointer()
{
    beNDMWLoadCtrl2 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadCtrl2::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadCtrl2::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { bePadManager::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadCtrl2",
        sizeof(beNDMWLoadCtrl2),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadCtrl2::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_padManager", "_cameraMode", "_lightMode" };
    static igMetaField **enumStorage[] = { &k_padManager, &k_cameraMode, &k_lightMode };
    static int offsets[] = { 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = bePadManager::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

