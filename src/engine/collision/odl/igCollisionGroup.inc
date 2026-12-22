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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCollisionGroup::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCollisionGroup::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTransform::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "igCollisionGroup",
        sizeof(igCollisionGroup),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCollisionGroup::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_transform", "_position", "_lastPosition", "_collisionPosition", "_direction", "_radius", "_time", "_collisionCells" };
    static igMetaField **enumStorage[] = { &k_transform, &k_position, &k_lastPosition, &k_collisionPosition, &k_direction, &k_radius, &k_time, &k_collisionCells };
    static int offsets[] = { 32, 36, 48, 60, 72, 84, 88, 92 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igTransform::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
