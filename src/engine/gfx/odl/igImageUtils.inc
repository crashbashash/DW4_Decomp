namespace Gap {
namespace Gfx {

igMetaObject *igImageUtils::_Meta;

igMetaObject *igImageUtils::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igImageUtils::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igImageUtils::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igImageUtils",
        sizeof(igImageUtils),
        0,
        0,
        0,
        0
    );
}
}
}

