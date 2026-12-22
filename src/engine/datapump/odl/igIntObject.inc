namespace Gap {
namespace Utils {

igMetaObject *igIntObject::_Meta;
igMetaField *igIntObject::k_value;

igMetaObject *igIntObject::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIntObject::retrieveVTablePointer()
{
    igIntObject temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igIntObject::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igIntObject::arkRegisterInternal()
{
    DataPumpLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igIntObject",
        sizeof(igIntObject),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igIntObject::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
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
