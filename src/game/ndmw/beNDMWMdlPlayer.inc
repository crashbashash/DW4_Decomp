namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlPlayer::_Meta;
igMetaField *beNDMWMdlPlayer::k_viewerSIManager;
igMetaField *beNDMWMdlPlayer::k_padManager;
igMetaField *beNDMWMdlPlayer::k_gameRam;

beNDMWMdlPlayer *beNDMWMdlPlayer::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMdlPlayer *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMdlPlayer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWMdlPlayer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlPlayer::retrieveVTablePointer()
{
    beNDMWMdlPlayer temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMdlPlayer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMdlPlayer::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igViewerSceneInfoManager::arkRegister, bePadManager::arkRegister, beNDMWGameRam::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWMdlPEBase::arkRegisterInternal,
        beNDMWMdlPEBase::getClassMeta,
        getClassMetaSafe,
        "beNDMWMdlPlayer",
        sizeof(beNDMWMdlPlayer),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}
}
}

namespace Gap {
namespace Bec {

void beNDMWMdlPlayer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_viewerSIManager", "_padManager", "_gameRam" };
    static igMetaField **enumStorage[] = { &k_viewerSIManager, &k_padManager, &k_gameRam };
    static int offsets[] = { 44, 48, 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igViewerSceneInfoManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = bePadManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beNDMWGameRam::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

