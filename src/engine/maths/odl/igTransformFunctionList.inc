namespace Gap {
namespace Math {

igMetaObject *igTransformFunctionList::_Meta;

igTransformFunctionList *igTransformFunctionList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igTransformFunctionList *)_Meta->createInstance(pool);
}

igMetaObject *igTransformFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTransformFunctionList::retrieveVTablePointer()
{
    igTransformFunctionList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTransformFunctionList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTransformFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igTransformFunctionList",
        sizeof(igTransformFunctionList),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
