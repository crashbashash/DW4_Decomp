namespace Gap {
namespace Gfx {

igMetaObject *igDecalExt::_Meta;
igMetaField *igDecalExt::k_decalOffset;

igMetaObject *igDecalExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igDecalExt::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igDecalExt::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igContextExt::arkRegisterInternal,
        Gap::Core::igContextExt::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igDecalExt",
        sizeof(igDecalExt),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igDecalExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_decalOffset" };
    static igMetaField **enumStorage[] = { &k_decalOffset };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_abstractProxy = (void (*)())Gap::Gfx::igPsx2DecalExt::getClassMetaSafe;
}
}
}
