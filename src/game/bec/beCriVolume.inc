namespace Gap {
namespace Bec {

igMetaObject *beCriVolume::_Meta;
igMetaField *beCriVolume::k_isExec;
igMetaField *beCriVolume::k_max;
igMetaField *beCriVolume::k_current;
igMetaField *beCriVolume::k_sta;
igMetaField *beCriVolume::k_end;
igMetaField *beCriVolume::k_unit;

igMetaObject *beCriVolume::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beCriVolume::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCriVolume::retrieveVTablePointer()
{
    beCriVolume temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beCriVolume::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCriVolume::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beCriVolume",
        sizeof(beCriVolume),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beCriVolume::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_isExec", "_max", "_current", "_sta", "_end", "_unit" };
    static igMetaField **enumStorage[] = { &k_isExec, &k_max, &k_current, &k_sta, &k_end, &k_unit };
    static int offsets[] = { 8, 12, 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

