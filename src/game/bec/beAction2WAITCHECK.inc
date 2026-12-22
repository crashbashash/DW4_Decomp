namespace Gap {
namespace Bec {

igMetaObject *beAction2WAITCHECK::_Meta;
igMetaField *beAction2WAITCHECK::k_waitTime;

igMetaObject *beAction2WAITCHECK::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beAction2WAITCHECK::retrieveVTablePointer()
{
    beAction2WAITCHECK temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beAction2WAITCHECK::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beAction2WAITCHECK::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beAction2WAITCHECK",
        sizeof(beAction2WAITCHECK),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beAction2WAITCHECK::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_waitTime" };
    static igMetaField **enumStorage[] = { &k_waitTime };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

