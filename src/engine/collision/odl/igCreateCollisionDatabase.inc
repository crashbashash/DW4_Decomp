namespace Gap {
namespace Collision {

igMetaObject *igCreateCollisionDatabase::_Meta;
igMetaField *igCreateCollisionDatabase::k_gridType;
igMetaField *igCreateCollisionDatabase::k_staticGroupType;
igMetaField *igCreateCollisionDatabase::k_sizeX;
igMetaField *igCreateCollisionDatabase::k_sizeY;
igMetaField *igCreateCollisionDatabase::k_sizeZ;
igMetaField *igCreateCollisionDatabase::k_fileName;
igMetaField *igCreateCollisionDatabase::k_grid;

igMetaObject *igCreateCollisionDatabase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCreateCollisionDatabase::retrieveVTablePointer()
{
    igCreateCollisionDatabase temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCreateCollisionDatabase::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCreateCollisionDatabase::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaObject::arkRegister, igCollisionGrid::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igOptBase::arkRegisterInternal,
        igOptBase::getClassMeta,
        getClassMetaSafe,
        "igCreateCollisionDatabase",
        sizeof(igCreateCollisionDatabase),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCreateCollisionDatabase::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_gridType", "_staticGroupType", "_sizeX", "_sizeY", "_sizeZ", "_fileName", "_grid" };
    static igMetaField **enumStorage[] = { &k_gridType, &k_staticGroupType, &k_sizeX, &k_sizeY, &k_sizeZ, &k_fileName, &k_grid };
    static int offsets[] = { 60, 64, 40, 44, 48, 52, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igMetaObject::getClassTypeLazy();
        metaField->setDefault(igCollisionGrid::getClassTypeSafe());
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igMetaObject::getClassTypeLazy();
        metaField->setDefault(igCollisionGroup::getClassTypeSafe());
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(1);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(0);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igCollisionGrid::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
