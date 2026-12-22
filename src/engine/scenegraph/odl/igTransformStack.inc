namespace Gap {
namespace Sg {

igMetaObject *igTransformStack::_Meta;

igMetaObject *igTransformStack::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTransformStack::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTransformStack::retrieveVTablePointer()
{
    igTransformStack temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTransformStack::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTransformStack::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTransform::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNonRefCountedObjectStack::arkRegisterInternal,
        igNonRefCountedObjectStack::getClassMeta,
        getClassMetaSafe,
        "igTransformStack",
        sizeof(igTransformStack),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
