namespace Gap {
namespace Collision {

igMetaObject *igCollisionGridHelper::_Meta;
igMetaField *igCollisionGridHelper::k_grid;
igMetaField *igCollisionGridHelper::k_staticGroupType;

igMetaObject *igCollisionGridHelper::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCollisionGridHelper::retrieveVTablePointer()
{
    igCollisionGridHelper temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCollisionGridHelper::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCollisionGridHelper::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Collision::igCollisionGrid::arkRegister, igMetaObject_EnsureRegistered, 0 };

    CollisionLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCollisionGridHelper",
        sizeof(igCollisionGridHelper),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCollisionGridHelper::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_grid", "_staticGroupType" };
    static igMetaField **enumStorage[] = { &k_grid, &k_staticGroupType };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Collision::igCollisionGrid::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)igMetaObject_GetOrCreateMetaObject();
        metaField->setDefault((igObject *)Gap::Collision::igCollisionGroup::getClassTypeSafe());
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
