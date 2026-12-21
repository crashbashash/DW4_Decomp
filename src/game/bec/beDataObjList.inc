namespace Gap {
namespace Bec {

igMetaObject *beDataObjList::_Meta;

beDataObjList *beDataObjList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beDataObjList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beDataObjList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beDataObjList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDataObjList::retrieveVTablePointer()
{
    beDataObjList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beDataObjList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beDataObjList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igNamedObject::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beDataObjList",
        sizeof(beDataObjList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

