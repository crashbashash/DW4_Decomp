namespace Gap {
namespace Viewer {

igMetaObject *igActorManagerParams::_Meta;
igMetaField *igActorManagerParams::k_skelOnly;
igMetaField *igActorManagerParams::k_skelAndSkin;

igMetaObject *igActorManagerParams::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igActorManagerParams::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igActorManagerParams::retrieveVTablePointer()
{
    igActorManagerParams temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igActorManagerParams::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igActorManagerParams::arkRegisterInternal()
{
    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igModel::arkRegisterInternal,
        igModel::getClassMeta,
        getClassMetaSafe,
        "igActorManagerParams",
        sizeof(igActorManagerParams),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igActorManagerParams::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_skelOnly", "_skelAndSkin" };
    static igMetaField **enumStorage[] = { &k_skelOnly, &k_skelAndSkin };
    static int offsets[] = { 12, 13 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

