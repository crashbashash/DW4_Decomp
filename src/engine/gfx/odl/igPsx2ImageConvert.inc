namespace Gap {
namespace Gfx {

igMetaObject *igPsx2ImageConvert::_Meta;

igMetaObject *igPsx2ImageConvert::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2ImageConvert::retrieveVTablePointer()
{
    igPsx2ImageConvert temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2ImageConvert::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2ImageConvert::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igImageConvert::arkRegisterInternal,
        igImageConvert::getClassMeta,
        getClassMetaSafe,
        "igPsx2ImageConvert",
        sizeof(igPsx2ImageConvert),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPsx2ImageConvert::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    metaObject->_writeProxy = igImageConvert::getClassMetaSafe;
}
}
}
