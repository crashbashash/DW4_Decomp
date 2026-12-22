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
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igUserUCodeExt::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igContextExt::arkRegisterInternal,
        igContextExt::getClassMeta,
        getClassMetaSafe,
        "igUserUCodeExt",
        sizeof(igUserUCodeExt),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igUserUCodeExt::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    metaObject->_abstractProxy = igPsx2UserUCodeExt::getClassMetaSafe;
}
}
}
