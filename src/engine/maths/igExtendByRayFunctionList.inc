namespace Gap {
namespace Math {

igMetaObject *igExtendByRayFunctionList::_Meta;

igExtendByRayFunctionList *igExtendByRayFunctionList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igExtendByRayFunctionList *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igExtendByRayFunctionList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igExtendByRayFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igDataList::arkRegisterInternal,
        Gap::Core::igDataList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igExtendByRayFunctionList",
        sizeof(igExtendByRayFunctionList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

