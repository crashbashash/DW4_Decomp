namespace Gap {
namespace Attrs {

igMetaObject *igBlendMatrixPaletteAttrList::_Meta;

igMetaObject *igBlendMatrixPaletteAttrList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igBlendMatrixPaletteAttrList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBlendMatrixPaletteAttrList::retrieveVTablePointer()
{
    igBlendMatrixPaletteAttrList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBlendMatrixPaletteAttrList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBlendMatrixPaletteAttrList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igBlendMatrixPaletteAttr::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igBlendMatrixPaletteAttrList",
        sizeof(igBlendMatrixPaletteAttrList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
