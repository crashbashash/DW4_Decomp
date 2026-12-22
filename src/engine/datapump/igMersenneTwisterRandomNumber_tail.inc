namespace Gap {
namespace Utils {

igMetaObject *igMersenneTwisterRandomNumber::_Meta;
igMetaField *igMersenneTwisterRandomNumber::k_mti;
igMetaField *igMersenneTwisterRandomNumber::k_mt;

igMetaObject *igMersenneTwisterRandomNumber::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMersenneTwisterRandomNumber::retrieveVTablePointer()
{
    igMersenneTwisterRandomNumber temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igMersenneTwisterRandomNumber::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMersenneTwisterRandomNumber::arkRegisterInternal()
{
    DataPumpLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Utils::igRandomNumber::arkRegisterInternal,
        Gap::Utils::igRandomNumber::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMersenneTwisterRandomNumber",
        sizeof(igMersenneTwisterRandomNumber),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igMersenneTwisterRandomNumber::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntArrayMetaField::_instantiateFromPool };
    static const char *names[] = { "_mti", "_mt" };
    static igMetaField **enumStorage[] = { &k_mti, &k_mt };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igUnsignedIntArrayMetaField *metaField = (igUnsignedIntArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_num = 624;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

