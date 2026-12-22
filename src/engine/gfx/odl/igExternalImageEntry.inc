namespace Gap {
namespace Gfx {

igMetaObject *igExternalImageEntry::_Meta;

igMetaObject *igExternalImageEntry::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igExternalImageEntry::retrieveVTablePointer()
{
    igExternalImageEntry temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igExternalImageEntry::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igExternalImageEntry::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igExternalDirEntry::arkRegisterInternal,
        igExternalDirEntry::getClassMeta,
        getClassMetaSafe,
        "igExternalImageEntry",
        sizeof(igExternalImageEntry),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
