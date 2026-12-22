namespace Gap {
namespace Sg {

igMetaObject *igAnimationTransitionParams::_Meta;
igMetaField *igAnimationTransitionParams::k_startRatio;
igMetaField *igAnimationTransitionParams::k_endRatio;
igMetaField *igAnimationTransitionParams::k_duration;
igMetaField *igAnimationTransitionParams::k_targetStartTime;

igMetaObject *igAnimationTransitionParams::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAnimationTransitionParams::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationTransitionParams::retrieveVTablePointer()
{
    igAnimationTransitionParams temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationTransitionParams::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationTransitionParams::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igAnimationTransitionParams",
        sizeof(igAnimationTransitionParams),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igAnimationTransitionParams::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_startRatio", "_endRatio", "_duration", "_targetStartTime" };
    static igMetaField **enumStorage[] = { &k_startRatio, &k_endRatio, &k_duration, &k_targetStartTime };
    static int offsets[] = { 8, 12, 16, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
