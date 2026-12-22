namespace Gap {
namespace Sg {

igMetaObject *igShaderFactoryList::_Meta;

igMetaObject *igShaderFactoryList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igShaderFactoryList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igShaderFactoryList::retrieveVTablePointer()
{
    igShaderFactoryList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igShaderFactoryList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igShaderFactoryList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igShaderFactory::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igShaderFactoryList",
        sizeof(igShaderFactoryList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
