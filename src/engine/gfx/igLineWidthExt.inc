namespace Gap {
namespace Gfx {

igMetaObject *igLineWidthExt::_Meta;
igMetaField *igLineWidthExt::k_fWidth;

igMetaObject *igLineWidthExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igLineWidthExt::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igLineWidthExt::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igContextExt::arkRegisterInternal,
        Gap::Core::igContextExt::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igLineWidthExt",
        sizeof(igLineWidthExt),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igLineWidthExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_fWidth" };
    static igMetaField **enumStorage[] = { &k_fWidth };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(1.0f);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

