namespace Gap {
namespace Collision {

igMetaObject *igCollisionCellList::_Meta;

igMetaObject *igCollisionCellList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCollisionCellList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCollisionCellList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igCollisionCell::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igCollisionCellList",
        sizeof(igCollisionCellList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
