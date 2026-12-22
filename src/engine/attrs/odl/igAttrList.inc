namespace Gap {
namespace Attrs {

igMetaObject *igAttrList::_Meta;

igAttrList *igAttrList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igAttrList *)_Meta->createInstance(pool);
}

igMetaObject *igAttrList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAttrList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAttrList::retrieveVTablePointer()
{
    igAttrList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAttrList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAttrList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttr::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAttrList",
        sizeof(igAttrList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
