namespace Gap {
namespace Bec {

igMetaObject *beNDMWSaveCtrl::_Meta;
igMetaField *beNDMWSaveCtrl::k_padManager;

beNDMWSaveCtrl *beNDMWSaveCtrl::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWSaveCtrl *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWSaveCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWSaveCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWSaveCtrl::retrieveVTablePointer()
{
    beNDMWSaveCtrl temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWSaveCtrl::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWSaveCtrl::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { bePadManager::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beNDMWSaveCtrl",
        sizeof(beNDMWSaveCtrl),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWSaveCtrl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_padManager" };
    static igMetaField **enumStorage[] = { &k_padManager };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = bePadManager::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

