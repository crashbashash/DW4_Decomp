namespace Gap {
namespace Attrs {

igMetaObject *igGeometryAttrList::_Meta;

igMetaObject *igGeometryAttrList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGeometryAttrList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGeometryAttrList::retrieveVTablePointer()
{
    igGeometryAttrList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGeometryAttrList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGeometryAttrList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGeometryAttr::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igGeometryAttrList",
        sizeof(igGeometryAttrList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
