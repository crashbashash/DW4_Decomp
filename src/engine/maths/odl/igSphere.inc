namespace Gap {
namespace Math {

igMetaObject *igSphere::_Meta;
igMetaField *igSphere::k_center;
igMetaField *igSphere::k_radius;

igSphere *igSphere::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igSphere *)_Meta->createInstance(pool);
}

igMetaObject *igSphere::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igSphere::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igSphere::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVolume::arkRegisterInternal,
        igVolume::getClassMeta,
        getClassMetaSafe,
        "igSphere",
        sizeof(igSphere),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        0
    );
}

void igSphere::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_center", "_radius" };
    static igMetaField **enumStorage[] = { &k_center, &k_radius };
    static int offsets[] = { 8, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(-1.0f);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igSphere::arkRegisterUser()
{
    userRegister();
}
}
}
