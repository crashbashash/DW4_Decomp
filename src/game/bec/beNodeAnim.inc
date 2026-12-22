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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNodeAnim::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNodeAnim::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igGroup::arkRegisterInternal,
        Gap::Sg::igGroup::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNodeAnim",
        sizeof(beNodeAnim),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        (igMetaObjectCallback)Gap::Bec::beNodeAnim::arkRegisterUser,
        0
    );
}

void beNodeAnim::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_startTime", "_loop1Time", "_loop2Time", "_stopTime", "_isFirstTime", "_time", "_timeScale", "_timeBias", "_beforeTime", "_playTime" };
    static igMetaField **enumStorage[] = { &k_startTime, &k_loop1Time, &k_loop2Time, &k_stopTime, &k_isFirstTime, &k_time, &k_timeScale, &k_timeBias, &k_beforeTime, &k_playTime };
    static int offsets[] = { 32, 40, 48, 56, 64, 72, 80, 88, 96, 104 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 10);
    {
        igLongMetaField *metaField = (igLongMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(333333333);
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(2000000000);
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(4000000000LL);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(1);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(1.0f);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

void beNodeAnim::arkRegisterUser()
{
    userRegister();
}
}
}

