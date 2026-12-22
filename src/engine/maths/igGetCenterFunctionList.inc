namespace Gap {
namespace Math {

igMetaObject *igGetCenterFunctionList::_Meta;

igGetCenterFunctionList *igGetCenterFunctionList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igGetCenterFunctionList *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igGetCenterFunctionList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igGetCenterFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igDataList::arkRegisterInternal,
        Gap::Core::igDataList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igGetCenterFunctionList",
        sizeof(igGetCenterFunctionList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

