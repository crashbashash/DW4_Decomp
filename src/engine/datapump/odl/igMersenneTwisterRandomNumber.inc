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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMersenneTwisterRandomNumber::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMersenneTwisterRandomNumber::arkRegisterInternal()
{
    DataPumpLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igRandomNumber::arkRegisterInternal,
        igRandomNumber::getClassMeta,
        getClassMetaSafe,
        "igMersenneTwisterRandomNumber",
        sizeof(igMersenneTwisterRandomNumber),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igMersenneTwisterRandomNumber::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntArrayMetaField::_instantiateFromPool };
    static const char *names[] = { "_mti", "_mt" };
    static igMetaField **enumStorage[] = { &k_mti, &k_mt };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igUnsignedIntArrayMetaField *metaField = (igUnsignedIntArrayMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_num = 624;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
