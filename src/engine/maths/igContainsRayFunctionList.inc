namespace Gap {
namespace Math {

igMetaObject *igContainsRayFunctionList::_Meta;

igContainsRayFunctionList *igContainsRayFunctionList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igContainsRayFunctionList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igContainsRayFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igContainsRayFunctionList::retrieveVTablePointer()
{
    igContainsRayFunctionList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igContainsRayFunctionList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igContainsRayFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igDataList::arkRegisterInternal,
        Gap::Core::igDataList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igContainsRayFunctionList",
        sizeof(igContainsRayFunctionList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

