namespace Gap {
namespace Attrs {

igMetaObject *igModelViewMatrixAttrList::_Meta;

igMetaObject *igModelViewMatrixAttrList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igModelViewMatrixAttrList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igModelViewMatrixAttrList::retrieveVTablePointer()
{
    igModelViewMatrixAttrList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igModelViewMatrixAttrList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igModelViewMatrixAttrList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igModelViewMatrixAttr::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igModelViewMatrixAttrList",
        sizeof(igModelViewMatrixAttrList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
