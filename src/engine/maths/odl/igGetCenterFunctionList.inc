namespace Gap {
namespace Math {

igMetaObject *igGetCenterFunctionList::_Meta;

igGetCenterFunctionList *igGetCenterFunctionList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igGetCenterFunctionList *)_Meta->createInstance(pool);
}

igMetaObject *igGetCenterFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGetCenterFunctionList::retrieveVTablePointer()
{
    igGetCenterFunctionList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igGetCenterFunctionList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGetCenterFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igGetCenterFunctionList",
        sizeof(igGetCenterFunctionList),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
