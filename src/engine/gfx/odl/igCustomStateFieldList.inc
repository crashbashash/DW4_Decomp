namespace Gap {
namespace Gfx {

igMetaObject *igCustomStateFieldList::_Meta;

igCustomStateFieldList *igCustomStateFieldList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igCustomStateFieldList *)_Meta->createInstance(pool);
}

igMetaObject *igCustomStateFieldList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCustomStateFieldList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCustomStateFieldList::retrieveVTablePointer()
{
    igCustomStateFieldList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCustomStateFieldList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCustomStateFieldList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igCustomStateField::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igCustomStateFieldList",
        sizeof(igCustomStateFieldList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
