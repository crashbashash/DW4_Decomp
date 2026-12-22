namespace Gap {
namespace Sg {

igMetaObject *igObjectPool::_Meta;
igMetaField *igObjectPool::k_freeIndex;
igMetaField *igObjectPool::k_capabilityIncrease;
igMetaField *igObjectPool::k_resetMode;

igMetaObject *igObjectPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igObjectPool::retrieveVTablePointer()
{
    igObjectPool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igObjectPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igObjectPool::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igObjectPool",
        sizeof(igObjectPool),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igObjectPool::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_freeIndex", "_capabilityIncrease", "_resetMode" };
    static igMetaField **enumStorage[] = { &k_freeIndex, &k_capabilityIncrease, &k_resetMode };
    static int offsets[] = { 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(50);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
