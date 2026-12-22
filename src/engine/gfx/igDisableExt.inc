namespace Gap {
namespace Gfx {

igMetaObject *igDisableExt::_Meta;

igMetaObject *igDisableExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igDisableExt::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igDisableExt::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igContextExt::arkRegisterInternal,
        Gap::Core::igContextExt::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igDisableExt",
        sizeof(igDisableExt),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

