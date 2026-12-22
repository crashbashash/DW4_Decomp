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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPlane::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPlane::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Math::igVolume::arkRegisterInternal,
        Gap::Math::igVolume::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPlane",
        sizeof(igPlane),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        0
    );
}

void igPlane::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool };
    static const char *names[] = { "_norm", "_offset", "_octant" };
    static igMetaField **enumStorage[] = { &k_norm, &k_offset, &k_octant };
    static int offsets[] = { 8, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())IG_MATH_SPATIAL_REGION_GetMetaEnum;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

void igPlane::arkRegisterUser()
{
    userRegister();
}
}
}
