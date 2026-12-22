namespace Gap {
namespace Sg {

igMetaObject *igSkinList::_Meta;

igMetaObject *igSkinList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igSkinList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igSkinList::retrieveVTablePointer()
{
    igSkinList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igSkinList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igSkinList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igSkin::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igSkinList",
        sizeof(igSkinList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
