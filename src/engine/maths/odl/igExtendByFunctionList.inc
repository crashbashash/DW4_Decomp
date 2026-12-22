namespace Gap {
namespace Math {

igMetaObject *igExtendByFunctionList::_Meta;

igExtendByFunctionList *igExtendByFunctionList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igExtendByFunctionList *)_Meta->createInstance(pool);
}

igMetaObject *igExtendByFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igExtendByFunctionList::retrieveVTablePointer()
{
    igExtendByFunctionList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igExtendByFunctionList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igExtendByFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igExtendByFunctionList",
        sizeof(igExtendByFunctionList),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
