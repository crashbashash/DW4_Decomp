namespace Gap {
namespace Sg {

igMetaObject *igCompiledTransformList::_Meta;

igMetaObject *igCompiledTransformList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCompiledTransformList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCompiledTransformList::retrieveVTablePointer()
{
    igCompiledTransformList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCompiledTransformList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCompiledTransformList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igCompiledTransform::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igCompiledTransformList",
        sizeof(igCompiledTransformList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
