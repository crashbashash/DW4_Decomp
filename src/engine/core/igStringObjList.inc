namespace Gap {
namespace Core {

igMetaObject *igStringObjList::_Meta;

igStringObjList *igStringObjList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igStringObjList *)_Meta->createInstance(pool);
}

igMetaObject *igStringObjList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igStringObjList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igStringObjList::retrieveVTablePointer()
{
    igStringObjList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igStringObjList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igStringObjList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igStringObj::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igStringObjList",
        sizeof(igStringObjList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

