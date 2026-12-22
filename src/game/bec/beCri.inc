namespace Gap {
namespace Bec {

igMetaObject *beCri::_Meta;
igMetaField *beCri::k_system;
igMetaField *beCri::k_execDvdErr;
igMetaField *beCri::k_request;
igMetaField *beCri::k_hdBGM;
igMetaField *beCri::k_hdENV;
igMetaField *beCri::k_hdSEs;
igMetaField *beCri::k_infoList;
igMetaField *beCri::k_lsBinObjs;
igMetaField *beCri::k_baseVolume;
igMetaField *beCri::k_sndfVolume;
igMetaField *beCri::k_pauseOnetime;
igMetaField *beCri::k_dataType;

beCri *beCri::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beCri *)_Meta->createInstance(pool);
}

igMetaObject *beCri::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beCri::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCri::retrieveVTablePointer()
{
    beCri temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beCri::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCri::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSystem::arkRegister, beCriHandle::arkRegister, beCriHandleList::arkRegister, igInfoList::arkRegister, igObjectList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfoManager::arkRegisterInternal,
        igInfoManager::getClassMeta,
        getClassMetaSafe,
        "beCri",
        sizeof(beCri),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beCri::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_system", "_execDvdErr", "_request", "_hdBGM", "_hdENV", "_hdSEs", "_infoList", "_lsBinObjs", "_baseVolume", "_sndfVolume", "_pauseOnetime", "_dataType" };
    static igMetaField **enumStorage[] = { &k_system, &k_execDvdErr, &k_request, &k_hdBGM, &k_hdENV, &k_hdSEs, &k_infoList, &k_lsBinObjs, &k_baseVolume, &k_sndfVolume, &k_pauseOnetime, &k_dataType };
    static int offsets[] = { 16, 20, 24, 32, 36, 40, 44, 48, 52, 56, 60, 64 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 12);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beSystem::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beCriHandle::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = beCriHandle::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = beCriHandleList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

