namespace Gap {
namespace Gfx {

igMetaObject *igMemoryImage::_Meta;

igMetaObject *igMemoryImage::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igMemoryImage::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMemoryImage::arkRegisterInternal()
{
    _libIGGfx_Init();
    return igArkRegister(
        true,
        &_Meta,
        igImage::arkRegisterInternal,
        igImage::getClassMeta,
        getClassMetaSafe,
        "igMemoryImage",
        sizeof(igMemoryImage),
        0,
        0,
        0,
        0
    );
}
}
}
