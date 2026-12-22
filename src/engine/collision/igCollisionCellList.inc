namespace Gap {
namespace Collision {

igMetaObject *igCollisionCellList::_Meta;

igMetaObject *igCollisionCellList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCollisionCellList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCollisionCellList::retrieveVTablePointer()
{
    igCollisionCellList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCollisionCellList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCollisionCellList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Collision::igCollisionCell::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCollisionCellList",
        sizeof(igCollisionCellList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

