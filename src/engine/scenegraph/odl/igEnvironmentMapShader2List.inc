namespace Gap {
namespace Sg {

igMetaObject *igEnvironmentMapShader2List::_Meta;

igMetaObject *igEnvironmentMapShader2List::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igEnvironmentMapShader2List::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEnvironmentMapShader2List::retrieveVTablePointer()
{
    igEnvironmentMapShader2List temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igEnvironmentMapShader2List::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igEnvironmentMapShader2List::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igEnvironmentMapShader2::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igEnvironmentMapShader2List",
        sizeof(igEnvironmentMapShader2List),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
