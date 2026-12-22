namespace Gap {
namespace Math {

igMetaObject *igAABox::_Meta;
igMetaField *igAABox::k_min;
igMetaField *igAABox::k_max;

igAABox *igAABox::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igAABox *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igAABox::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAABox::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAABox::retrieveVTablePointer()
{
    igAABox temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igAABox::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igAABox::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Math::igVolume::arkRegisterInternal,
        Gap::Math::igVolume::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igAABox",
        sizeof(igAABox),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        0
    );
}

void igAABox::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_min", "_max" };
    static igMetaField **enumStorage[] = { &k_min, &k_max };
    static int offsets[] = { 8, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(igVec3f(IGMAXFLOAT, IGMAXFLOAT, IGMAXFLOAT));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(igVec3f(-IGMAXFLOAT, -IGMAXFLOAT, -IGMAXFLOAT));
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}

void igAABox::arkRegisterUser()
{
    userRegister();
}
}
}
