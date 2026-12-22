namespace Gap {
namespace Bec {

igMetaObject *beBaseInfoData::_Meta;
igMetaField *beBaseInfoData::k_version;

igMetaObject *beBaseInfoData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beBaseInfoData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beBaseInfoData::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beBaseInfoData",
        sizeof(beBaseInfoData),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beBaseInfoData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_version" };
    static igMetaField **enumStorage[] = { &k_version };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

