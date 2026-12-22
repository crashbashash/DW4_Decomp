namespace Gap {
namespace Sg {

igMetaObject *igGeometryList::_Meta;

igMetaObject *igGeometryList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGeometryList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGeometryList::retrieveVTablePointer()
{
    igGeometryList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGeometryList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGeometryList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGeometry::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igGeometryList",
        sizeof(igGeometryList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
