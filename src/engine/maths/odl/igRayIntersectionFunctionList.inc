namespace Gap {
namespace Math {

igMetaObject *igRayIntersectionFunctionList::_Meta;

igRayIntersectionFunctionList *igRayIntersectionFunctionList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igRayIntersectionFunctionList *)_Meta->createInstance(pool);
}

igMetaObject *igRayIntersectionFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRayIntersectionFunctionList::retrieveVTablePointer()
{
    igRayIntersectionFunctionList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igRayIntersectionFunctionList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRayIntersectionFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igRayIntersectionFunctionList",
        sizeof(igRayIntersectionFunctionList),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
