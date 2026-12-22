namespace Gap {
namespace Bec {

igMetaObject *beMessengerWork::_Meta;
igMetaField *beMessengerWork::k_groupName;
igMetaField *beMessengerWork::k_infoName;
igMetaField *beMessengerWork::k_ramNo;
igMetaField *beMessengerWork::k_message;
igMetaField *beMessengerWork::k_findRamNoList;
igMetaField *beMessengerWork::k_findRamList;

beMessengerWork *beMessengerWork::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beMessengerWork *)_Meta->createInstance(pool);
}

igMetaObject *beMessengerWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMessengerWork::retrieveVTablePointer()
{
    beMessengerWork temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMessengerWork::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMessengerWork::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igIntList::arkRegister, beBaseInfoRamList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beMessengerWork",
        sizeof(beMessengerWork),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMessengerWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_groupName", "_infoName", "_ramNo", "_message", "_findRamNoList", "_findRamList" };
    static igMetaField **enumStorage[] = { &k_groupName, &k_infoName, &k_ramNo, &k_message, &k_findRamNoList, &k_findRamList };
    static int offsets[] = { 8, 12, 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = beBaseInfoRamList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

