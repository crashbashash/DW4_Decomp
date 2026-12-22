namespace Gap {
namespace Math {

igMetaObject *igIntersectionFunctionList::_Meta;

igIntersectionFunctionList *igIntersectionFunctionList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igIntersectionFunctionList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igIntersectionFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIntersectionFunctionList::retrieveVTablePointer()
{
    igIntersectionFunctionList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igIntersectionFunctionList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igIntersectionFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igDataList::arkRegisterInternal,
        Gap::Core::igDataList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igIntersectionFunctionList",
        sizeof(igIntersectionFunctionList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

