namespace Gap {
namespace Math {

igMetaObject *igExtendByFunctionList::_Meta;

igExtendByFunctionList *igExtendByFunctionList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igExtendByFunctionList *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igExtendByFunctionList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igExtendByFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igDataList::arkRegisterInternal,
        Gap::Core::igDataList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igExtendByFunctionList",
        sizeof(igExtendByFunctionList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

