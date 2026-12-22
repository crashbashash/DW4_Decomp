namespace Gap {
namespace Math {

igMetaObject *igExtendByRayFunctionList::_Meta;

igExtendByRayFunctionList *igExtendByRayFunctionList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igExtendByRayFunctionList *)_Meta->createInstance(pool);
}

igMetaObject *igExtendByRayFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igExtendByRayFunctionList::retrieveVTablePointer()
{
    igExtendByRayFunctionList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igExtendByRayFunctionList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igExtendByRayFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igExtendByRayFunctionList",
        sizeof(igExtendByRayFunctionList),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
