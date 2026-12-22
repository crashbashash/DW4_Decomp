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
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igOptBase::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igRegistry::arkRegister, Gap::Opt::igOptConfiguration::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Opt::igBase::arkRegisterInternal,
        Gap::Opt::igBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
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
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_registry", "_configuration" };
    static igMetaField **enumStorage[] = { &k_registry, &k_configuration };
    static int offsets[] = { 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igRegistry::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Opt::igOptConfiguration::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
