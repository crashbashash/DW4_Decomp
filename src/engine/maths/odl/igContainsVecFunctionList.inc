namespace Gap {
namespace Math {

igMetaObject *igContainsVecFunctionList::_Meta;

igContainsVecFunctionList *igContainsVecFunctionList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igContainsVecFunctionList *)_Meta->createInstance(pool);
}

igMetaObject *igContainsVecFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igContainsVecFunctionList::retrieveVTablePointer()
{
    igContainsVecFunctionList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igContainsVecFunctionList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igContainsVecFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igContainsVecFunctionList",
        sizeof(igContainsVecFunctionList),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
