namespace Gap {
namespace Bec {

igMetaObject *beNDMWPanelWaza::_Meta;
igMetaField *beNDMWPanelWaza::k_padManager;

beNDMWPanelWaza *beNDMWPanelWaza::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWPanelWaza *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWPanelWaza::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWPanelWaza::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWPanelWaza::retrieveVTablePointer()
{
    beNDMWPanelWaza temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWPanelWaza::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWPanelWaza::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { bePadManager::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beNDMWPanelWaza",
        sizeof(beNDMWPanelWaza),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWPanelWaza::arkRegisterInitialize()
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
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

