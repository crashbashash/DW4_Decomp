namespace Gap {
namespace Bec {

igMetaObject *igModelViewMatrixBoneSelectList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igModelViewMatrixBoneSelectList::retrieveVTablePointer()
{
    igModelViewMatrixBoneSelectList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igModelViewMatrixBoneSelectList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igModelViewMatrixBoneSelectList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igModelViewMatrixBoneSelect::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igModelViewMatrixBoneSelectList",
        sizeof(igModelViewMatrixBoneSelectList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
