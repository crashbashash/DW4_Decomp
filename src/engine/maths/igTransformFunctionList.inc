namespace Gap {
namespace Math {

igMetaObject *igTransformFunctionList::_Meta;

igTransformFunctionList *igTransformFunctionList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igTransformFunctionList *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igTransformFunctionList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igTransformFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igDataList::arkRegisterInternal,
        Gap::Core::igDataList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igTransformFunctionList",
        sizeof(igTransformFunctionList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

