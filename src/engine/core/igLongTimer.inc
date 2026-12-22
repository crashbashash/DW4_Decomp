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
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igLongTimer::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igTimer::arkRegisterInternal,
        Gap::Core::igTimer::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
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
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_startTime", "_additionalTime", "_resetTime", "_isStopped" };
    static igMetaField **enumStorage[] = { &k_startTime, &k_additionalTime, &k_resetTime, &k_isStopped };
    static int offsets[] = { 8, 16, 24, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 4);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_abstractProxy = (void (*)())Gap::Core::igPsx2LongTimer::getClassMetaSafe;
}
}
}

