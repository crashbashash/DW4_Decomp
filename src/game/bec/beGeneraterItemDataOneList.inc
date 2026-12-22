namespace Gap {
namespace Bec {

igMetaObject *beGeneraterItemDataOneList::_Meta;

igMetaObject *beGeneraterItemDataOneList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beGeneraterItemDataOneList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beGeneraterItemDataOneList::retrieveVTablePointer()
{
    beGeneraterItemDataOneList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beGeneraterItemDataOneList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beGeneraterItemDataOneList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beGeneraterItemDataOne::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beGeneraterItemDataOneList",
        sizeof(beGeneraterItemDataOneList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

