namespace Gap {
namespace Sg {

igMetaObject *igTransformRecorder::_Meta;
igMetaField *igTransformRecorder::k_m;
igMetaField *igTransformRecorder::k_mvm;

igMetaObject *igTransformRecorder::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTransformRecorder::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTransformRecorder::retrieveVTablePointer()
{
    igTransformRecorder temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTransformRecorder::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTransformRecorder::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "igTransformRecorder",
        sizeof(igTransformRecorder),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igTransformRecorder::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool };
    static const char *names[] = { "_m", "_mvm" };
    static igMetaField **enumStorage[] = { &k_m, &k_mvm };
    static int offsets[] = { 32, 96 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
