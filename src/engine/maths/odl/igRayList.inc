namespace Gap {
namespace Math {

igMetaObject *igRayList::_Meta;

igMetaObject *igRayList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igRayList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRayList::retrieveVTablePointer()
{
    igRayList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igRayList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRayList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igRay::arkRegister, 0 };

    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igRayList",
        sizeof(igRayList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
