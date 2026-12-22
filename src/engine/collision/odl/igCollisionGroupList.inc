namespace Gap {
namespace Collision {

igMetaObject *igCollisionGroupList::_Meta;

igMetaObject *igCollisionGroupList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCollisionGroupList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCollisionGroupList::retrieveVTablePointer()
{
    igCollisionGroupList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCollisionGroupList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCollisionGroupList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igCollisionGroup::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igCollisionGroupList",
        sizeof(igCollisionGroupList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
