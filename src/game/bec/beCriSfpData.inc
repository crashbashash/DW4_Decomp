namespace Gap {
namespace Bec {

igMetaObject *beCriSfpData::_Meta;
igMetaField *beCriSfpData::k_portNo;
igMetaField *beCriSfpData::k_tblSize;
igMetaField *beCriSfpData::k_pcmSize;
igMetaField *beCriSfpData::k_isTransfer;

igMetaObject *beCriSfpData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCriSfpData::retrieveVTablePointer()
{
    beCriSfpData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beCriSfpData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCriSfpData::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBinDataObject::arkRegisterInternal,
        beBinDataObject::getClassMeta,
        getClassMetaSafe,
        "beCriSfpData",
        sizeof(beCriSfpData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        0
    );
}

void beCriSfpData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_portNo", "_tblSize", "_pcmSize", "_isTransfer" };
    static igMetaField **enumStorage[] = { &k_portNo, &k_tblSize, &k_pcmSize, &k_isTransfer };
    static int offsets[] = { 24, 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void beCriSfpData::arkRegisterUser()
{
    userRegister();
}
}
}

