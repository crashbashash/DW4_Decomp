namespace Gap {
namespace Sg {

igMetaObject *igAnimationSystem::_Meta;
igMetaField *igAnimationSystem::k_animHierarchy;

igMetaObject *igAnimationSystem::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAnimationSystem::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igAnimationSystem::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationSystem::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationHierarchy::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igAnimationSystem",
        sizeof(igAnimationSystem),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igAnimationSystem::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_animHierarchy" };
    static igMetaField **enumStorage[] = { &k_animHierarchy };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAnimationHierarchy::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
