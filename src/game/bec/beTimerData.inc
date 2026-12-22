namespace Gap {
namespace Bec {

igMetaObject *beTimerData::_Meta;
igMetaField *beTimerData::k_startTime;
igMetaField *beTimerData::k_resetCondition;
igMetaField *beTimerData::k_callLuaFile;
igMetaField *beTimerData::k_downTimer;

igMetaObject *beTimerData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beTimerData::retrieveVTablePointer()
{
    beTimerData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beTimerData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beTimerData::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beTimerData",
        sizeof(beTimerData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beTimerData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_startTime", "_resetCondition", "_callLuaFile", "_downTimer" };
    static igMetaField **enumStorage[] = { &k_startTime, &k_resetCondition, &k_callLuaFile, &k_downTimer };
    static int offsets[] = { 8, 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(0);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(0);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

