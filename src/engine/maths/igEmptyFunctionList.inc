namespace Gap {
namespace Math {

igMetaObject *igEmptyFunctionList::_Meta;

igEmptyFunctionList *igEmptyFunctionList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igEmptyFunctionList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igEmptyFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEmptyFunctionList::retrieveVTablePointer()
{
    igEmptyFunctionList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igEmptyFunctionList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igEmptyFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igDataList::arkRegisterInternal,
        Gap::Core::igDataList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igEmptyFunctionList",
        sizeof(igEmptyFunctionList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

