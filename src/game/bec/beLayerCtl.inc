namespace Gap {
namespace Bec {

igMetaObject *beLayerCtl::_Meta;
igMetaField *beLayerCtl::k_isOrdered;
igMetaField *beLayerCtl::k_layerSwt;

beLayerCtl *beLayerCtl::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beLayerCtl *)_Meta->createInstance(pool);
}

igMetaObject *beLayerCtl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beLayerCtl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLayerCtl::retrieveVTablePointer()
{
    beLayerCtl temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beLayerCtl::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLayerCtl::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igSwitch::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beLayerCtl",
        sizeof(beLayerCtl),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beLayerCtl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_isOrdered", "_layerSwt" };
    static igMetaField **enumStorage[] = { &k_isOrdered, &k_layerSwt };
    static int offsets[] = { 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igSwitch::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

