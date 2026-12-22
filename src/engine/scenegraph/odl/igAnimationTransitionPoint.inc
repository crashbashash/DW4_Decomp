namespace Gap {
namespace Sg {

igMetaObject *igAnimationTransitionPoint::_Meta;
igMetaField *igAnimationTransitionPoint::k_transitionTime;
igMetaField *igAnimationTransitionPoint::k_transitionParams;

igMetaObject *igAnimationTransitionPoint::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationTransitionPoint::retrieveVTablePointer()
{
    igAnimationTransitionPoint temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationTransitionPoint::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationTransitionPoint::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationTransitionParams::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igAnimationTransitionPoint",
        sizeof(igAnimationTransitionPoint),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igAnimationTransitionPoint::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_transitionTime", "_transitionParams" };
    static igMetaField **enumStorage[] = { &k_transitionTime, &k_transitionParams };
    static int offsets[] = { 8, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igAnimationTransitionParams::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
