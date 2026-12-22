namespace Gap {
namespace Collision {

igMetaObject *igCollisionInfo::_Meta;
igMetaField *igCollisionInfo::k_grid;

igCollisionInfo *igCollisionInfo::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igCollisionInfo *)_Meta->createInstance(pool);
}

igMetaObject *igCollisionInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCollisionInfo::retrieveVTablePointer()
{
    igCollisionInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCollisionInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCollisionInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igCollisionGrid::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfo::arkRegisterInternal,
        igInfo::getClassMeta,
        getClassMetaSafe,
        "igCollisionInfo",
        sizeof(igCollisionInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCollisionInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_grid" };
    static igMetaField **enumStorage[] = { &k_grid };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igCollisionGrid::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
