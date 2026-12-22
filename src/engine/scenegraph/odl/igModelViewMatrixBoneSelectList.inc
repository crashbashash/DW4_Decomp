namespace Gap {
namespace Sg {

igMetaObject *igModelViewMatrixBoneSelectList::_Meta;

igMetaObject *igModelViewMatrixBoneSelectList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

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
}
}

static igDeferredFunctionPtr g_igModelViewMatrixBoneSelectListSg_callbackList[] = { igModelViewMatrixBoneSelect::arkRegister, 0 };

namespace Gap {
namespace Sg {

__internalFunctionList *igModelViewMatrixBoneSelectList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igModelViewMatrixBoneSelect::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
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
