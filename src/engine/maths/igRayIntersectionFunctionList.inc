namespace Gap {
namespace Math {

igMetaObject *igRayIntersectionFunctionList::_Meta;

igRayIntersectionFunctionList *igRayIntersectionFunctionList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igRayIntersectionFunctionList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igRayIntersectionFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRayIntersectionFunctionList::retrieveVTablePointer()
{
    igRayIntersectionFunctionList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igRayIntersectionFunctionList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igRayIntersectionFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igDataList::arkRegisterInternal,
        Gap::Core::igDataList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igRayIntersectionFunctionList",
        sizeof(igRayIntersectionFunctionList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

