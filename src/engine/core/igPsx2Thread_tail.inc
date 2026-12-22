namespace Gap {
namespace Core {

igMetaObject *igPsx2Thread::_Meta;
igMetaField *igPsx2Thread::k_threadID;
igMetaField *igPsx2Thread::k_threadDoneSema;
igMetaField *igPsx2Thread::k_result;
igMetaField *igPsx2Thread::k_isDeferred;
igMetaField *igPsx2Thread::k_stopRequested;
igMetaField *igPsx2Thread::k_atStoppingPoint;

igMetaObject *igPsx2Thread::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2Thread::retrieveVTablePointer()
{
    igPsx2Thread temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2Thread::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2Thread::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igSemaphore::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igThread::arkRegisterInternal,
        Gap::Core::igThread::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2Thread",
        sizeof(igPsx2Thread),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2Thread::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_threadID", "_threadDoneSema", "_result", "_isDeferred", "_stopRequested", "_atStoppingPoint" };
    static igMetaField **enumStorage[] = { &k_threadID, &k_threadDoneSema, &k_result, &k_isDeferred, &k_stopRequested, &k_atStoppingPoint };
    static int offsets[] = { 60, 48, 52, 56, 57, 58 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 6);
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igSemaphore::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_writeProxy = (void (*)())Gap::Core::igThread::getClassMetaSafe;
}
}
}

