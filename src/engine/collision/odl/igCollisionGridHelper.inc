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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCollisionGridHelper::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCollisionGridHelper::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igCollisionGrid::arkRegister, igMetaObject::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igCollisionGridHelper",
        sizeof(igCollisionGridHelper),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCollisionGridHelper::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_grid", "_staticGroupType" };
    static igMetaField **enumStorage[] = { &k_grid, &k_staticGroupType };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igCollisionGrid::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igMetaObject::getClassTypeLazy();
        metaField->setDefault(igCollisionGroup::getClassTypeSafe());
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
