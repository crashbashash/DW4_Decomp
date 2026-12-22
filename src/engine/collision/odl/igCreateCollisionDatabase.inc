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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCreateCollisionDatabase::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCreateCollisionDatabase::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { igMetaObject_EnsureRegistered, Gap::Collision::igCollisionGrid::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Opt::igOptBase::arkRegisterInternal,
        Gap::Opt::igOptBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCreateCollisionDatabase",
        sizeof(igCreateCollisionDatabase),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCreateCollisionDatabase::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_gridType", "_staticGroupType", "_sizeX", "_sizeY", "_sizeZ", "_fileName", "_grid" };
    static igMetaField **enumStorage[] = { &k_gridType, &k_staticGroupType, &k_sizeX, &k_sizeY, &k_sizeZ, &k_fileName, &k_grid };
    static int offsets[] = { 60, 64, 40, 44, 48, 52, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)igMetaObject_GetOrCreateMetaObject();
        metaField->setDefault((igObject *)Gap::Collision::igCollisionGrid::getClassTypeSafe());
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)igMetaObject_GetOrCreateMetaObject();
        metaField->setDefault((igObject *)Gap::Collision::igCollisionGroup::getClassTypeSafe());
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(1);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(0);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Collision::igCollisionGrid::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
