namespace Gap {
namespace Gfx {

igMetaObject *igCustomStateCollectionList::_Meta;

igCustomStateCollectionList *igCustomStateCollectionList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igCustomStateCollectionList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igCustomStateCollectionList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCustomStateCollectionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCustomStateCollectionList::retrieveVTablePointer()
{
    igCustomStateCollectionList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCustomStateCollectionList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCustomStateCollectionList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gfx::igCustomStateCollection::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCustomStateCollectionList",
        sizeof(igCustomStateCollectionList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

