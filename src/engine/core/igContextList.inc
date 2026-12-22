namespace Gap {
namespace Core {

igMetaObject *igContextList::_Meta;

igContextList *igContextList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igContextList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igContextList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igContextList::retrieveVTablePointer()
{
    igContextList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igContextList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igContextList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igContext::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNonRefCountedObjectList::arkRegisterInternal,
        Gap::Core::igNonRefCountedObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igContextList",
        sizeof(igContextList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

