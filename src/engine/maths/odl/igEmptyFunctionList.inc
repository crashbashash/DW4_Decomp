namespace Gap {
namespace Math {

igMetaObject *igEmptyFunctionList::_Meta;

igEmptyFunctionList *igEmptyFunctionList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igEmptyFunctionList *)_Meta->createInstance(pool);
}

igMetaObject *igEmptyFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEmptyFunctionList::retrieveVTablePointer()
{
    igEmptyFunctionList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igEmptyFunctionList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igEmptyFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igEmptyFunctionList",
        sizeof(igEmptyFunctionList),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
