namespace Gap {
namespace Gfx {

igMetaObject *igUserUCodeExt::_Meta;

igMetaObject *igUserUCodeExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igUserUCodeExt::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igUserUCodeExt::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igContextExt::arkRegisterInternal,
        Gap::Core::igContextExt::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igUserUCodeExt",
        sizeof(igUserUCodeExt),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

namespace Gap {
namespace Gfx {

void igUserUCodeExt::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    *(void (**)())&metaObject->_abstractProxy = (void (*)())Gap::Gfx::igPsx2UserUCodeExt::getClassMetaSafe;
}
}
}

