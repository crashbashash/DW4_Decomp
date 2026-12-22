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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2Thread::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2Thread::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igSemaphore::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igThread::arkRegisterInternal,
        igThread::getClassMeta,
        getClassMetaSafe,
        "igPsx2Thread",
        sizeof(igPsx2Thread),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2Thread::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_threadID", "_threadDoneSema", "_result", "_isDeferred", "_stopRequested", "_atStoppingPoint" };
    static igMetaField **enumStorage[] = { &k_threadID, &k_threadDoneSema, &k_result, &k_isDeferred, &k_stopRequested, &k_atStoppingPoint };
    static int offsets[] = { 60, 48, 52, 56, 57, 58 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igSemaphore::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_writeProxy = igThread::getClassMetaSafe;
}
}
}

