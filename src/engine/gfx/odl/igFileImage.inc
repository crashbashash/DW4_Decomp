namespace Gap {
namespace Gfx {

igMetaObject *igFileImage::_Meta;

igMetaObject *igFileImage::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igFileImage::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFileImage::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igImage::arkRegisterInternal,
        igImage::getClassMeta,
        getClassMetaSafe,
        "igFileImage",
        sizeof(igFileImage),
        0,
        0,
        0,
        0
    );
}
}
}
