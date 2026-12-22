namespace Gap {
namespace Math {

igMetaObject *igContainsFunctionList::_Meta;

igContainsFunctionList *igContainsFunctionList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igContainsFunctionList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igContainsFunctionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igContainsFunctionList::retrieveVTablePointer()
{
    igContainsFunctionList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igContainsFunctionList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igContainsFunctionList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igDataList::arkRegisterInternal,
        Gap::Core::igDataList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igContainsFunctionList",
        sizeof(igContainsFunctionList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

