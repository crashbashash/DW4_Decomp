namespace Gap {
namespace Gfx {

igMetaObject *igImageLoader::_Meta;

igMetaObject *igImageLoader::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igImageLoader::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igImageLoader::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igImageUtils::arkRegisterInternal,
        igImageUtils::getClassMeta,
        getClassMetaSafe,
        "igImageLoader",
        sizeof(igImageLoader),
        0,
        0,
        0,
        0
    );
}
}
}
