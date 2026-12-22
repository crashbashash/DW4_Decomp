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
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igLibrary::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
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
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_registerFunction" };
    static igMetaField **enumStorage[] = { &k_registerFunction };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

