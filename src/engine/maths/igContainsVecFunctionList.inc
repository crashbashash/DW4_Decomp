namespace Gap {
namespace Math {

igMetaObject *igContainsVecFunctionList::_Meta;

igContainsVecFunctionList *igContainsVecFunctionList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igContainsVecFunctionList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igContainsVecFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igContainsVecFunctionList::retrieveVTablePointer()
{
    igContainsVecFunctionList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igContainsVecFunctionList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igContainsVecFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igDataList::arkRegisterInternal,
        Gap::Core::igDataList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igContainsVecFunctionList",
        sizeof(igContainsVecFunctionList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

