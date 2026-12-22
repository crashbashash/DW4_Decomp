namespace Gap {
namespace Math {

igMetaObject *igAABox::_Meta;
igMetaField *igAABox::k_min;
igMetaField *igAABox::k_max;

igAABox *igAABox::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igAABox *)_Meta->createInstance(pool);
}

igMetaObject *igAABox::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAABox::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAABox::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVolume::arkRegisterInternal,
        igVolume::getClassMeta,
        getClassMetaSafe,
        "igAABox",
        sizeof(igAABox),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        0
    );
}

void igAABox::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_min", "_max" };
    static igMetaField **enumStorage[] = { &k_min, &k_max };
    static int offsets[] = { 8, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(igVec3f(IGMAXFLOAT, IGMAXFLOAT, IGMAXFLOAT));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(igVec3f(-IGMAXFLOAT, -IGMAXFLOAT, -IGMAXFLOAT));
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igAABox::arkRegisterUser()
{
    userRegister();
}
}
}
