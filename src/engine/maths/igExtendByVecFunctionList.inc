namespace Gap {
namespace Math {

igMetaObject *igExtendByVecFunctionList::_Meta;

igExtendByVecFunctionList *igExtendByVecFunctionList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igExtendByVecFunctionList *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igExtendByVecFunctionList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igExtendByVecFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igDataList::arkRegisterInternal,
        Gap::Core::igDataList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igExtendByVecFunctionList",
        sizeof(igExtendByVecFunctionList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

