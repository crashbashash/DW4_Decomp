namespace Gap {
namespace Sg {

igMetaObject *igNonRefCountedTransformList::_Meta;

igMetaObject *igNonRefCountedTransformList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igNonRefCountedTransformList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNonRefCountedTransformList::retrieveVTablePointer()
{
    igNonRefCountedTransformList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igNonRefCountedTransformList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNonRefCountedTransformList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTransform::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNonRefCountedObjectList::arkRegisterInternal,
        igNonRefCountedObjectList::getClassMeta,
        getClassMetaSafe,
        "igNonRefCountedTransformList",
        sizeof(igNonRefCountedTransformList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
