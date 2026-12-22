namespace Gap {
namespace Math {

igMetaObject *igIsEmptyFunctionList::_Meta;

igIsEmptyFunctionList *igIsEmptyFunctionList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igIsEmptyFunctionList *)_Meta->createInstance(pool);
}

igMetaObject *igIsEmptyFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIsEmptyFunctionList::retrieveVTablePointer()
{
    igIsEmptyFunctionList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igIsEmptyFunctionList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igIsEmptyFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igIsEmptyFunctionList",
        sizeof(igIsEmptyFunctionList),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
