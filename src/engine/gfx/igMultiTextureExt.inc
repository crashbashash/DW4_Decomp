namespace Gap {
namespace Gfx {

igMetaObject *igMultiTextureExt::_Meta;

igMetaObject *igMultiTextureExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igMultiTextureExt::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMultiTextureExt::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igContextExt::arkRegisterInternal,
        Gap::Core::igContextExt::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMultiTextureExt",
        sizeof(igMultiTextureExt),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

