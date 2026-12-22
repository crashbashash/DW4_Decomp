namespace Gap {
namespace Core {

igMetaObject *igMetaFieldList::_Meta;

igMetaFieldList *igMetaFieldList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMetaFieldList *)_Meta->createInstance(pool);
}

igMetaObject *igMetaFieldList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMetaFieldList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMetaFieldList::retrieveVTablePointer()
{
    igMetaFieldList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMetaFieldList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMetaFieldList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaField::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igMetaFieldList",
        sizeof(igMetaFieldList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

