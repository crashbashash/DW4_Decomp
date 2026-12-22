namespace Gap {
namespace Bec {

igMetaObject *beSaveUtilInfoRam::_Meta;
igMetaField *beSaveUtilInfoRam::k_isRdy;
igMetaField *beSaveUtilInfoRam::k_deliver;

igMetaObject *beSaveUtilInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSaveUtilInfoRam::retrieveVTablePointer()
{
    beSaveUtilInfoRam temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSaveUtilInfoRam::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSaveUtilInfoRam::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSvDeliver::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoRam::arkRegisterInternal,
        beBaseInfoRam::getClassMeta,
        getClassMetaSafe,
        "beSaveUtilInfoRam",
        sizeof(beSaveUtilInfoRam),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSaveUtilInfoRam::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_isRdy", "_deliver" };
    static igMetaField **enumStorage[] = { &k_isRdy, &k_deliver };
    static int offsets[] = { 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beSvDeliver::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

