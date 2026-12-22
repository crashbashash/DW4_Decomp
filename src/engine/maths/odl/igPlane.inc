namespace Gap {
namespace Math {

igMetaObject *igPlane::_Meta;
igMetaField *igPlane::k_norm;
igMetaField *igPlane::k_offset;
igMetaField *igPlane::k_octant;

igMetaObject *igPlane::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPlane::retrieveVTablePointer()
{
    igPlane temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPlane::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPlane::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVolume::arkRegisterInternal,
        igVolume::getClassMeta,
        getClassMetaSafe,
        "igPlane",
        sizeof(igPlane),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        0
    );
}

void igPlane::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool };
    static const char *names[] = { "_norm", "_offset", "_octant" };
    static igMetaField **enumStorage[] = { &k_norm, &k_offset, &k_octant };
    static int offsets[] = { 8, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_getMetaEnumFunction = IG_MATH_SPATIAL_REGION_GetMetaEnum;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igPlane::arkRegisterUser()
{
    userRegister();
}
}
}
