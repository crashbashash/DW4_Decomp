namespace Gap {
namespace Sg {

igMetaObject *igAnimationTransitionDefinition::_Meta;
igMetaField *igAnimationTransitionDefinition::k_baseAnimation;
igMetaField *igAnimationTransitionDefinition::k_transitionPointList;
igMetaField *igAnimationTransitionDefinition::k_params;

igMetaObject *igAnimationTransitionDefinition::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationTransitionDefinition::retrieveVTablePointer()
{
    igAnimationTransitionDefinition temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationTransitionDefinition::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationTransitionDefinition::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimation::arkRegister, igAnimationTransitionPointList::arkRegister, igAnimationTransitionParams::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igAnimationTransitionDefinition",
        sizeof(igAnimationTransitionDefinition),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igAnimationTransitionDefinition::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_baseAnimation", "_transitionPointList", "_params" };
    static igMetaField **enumStorage[] = { &k_baseAnimation, &k_transitionPointList, &k_params };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAnimation::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igAnimationTransitionPointList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igAnimationTransitionParams::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
