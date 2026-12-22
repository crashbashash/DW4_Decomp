namespace Gap {
namespace Gfx {

igMetaObject *igPsx2Image::_Meta;

igMetaObject *igPsx2Image::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2Image::retrieveVTablePointer()
{
    igPsx2Image temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2Image::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2Image::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMemoryImage::arkRegisterInternal,
        igMemoryImage::getClassMeta,
        getClassMetaSafe,
        "igPsx2Image",
        sizeof(igPsx2Image),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPsx2Image::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    metaObject->_writeProxy = igImage::getClassMetaSafe;
}
}
}
