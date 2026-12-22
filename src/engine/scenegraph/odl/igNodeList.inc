namespace Gap {
namespace Sg {

igNodeList *igNodeList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igNodeList *)_Meta->createInstance(pool);
}

igMetaObject *igNodeList::_Meta;

igMetaObject *igNodeList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igNodeList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNodeList::retrieveVTablePointer()
{
    igNodeList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igNodeList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNodeList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNode::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igNodeList",
        sizeof(igNodeList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
