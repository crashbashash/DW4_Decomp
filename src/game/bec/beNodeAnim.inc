namespace Gap {
namespace Bec {

igMetaObject *beNodeAnim::_Meta;
igMetaField *beNodeAnim::k_startTime;
igMetaField *beNodeAnim::k_loop1Time;
igMetaField *beNodeAnim::k_loop2Time;
igMetaField *beNodeAnim::k_stopTime;
igMetaField *beNodeAnim::k_isFirstTime;
igMetaField *beNodeAnim::k_time;
igMetaField *beNodeAnim::k_timeScale;
igMetaField *beNodeAnim::k_timeBias;
igMetaField *beNodeAnim::k_beforeTime;
igMetaField *beNodeAnim::k_playTime;

igMetaObject *beNodeAnim::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNodeAnim::retrieveVTablePointer()
{
    beNodeAnim temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNodeAnim::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNodeAnim::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "beNodeAnim",
        sizeof(beNodeAnim),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        beNodeAnim::arkRegisterUser,
        0
    );
}

void beNodeAnim::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_startTime", "_loop1Time", "_loop2Time", "_stopTime", "_isFirstTime", "_time", "_timeScale", "_timeBias", "_beforeTime", "_playTime" };
    static igMetaField **enumStorage[] = { &k_startTime, &k_loop1Time, &k_loop2Time, &k_stopTime, &k_isFirstTime, &k_time, &k_timeScale, &k_timeBias, &k_beforeTime, &k_playTime };
    static int offsets[] = { 32, 40, 48, 56, 64, 72, 80, 88, 96, 104 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 10);
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(333333333);
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(2000000000);
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(4000000000LL);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(1);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(1.0f);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void beNodeAnim::arkRegisterUser()
{
    userRegister();
}
}
}

