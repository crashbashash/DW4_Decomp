namespace Gap {
namespace Gfx {

igMetaObject *igCustomStateFieldList::_Meta;

igCustomStateFieldList *igCustomStateFieldList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igCustomStateFieldList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igCustomStateFieldList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCustomStateFieldList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCustomStateFieldList::retrieveVTablePointer()
{
    igCustomStateFieldList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCustomStateFieldList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCustomStateFieldList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gfx::igCustomStateField::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCustomStateFieldList",
        sizeof(igCustomStateFieldList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

