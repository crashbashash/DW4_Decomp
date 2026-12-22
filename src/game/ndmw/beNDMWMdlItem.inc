namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlItem::_Meta;
igMetaField *beNDMWMdlItem::k_viewerSIManager;
igMetaField *beNDMWMdlItem::k_lockRamList;

beNDMWMdlItem *beNDMWMdlItem::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMdlItem *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMdlItem::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWMdlItem::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlItem::retrieveVTablePointer()
{
    beNDMWMdlItem temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMdlItem::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMdlItem::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igViewerSceneInfoManager::arkRegister, igObjectList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrl::arkRegisterInternal,
        beModelCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWMdlItem",
        sizeof(beNDMWMdlItem),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWMdlItem::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_viewerSIManager", "_lockRamList" };
    static igMetaField **enumStorage[] = { &k_viewerSIManager, &k_lockRamList };
    static int offsets[] = { 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igViewerSceneInfoManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

