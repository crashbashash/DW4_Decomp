namespace Gap {
namespace Math {

igMetaObject *igSphere::_Meta;
igMetaField *igSphere::k_center;
igMetaField *igSphere::k_radius;

igSphere *igSphere::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igSphere *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igSphere::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igSphere::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igSphere::retrieveVTablePointer()
{
    igSphere temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igSphere::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igSphere::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Math::igVolume::arkRegisterInternal,
        Gap::Math::igVolume::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igSphere",
        sizeof(igSphere),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        0
    );
}

void igSphere::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_center", "_radius" };
    static igMetaField **enumStorage[] = { &k_center, &k_radius };
    static int offsets[] = { 8, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(-1.0f);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

void igSphere::arkRegisterUser()
{
    userRegister();
}
}
}

