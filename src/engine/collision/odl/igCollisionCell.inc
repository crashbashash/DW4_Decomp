namespace Gap {
namespace Collision {

igMetaObject *igCollisionCell::_Meta;
igMetaField *igCollisionCell::k_objects;
igMetaField *igCollisionCell::k_grid;
igMetaField *igCollisionCell::k_box;
igMetaField *igCollisionCell::k_staticCount;
igMetaField *igCollisionCell::k_priority;
igMetaField *igCollisionCell::k_active;

igCollisionCell *igCollisionCell::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igCollisionCell *)_Meta->createInstance(pool);
}

igMetaObject *igCollisionCell::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCollisionCell::retrieveVTablePointer()
{
    igCollisionCell temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCollisionCell::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCollisionCell::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igCollisionGroupList::arkRegister, igCollisionGrid::arkRegister, igAABox::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igCollisionCell",
        sizeof(igCollisionCell),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCollisionCell::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_objects", "_grid", "_box", "_staticCount", "_priority", "_active" };
    static igMetaField **enumStorage[] = { &k_objects, &k_grid, &k_box, &k_staticCount, &k_priority, &k_active };
    static int offsets[] = { 8, 12, 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igCollisionGroupList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igCollisionGrid::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igAABox::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
