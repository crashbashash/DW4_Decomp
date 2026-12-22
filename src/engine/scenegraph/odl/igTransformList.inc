namespace Gap {
namespace Sg {

igMetaObject *igTransformList::_Meta;

igMetaObject *igTransformList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTransformList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTransformList::retrieveVTablePointer()
{
    igTransformList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTransformList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTransformList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTransform::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igTransformList",
        sizeof(igTransformList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
