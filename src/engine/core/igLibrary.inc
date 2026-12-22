namespace Gap {
namespace Core {

igMetaObject *igLibrary::_Meta;
igMetaField *igLibrary::k_registerFunction;

igMetaObject *igLibrary::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igLibrary::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLibrary::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igLibrary",
        sizeof(igLibrary),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igLibrary::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igRawRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_registerFunction" };
    static igMetaField **enumStorage[] = { &k_registerFunction };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

