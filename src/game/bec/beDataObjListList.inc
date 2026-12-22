namespace Gap {
namespace Bec {

igMetaObject *beDataObjListList::_Meta;

beDataObjListList *beDataObjListList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beDataObjListList *)_Meta->createInstance(pool);
}

igMetaObject *beDataObjListList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beDataObjListList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDataObjListList::retrieveVTablePointer()
{
    beDataObjListList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beDataObjListList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beDataObjListList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beDataObjList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beDataObjListList",
        sizeof(beDataObjListList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

