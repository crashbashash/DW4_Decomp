namespace Gap {
namespace Gfx {

igMetaObject *igVisualContextList::_Meta;

igVisualContextList *igVisualContextList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igVisualContextList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igVisualContextList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVisualContextList::retrieveVTablePointer()
{
    igVisualContextList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igVisualContextList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igVisualContextList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gfx::igVisualContext::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNonRefCountedObjectList::arkRegisterInternal,
        Gap::Core::igNonRefCountedObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igVisualContextList",
        sizeof(igVisualContextList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

