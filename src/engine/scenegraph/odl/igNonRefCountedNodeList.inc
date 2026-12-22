namespace Gap {
namespace Sg {

igMetaObject *igNonRefCountedNodeList::_Meta;

igMetaObject *igNonRefCountedNodeList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igNonRefCountedNodeList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNonRefCountedNodeList::retrieveVTablePointer()
{
    igNonRefCountedNodeList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igNonRefCountedNodeList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNonRefCountedNodeList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNode::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNonRefCountedObjectList::arkRegisterInternal,
        igNonRefCountedObjectList::getClassMeta,
        getClassMetaSafe,
        "igNonRefCountedNodeList",
        sizeof(igNonRefCountedNodeList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
