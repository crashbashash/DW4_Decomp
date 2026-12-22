namespace Gap {
namespace Math {

igMetaObject *igIntersectionFunctionList::_Meta;

igIntersectionFunctionList *igIntersectionFunctionList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igIntersectionFunctionList *)_Meta->createInstance(pool);
}

igMetaObject *igIntersectionFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIntersectionFunctionList::retrieveVTablePointer()
{
    igIntersectionFunctionList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igIntersectionFunctionList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igIntersectionFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igIntersectionFunctionList",
        sizeof(igIntersectionFunctionList),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
