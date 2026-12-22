namespace Gap {
namespace Bec {

igMetaObject *beLuaData::_Meta;
igMetaField *beLuaData::k_dataObject;

igMetaObject *beLuaData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLuaData::retrieveVTablePointer()
{
    beLuaData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beLuaData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLuaData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beLuaDataObject::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beLuaData",
        sizeof(beLuaData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beLuaData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dataObject" };
    static igMetaField **enumStorage[] = { &k_dataObject };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beLuaDataObject::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

