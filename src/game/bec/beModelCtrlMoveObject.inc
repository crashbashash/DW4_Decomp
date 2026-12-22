namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlMoveObject::_Meta;
igMetaField *beModelCtrlMoveObject::k_isRun;
igMetaField *beModelCtrlMoveObject::k_endTime;
igMetaField *beModelCtrlMoveObject::k_mode;
igMetaField *beModelCtrlMoveObject::k_value;
igMetaField *beModelCtrlMoveObject::k_acc;
igMetaField *beModelCtrlMoveObject::k_speed;
igMetaField *beModelCtrlMoveObject::k_isSeqStop;
igMetaField *beModelCtrlMoveObject::k_stopValue;
igMetaField *beModelCtrlMoveObject::k_stopFrame;

beModelCtrlMoveObject *beModelCtrlMoveObject::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beModelCtrlMoveObject *)_Meta->createInstance(pool);
}

igMetaObject *beModelCtrlMoveObject::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlMoveObject::retrieveVTablePointer()
{
    beModelCtrlMoveObject temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlMoveObject::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlMoveObject::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlMoveObject",
        sizeof(beModelCtrlMoveObject),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlMoveObject::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_isRun", "_endTime", "_mode", "_value", "_acc", "_speed", "_isSeqStop", "_stopValue", "_stopFrame" };
    static igMetaField **enumStorage[] = { &k_isRun, &k_endTime, &k_mode, &k_value, &k_acc, &k_speed, &k_isSeqStop, &k_stopValue, &k_stopFrame };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 9);
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(0.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(0.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(0.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(0.0f);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

