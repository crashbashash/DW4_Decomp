namespace Gap {
namespace Collision {

igMetaObject *igCollisionCell::_Meta;
igMetaField *igCollisionCell::k_objects;
igMetaField *igCollisionCell::k_grid;
igMetaField *igCollisionCell::k_box;
igMetaField *igCollisionCell::k_staticCount;
igMetaField *igCollisionCell::k_priority;
igMetaField *igCollisionCell::k_active;

igCollisionCell *igCollisionCell::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igCollisionCell *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCollisionCell::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCollisionCell::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Collision::igCollisionGroupList::arkRegister, Gap::Collision::igCollisionGrid::arkRegister, Gap::Math::igAABox::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCollisionCell",
        sizeof(igCollisionCell),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCollisionCell::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_objects", "_grid", "_box", "_staticCount", "_priority", "_active" };
    static igMetaField **enumStorage[] = { &k_objects, &k_grid, &k_box, &k_staticCount, &k_priority, &k_active };
    static int offsets[] = { 8, 12, 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Collision::igCollisionGroupList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Collision::igCollisionGrid::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Math::igAABox::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
