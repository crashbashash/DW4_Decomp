namespace Gap {
namespace Core {

igMetaObject *igStringObjList::_Meta;

igStringObjList *igStringObjList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igStringObjList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igStringObjList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igStringObjList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igStringObjList::retrieveVTablePointer()
{
    igStringObjList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igStringObjList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igStringObjList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igStringObj::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igStringObjList",
        sizeof(igStringObjList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

