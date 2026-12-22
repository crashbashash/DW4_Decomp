namespace Gap {
namespace Sg {

igMetaObject *igAttrStackList::_Meta;

igMetaObject *igAttrStackList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAttrStackList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAttrStackList::retrieveVTablePointer()
{
    igAttrStackList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAttrStackList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAttrStackList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttrStack::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAttrStackList",
        sizeof(igAttrStackList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
