namespace Gap {
namespace Core {

igMetaObject *igContextExtInfoList::_Meta;

igContextExtInfoList *igContextExtInfoList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igContextExtInfoList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igContextExtInfoList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igContextExtInfoList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igContextExtInfoList::retrieveVTablePointer()
{
    igContextExtInfoList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igContextExtInfoList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igContextExtInfoList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igContextExtInfo::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igContextExtInfoList",
        sizeof(igContextExtInfoList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

