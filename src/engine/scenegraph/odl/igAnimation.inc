namespace Gap {
namespace Sg {

igAnimation *igAnimation::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igAnimation *)_Meta->createInstance(pool);
}

igMetaObject *igAnimation::_Meta;
igMetaField *igAnimation::k_priority;
igMetaField *igAnimation::k_bindingList;
igMetaField *igAnimation::k_trackList;
igMetaField *igAnimation::k_transitionList;
igMetaField *igAnimation::k_keyFrameTimeOffset;
igMetaField *igAnimation::k_startTime;
igMetaField *igAnimation::k_duration;
igMetaField *igAnimation::k_useAnimationTransBoolArray;

igMetaObject *igAnimation::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAnimation::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimation::retrieveVTablePointer()
{
    igAnimation temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimation::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimation::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationBindingList::arkRegister, igAnimationTrackList::arkRegister, igAnimationTransitionDefinitionList::arkRegister, igBitMask::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igAnimation",
        sizeof(igAnimation),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igAnimation::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_priority", "_bindingList", "_trackList", "_transitionList", "_keyFrameTimeOffset", "_startTime", "_duration", "_useAnimationTransBoolArray" };
    static igMetaField **enumStorage[] = { &k_priority, &k_bindingList, &k_trackList, &k_transitionList, &k_keyFrameTimeOffset, &k_startTime, &k_duration, &k_useAnimationTransBoolArray };
    static int offsets[] = { 12, 16, 20, 24, 32, 40, 48, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igAnimationBindingList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igAnimationTrackList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igAnimationTransitionDefinitionList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igBitMask::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
