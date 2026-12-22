namespace Gap {
namespace Math {

igMetaObject *igVolumeList::_Meta;

igVolumeList *igVolumeList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVolumeList *)_Meta->createInstance(pool);
}

igMetaObject *igVolumeList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igVolumeList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVolumeList::retrieveVTablePointer()
{
    igVolumeList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVolumeList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVolumeList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVolume::arkRegister, 0 };

    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igVolumeList",
        sizeof(igVolumeList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
