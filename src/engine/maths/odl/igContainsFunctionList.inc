namespace Gap {
namespace Math {

igMetaObject *igContainsFunctionList::_Meta;

igContainsFunctionList *igContainsFunctionList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igContainsFunctionList *)_Meta->createInstance(pool);
}

igMetaObject *igContainsFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igContainsFunctionList::retrieveVTablePointer()
{
    igContainsFunctionList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igContainsFunctionList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igContainsFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igContainsFunctionList",
        sizeof(igContainsFunctionList),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
