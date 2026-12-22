namespace Gap {
namespace Core {

igMetaObject *igPsx2Folder::_Meta;

igMetaObject *igPsx2Folder::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2Folder::retrieveVTablePointer()
{
    igPsx2Folder temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2Folder::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2Folder::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igFolder::arkRegisterInternal,
        igFolder::getClassMeta,
        getClassMetaSafe,
        "igPsx2Folder",
        sizeof(igPsx2Folder),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

