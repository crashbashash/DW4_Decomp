namespace Gap {
namespace Utils {

igMetaObject *igBoolObject::_Meta;
igMetaField *igBoolObject::k_value;

igMetaObject *igBoolObject::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBoolObject::retrieveVTablePointer()
{
    igBoolObject temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBoolObject::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBoolObject::arkRegisterInternal()
{
    DataPumpLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igBoolObject",
        sizeof(igBoolObject),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igBoolObject::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool };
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
