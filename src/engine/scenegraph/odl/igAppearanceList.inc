namespace Gap {
namespace Sg {

igMetaObject *igAppearanceList::_Meta;

igMetaObject *igAppearanceList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAppearanceList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAppearanceList::retrieveVTablePointer()
{
    igAppearanceList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAppearanceList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAppearanceList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAppearance::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAppearanceList",
        sizeof(igAppearanceList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
