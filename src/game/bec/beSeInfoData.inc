namespace Gap {
namespace Bec {

igMetaObject *beSeInfoData::_Meta;
igMetaField *beSeInfoData::k_actionList;

igMetaObject *beSeInfoData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSeInfoData::retrieveVTablePointer()
{
    beSeInfoData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSeInfoData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSeInfoData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSeDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beSeInfoData",
        sizeof(beSeInfoData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSeInfoData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_actionList" };
    static igMetaField **enumStorage[] = { &k_actionList };
    static int offsets[] = { 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beSeDataList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

