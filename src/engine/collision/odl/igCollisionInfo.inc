namespace Gap {
namespace Collision {

igMetaObject *igCollisionInfo::_Meta;
igMetaField *igCollisionInfo::k_grid;

igCollisionInfo *igCollisionInfo::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igCollisionInfo *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igCollisionInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCollisionInfo::retrieveVTablePointer()
{
    igCollisionInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCollisionInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCollisionInfo::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Collision::igCollisionGrid::arkRegister, 0 };

    CollisionLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igInfo::arkRegisterInternal,
        Gap::Core::igInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCollisionInfo",
        sizeof(igCollisionInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCollisionInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_grid" };
    static igMetaField **enumStorage[] = { &k_grid };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Collision::igCollisionGrid::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
