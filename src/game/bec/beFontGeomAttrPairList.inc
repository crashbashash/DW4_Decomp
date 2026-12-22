namespace Gap {
namespace Bec {

igMetaObject *beFontGeomAttrPairList::_Meta;

igMetaObject *beFontGeomAttrPairList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beFontGeomAttrPairList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beFontGeomAttrPairList::retrieveVTablePointer()
{
    beFontGeomAttrPairList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beFontGeomAttrPairList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beFontGeomAttrPairList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beFontGeomAttrPair::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beFontGeomAttrPairList",
        sizeof(beFontGeomAttrPairList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

