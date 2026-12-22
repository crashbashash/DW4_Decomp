namespace Gap {
namespace Collision {

igMetaObject *igCollisionGrid::_Meta;
igMetaField *igCollisionGrid::k_cells;
igMetaField *igCollisionGrid::k_activeCells;
igMetaField *igCollisionGrid::k_processedCells;
igMetaField *igCollisionGrid::k_checkedGroups;
igMetaField *igCollisionGrid::k_dynamicCollisions;
igMetaField *igCollisionGrid::k_staticCollisions;
igMetaField *igCollisionGrid::k_lostGroups;
igMetaField *igCollisionGrid::k_sizeX;
igMetaField *igCollisionGrid::k_sizeY;
igMetaField *igCollisionGrid::k_sizeZ;
igMetaField *igCollisionGrid::k_maxRadius;
igMetaField *igCollisionGrid::k_bound;
igMetaField *igCollisionGrid::k_deltas;
igMetaField *igCollisionGrid::k_rate;
igMetaField *igCollisionGrid::k_maxPriority;

igCollisionGrid *igCollisionGrid::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igCollisionGrid *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igCollisionGrid::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCollisionGrid::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCollisionGrid::retrieveVTablePointer()
{
    igCollisionGrid temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCollisionGrid::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCollisionGrid::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Collision::igCollisionCellList::arkRegister, Gap::Collision::igCollisionGroupList::arkRegister, Gap::Math::igAABox::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCollisionGrid",
        sizeof(igCollisionGrid),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCollisionGrid::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_cells", "_activeCells", "_processedCells", "_checkedGroups", "_dynamicCollisions", "_staticCollisions", "_lostGroups", "_sizeX", "_sizeY", "_sizeZ", "_maxRadius", "_bound", "_deltas", "_rate", "_maxPriority" };
    static igMetaField **enumStorage[] = { &k_cells, &k_activeCells, &k_processedCells, &k_checkedGroups, &k_dynamicCollisions, &k_staticCollisions, &k_lostGroups, &k_sizeX, &k_sizeY, &k_sizeZ, &k_maxRadius, &k_bound, &k_deltas, &k_rate, &k_maxPriority };
    static int offsets[] = { 8, 12, 36, 40, 44, 48, 52, 16, 20, 24, 28, 56, 60, 72, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 15);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Collision::igCollisionCellList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Collision::igCollisionCellList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Collision::igCollisionCellList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Collision::igCollisionGroupList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Collision::igCollisionGroupList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Collision::igCollisionGroupList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Collision::igCollisionGroupList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->_metaObject = (int)Gap::Math::igAABox::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 13);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
