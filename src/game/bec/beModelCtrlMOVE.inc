namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlMOVE::_Meta;
igMetaField *beModelCtrlMOVE::k_value;
igMetaField *beModelCtrlMOVE::k_frame;

igMetaObject *beModelCtrlMOVE::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlMOVE::retrieveVTablePointer()
{
    beModelCtrlMOVE temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlMOVE::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlMOVE::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlMOVE",
        sizeof(beModelCtrlMOVE),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlMOVE::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_value", "_frame" };
    static igMetaField **enumStorage[] = { &k_value, &k_frame };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

