namespace Gap {
namespace Math {

igMetaObject *igAABoxList::_Meta;

igMetaObject *igAABoxList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAABoxList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAABoxList::retrieveVTablePointer()
{
    igAABoxList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAABoxList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAABoxList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAABox::arkRegister, 0 };

    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAABoxList",
        sizeof(igAABoxList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
