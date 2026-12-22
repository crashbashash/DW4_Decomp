namespace Gap {
namespace Utils {

igMetaObject *igFloatObject::_Meta;
igMetaField *igFloatObject::k_value;

igMetaObject *igFloatObject::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFloatObject::retrieveVTablePointer()
{
    igFloatObject temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFloatObject::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFloatObject::arkRegisterInternal()
{
    DataPumpLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igFloatObject",
        sizeof(igFloatObject),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igFloatObject::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_value" };
    static igMetaField **enumStorage[] = { &k_value };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
