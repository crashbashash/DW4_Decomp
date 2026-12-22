namespace Gap {
namespace Bec {

igMetaObject *beMessengerGroup::_Meta;
igMetaField *beMessengerGroup::k_infoNameList;
igMetaField *beMessengerGroup::k_ramNoList;
igMetaField *beMessengerGroup::k_ramList;

beMessengerGroup *beMessengerGroup::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beMessengerGroup *)_Meta->createInstance(pool);
}

igMetaObject *beMessengerGroup::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMessengerGroup::retrieveVTablePointer()
{
    beMessengerGroup temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMessengerGroup::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMessengerGroup::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igStringRefList::arkRegister, igIntList::arkRegister, beBaseInfoRamList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beMessengerGroup",
        sizeof(beMessengerGroup),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMessengerGroup::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_infoNameList", "_ramNoList", "_ramList" };
    static igMetaField **enumStorage[] = { &k_infoNameList, &k_ramNoList, &k_ramList };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igStringRefList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beBaseInfoRamList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

