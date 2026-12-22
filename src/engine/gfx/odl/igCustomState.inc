namespace Gap {
namespace Gfx {

igMetaObject *igCustomState::_Meta;

igMetaObject *igCustomState::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igCustomState::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCustomState::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igCustomState",
        sizeof(igCustomState),
        0,
        0,
        0,
        0
    );
}
}
}
