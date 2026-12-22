namespace Gap {
namespace Attrs {

igMetaObject *igNonRefCountedAttrList::_Meta;

igMetaObject *igNonRefCountedAttrList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igNonRefCountedAttrList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNonRefCountedAttrList::retrieveVTablePointer()
{
    igNonRefCountedAttrList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igNonRefCountedAttrList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNonRefCountedAttrList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttr::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNonRefCountedObjectList::arkRegisterInternal,
        igNonRefCountedObjectList::getClassMeta,
        getClassMetaSafe,
        "igNonRefCountedAttrList",
        sizeof(igNonRefCountedAttrList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
