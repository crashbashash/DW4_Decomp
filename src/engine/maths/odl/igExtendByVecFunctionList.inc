namespace Gap {
namespace Math {

igMetaObject *igExtendByVecFunctionList::_Meta;

igExtendByVecFunctionList *igExtendByVecFunctionList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igExtendByVecFunctionList *)_Meta->createInstance(pool);
}

igMetaObject *igExtendByVecFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igExtendByVecFunctionList::retrieveVTablePointer()
{
    igExtendByVecFunctionList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igExtendByVecFunctionList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igExtendByVecFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igExtendByVecFunctionList",
        sizeof(igExtendByVecFunctionList),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
