namespace Gap {
namespace Core {

igMetaObject *igLongTimer::_Meta;
igMetaField *igLongTimer::k_startTime;
igMetaField *igLongTimer::k_additionalTime;
igMetaField *igLongTimer::k_resetTime;
igMetaField *igLongTimer::k_isStopped;

igMetaObject *igLongTimer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igLongTimer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLongTimer::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igTimer::arkRegisterInternal,
        igTimer::getClassMeta,
        getClassMetaSafe,
        "igLongTimer",
        sizeof(igLongTimer),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igLongTimer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_startTime", "_additionalTime", "_resetTime", "_isStopped" };
    static igMetaField **enumStorage[] = { &k_startTime, &k_additionalTime, &k_resetTime, &k_isStopped };
    static int offsets[] = { 8, 16, 24, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2LongTimer::getClassMetaSafe;
}
}
}

