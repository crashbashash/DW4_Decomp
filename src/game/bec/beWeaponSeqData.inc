namespace Gap {
namespace Bec {

igMetaObject *beWeaponSeqData::_Meta;
igMetaField *beWeaponSeqData::k_label;

igMetaObject *beWeaponSeqData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beWeaponSeqData::retrieveVTablePointer()
{
    beWeaponSeqData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beWeaponSeqData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beWeaponSeqData::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beWeaponSeqData",
        sizeof(beWeaponSeqData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beWeaponSeqData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_label" };
    static igMetaField **enumStorage[] = { &k_label };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
