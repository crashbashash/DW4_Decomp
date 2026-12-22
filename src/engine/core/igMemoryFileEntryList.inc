namespace Gap {
namespace Core {

igMetaObject *igMemoryFileEntryList::_Meta;

igMemoryFileEntryList *igMemoryFileEntryList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMemoryFileEntryList *)_Meta->createInstance(pool);
}

igMetaObject *igMemoryFileEntryList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMemoryFileEntryList::retrieveVTablePointer()
{
    igMemoryFileEntryList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMemoryFileEntryList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMemoryFileEntryList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMemoryFileEntry::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igMemoryFileEntryList",
        sizeof(igMemoryFileEntryList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

