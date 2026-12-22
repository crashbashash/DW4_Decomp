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

igCollisionGrid *igCollisionGrid::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igCollisionGrid *)_Meta->createInstance(pool);
}

igMetaObject *igCollisionGrid::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCollisionGrid::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCollisionGrid::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igCollisionCellList::arkRegister, igCollisionGroupList::arkRegister, igAABox::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igCollisionGrid",
        sizeof(igCollisionGrid),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCollisionGrid::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_cells", "_activeCells", "_processedCells", "_checkedGroups", "_dynamicCollisions", "_staticCollisions", "_lostGroups", "_sizeX", "_sizeY", "_sizeZ", "_maxRadius", "_bound", "_deltas", "_rate", "_maxPriority" };
    static igMetaField **enumStorage[] = { &k_cells, &k_activeCells, &k_processedCells, &k_checkedGroups, &k_dynamicCollisions, &k_staticCollisions, &k_lostGroups, &k_sizeX, &k_sizeY, &k_sizeZ, &k_maxRadius, &k_bound, &k_deltas, &k_rate, &k_maxPriority };
    static int offsets[] = { 8, 12, 36, 40, 44, 48, 52, 16, 20, 24, 28, 56, 60, 72, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 15);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igCollisionCellList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igCollisionCellList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igCollisionCellList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igCollisionGroupList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igCollisionGroupList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igCollisionGroupList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igCollisionGroupList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = igAABox::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
