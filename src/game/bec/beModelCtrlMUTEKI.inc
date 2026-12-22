namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlMUTEKI::_Meta;
igMetaField *beModelCtrlMUTEKI::k_frame;

igMetaObject *beModelCtrlMUTEKI::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlMUTEKI::retrieveVTablePointer()
{
    beModelCtrlMUTEKI temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlMUTEKI::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlMUTEKI::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlMUTEKI",
        sizeof(beModelCtrlMUTEKI),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlMUTEKI::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_frame" };
    static igMetaField **enumStorage[] = { &k_frame };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

