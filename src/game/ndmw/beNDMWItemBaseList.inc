namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemBaseList::_Meta;

beNDMWItemBaseList *beNDMWItemBaseList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWItemBaseList *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWItemBaseList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWItemBaseList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWItemBaseList::retrieveVTablePointer()
{
    beNDMWItemBaseList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWItemBaseList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWItemBaseList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWItemBase::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beNDMWItemBaseList",
        sizeof(beNDMWItemBaseList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

