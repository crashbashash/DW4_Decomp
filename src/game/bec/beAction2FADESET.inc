namespace Gap {
namespace Bec {

igMetaObject *beAction2FADESET::_Meta;
igMetaField *beAction2FADESET::k_fadeTime;
igMetaField *beAction2FADESET::k_fadeValue;

igMetaObject *beAction2FADESET::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beAction2FADESET::retrieveVTablePointer()
{
    beAction2FADESET temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beAction2FADESET::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beAction2FADESET::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beAction2FADESET",
        sizeof(beAction2FADESET),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beAction2FADESET::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_fadeTime", "_fadeValue" };
    static igMetaField **enumStorage[] = { &k_fadeTime, &k_fadeValue };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

