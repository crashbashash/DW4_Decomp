namespace Gap {
namespace Bec {

igMetaObject *beDataObjList::_Meta;

beDataObjList *beDataObjList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beDataObjList *)_Meta->createInstance(pool);
}

igMetaObject *beDataObjList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beDataObjList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDataObjList::retrieveVTablePointer()
{
    beDataObjList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beDataObjList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beDataObjList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNamedObject::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beDataObjList",
        sizeof(beDataObjList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

