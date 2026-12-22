namespace Gap {
namespace Gfx {

igMetaObject *igScissorExt::_Meta;

igMetaObject *igScissorExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igScissorExt::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igScissorExt::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igContextExt::arkRegisterInternal,
        Gap::Core::igContextExt::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igScissorExt",
        sizeof(igScissorExt),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

