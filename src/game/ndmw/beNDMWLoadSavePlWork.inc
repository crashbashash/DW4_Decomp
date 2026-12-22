namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadSavePlWork::_Meta;
igMetaField *beNDMWLoadSavePlWork::k_isEntry;
igMetaField *beNDMWLoadSavePlWork::k_isRdy;
igMetaField *beNDMWLoadSavePlWork::k_isClose;
igMetaField *beNDMWLoadSavePlWork::k_isCtrl;
igMetaField *beNDMWLoadSavePlWork::k_isCutConnect;
igMetaField *beNDMWLoadSavePlWork::k_utilReturn;
igMetaField *beNDMWLoadSavePlWork::k_utilNext;
igMetaField *beNDMWLoadSavePlWork::k_isHaveSaveData;
igMetaField *beNDMWLoadSavePlWork::k_haveSaveData;
igMetaField *beNDMWLoadSavePlWork::k_sysStat0;
igMetaField *beNDMWLoadSavePlWork::k_sysStat1;
igMetaField *beNDMWLoadSavePlWork::k_sysStat2;
igMetaField *beNDMWLoadSavePlWork::k_sysStat3;
igMetaField *beNDMWLoadSavePlWork::k_sysCount0;

beNDMWLoadSavePlWork *beNDMWLoadSavePlWork::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLoadSavePlWork *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWLoadSavePlWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadSavePlWork::retrieveVTablePointer()
{
    beNDMWLoadSavePlWork temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadSavePlWork::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadSavePlWork::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWLoadSlotPlayer::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadSavePlWork",
        sizeof(beNDMWLoadSavePlWork),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadSavePlWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isEntry", "_isRdy", "_isClose", "_isCtrl", "_isCutConnect", "_utilReturn", "_utilNext", "_isHaveSaveData", "_haveSaveData", "_sysStat0", "_sysStat1", "_sysStat2", "_sysStat3", "_sysCount0" };
    static igMetaField **enumStorage[] = { &k_isEntry, &k_isRdy, &k_isClose, &k_isCtrl, &k_isCutConnect, &k_utilReturn, &k_utilNext, &k_isHaveSaveData, &k_haveSaveData, &k_sysStat0, &k_sysStat1, &k_sysStat2, &k_sysStat3, &k_sysCount0 };
    static int offsets[] = { 12, 13, 14, 15, 16, 20, 24, 28, 32, 36, 40, 44, 48, 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 14);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = beNDMWLoadSlotPlayer::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

