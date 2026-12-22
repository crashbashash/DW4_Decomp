namespace Gap {
namespace Collision {

igMetaObject *igCollisionGroup::_Meta;
igMetaField *igCollisionGroup::k_transform;
igMetaField *igCollisionGroup::k_position;
igMetaField *igCollisionGroup::k_lastPosition;
igMetaField *igCollisionGroup::k_collisionPosition;
igMetaField *igCollisionGroup::k_direction;
igMetaField *igCollisionGroup::k_radius;
igMetaField *igCollisionGroup::k_time;
igMetaField *igCollisionGroup::k_collisionCells;

igMetaObject *igCollisionGroup::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCollisionGroup::retrieveVTablePointer()
{
    igCollisionGroup temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCollisionGroup::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCollisionGroup::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Sg::igTransform::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Sg::igGroup::arkRegisterInternal,
        Gap::Sg::igGroup::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCollisionGroup",
        sizeof(igCollisionGroup),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCollisionGroup::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_transform", "_position", "_lastPosition", "_collisionPosition", "_direction", "_radius", "_time", "_collisionCells" };
    static igMetaField **enumStorage[] = { &k_transform, &k_position, &k_lastPosition, &k_collisionPosition, &k_direction, &k_radius, &k_time, &k_collisionCells };
    static int offsets[] = { 32, 36, 48, 60, 72, 84, 88, 92 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Sg::igTransform::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
