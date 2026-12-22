namespace Gap {
namespace Bec {

igMetaObject *beActionStarterData2::_Meta;
igMetaField *beActionStarterData2::k_rotation;

igMetaObject *beActionStarterData2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beActionStarterData2::retrieveVTablePointer()
{
    beActionStarterData2 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beActionStarterData2::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beActionStarterData2::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beActionStarterData::arkRegisterInternal,
        beActionStarterData::getClassMeta,
        getClassMetaSafe,
        "beActionStarterData2",
        sizeof(beActionStarterData2),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beActionStarterData2::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_rotation" };
    static igMetaField **enumStorage[] = { &k_rotation };
    static int offsets[] = { 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

