namespace Gap {
namespace Attrs {

igMetaObject *igAttrListList::_Meta;

igMetaObject *igAttrListList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAttrListList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAttrListList::retrieveVTablePointer()
{
    igAttrListList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAttrListList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAttrListList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttrList::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAttrListList",
        sizeof(igAttrListList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
