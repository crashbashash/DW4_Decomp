namespace Gap {
namespace Opt {

igMetaObject *igOptBase::_Meta;
igMetaField *igOptBase::k_registry;
igMetaField *igOptBase::k_configuration;

igMetaObject *igOptBase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igOptBase::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igOptBase::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igRegistry::arkRegister, igOptConfiguration::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igBase::arkRegisterInternal,
        igBase::getClassMeta,
        getClassMetaSafe,
        "igOptBase",
        sizeof(igOptBase),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igOptBase::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_registry", "_configuration" };
    static igMetaField **enumStorage[] = { &k_registry, &k_configuration };
    static int offsets[] = { 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igRegistry::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igOptConfiguration::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
