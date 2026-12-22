namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadSlotPlayer::_Meta;
igMetaField *beNDMWLoadSlotPlayer::k_connectNO;
igMetaField *beNDMWLoadSlotPlayer::k_saveDataList;
igMetaField *beNDMWLoadSlotPlayer::k_accessPlList;

beNDMWLoadSlotPlayer *beNDMWLoadSlotPlayer::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLoadSlotPlayer *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWLoadSlotPlayer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWLoadSlotPlayer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadSlotPlayer::retrieveVTablePointer()
{
    beNDMWLoadSlotPlayer temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadSlotPlayer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadSlotPlayer::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWDegiDataList::arkRegister, igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadSlotPlayer",
        sizeof(beNDMWLoadSlotPlayer),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadSlotPlayer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_connectNO", "_saveDataList", "_accessPlList" };
    static igMetaField **enumStorage[] = { &k_connectNO, &k_saveDataList, &k_accessPlList };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beNDMWDegiDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

