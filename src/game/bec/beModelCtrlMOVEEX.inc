namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlMOVEEX::_Meta;
igMetaField *beModelCtrlMOVEEX::k_value;
igMetaField *beModelCtrlMOVEEX::k_frame;
igMetaField *beModelCtrlMOVEEX::k_playTime;
igMetaField *beModelCtrlMOVEEX::k_isSeqStop;
igMetaField *beModelCtrlMOVEEX::k_stopValue;
igMetaField *beModelCtrlMOVEEX::k_stopFrame;

igMetaObject *beModelCtrlMOVEEX::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlMOVEEX::retrieveVTablePointer()
{
    beModelCtrlMOVEEX temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlMOVEEX::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlMOVEEX::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlMOVEEX",
        sizeof(beModelCtrlMOVEEX),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlMOVEEX::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_value", "_frame", "_playTime", "_isSeqStop", "_stopValue", "_stopFrame" };
    static igMetaField **enumStorage[] = { &k_value, &k_frame, &k_playTime, &k_isSeqStop, &k_stopValue, &k_stopFrame };
    static int offsets[] = { 12, 16, 20, 24, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

