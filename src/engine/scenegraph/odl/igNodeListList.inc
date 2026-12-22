namespace Gap {
namespace Sg {

igMetaObject *igNodeListList::_Meta;

igMetaObject *igNodeListList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igNodeListList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNodeListList::retrieveVTablePointer()
{
    igNodeListList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igNodeListList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNodeListList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNodeList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igNodeListList",
        sizeof(igNodeListList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
