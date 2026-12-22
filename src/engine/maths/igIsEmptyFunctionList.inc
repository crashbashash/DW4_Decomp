namespace Gap {
namespace Math {

igMetaObject *igIsEmptyFunctionList::_Meta;

igIsEmptyFunctionList *igIsEmptyFunctionList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igIsEmptyFunctionList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igIsEmptyFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIsEmptyFunctionList::retrieveVTablePointer()
{
    igIsEmptyFunctionList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igIsEmptyFunctionList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igIsEmptyFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igDataList::arkRegisterInternal,
        Gap::Core::igDataList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igIsEmptyFunctionList",
        sizeof(igIsEmptyFunctionList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

