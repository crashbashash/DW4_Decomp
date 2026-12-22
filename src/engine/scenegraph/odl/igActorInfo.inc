namespace Gap {
namespace Sg {

igMetaObject *igActorInfo::_Meta;
igMetaField *igActorInfo::k_actor;
igMetaField *igActorInfo::k_actorList;
igMetaField *igActorInfo::k_animationDatabase;
igMetaField *igActorInfo::k_combinerList;
igMetaField *igActorInfo::k_appearanceList;

igMetaObject *igActorInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igActorInfo::retrieveVTablePointer()
{
    igActorInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igActorInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igActorInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igActor::arkRegister, igActorList::arkRegister, igAnimationDatabase::arkRegister, igAnimationCombinerList::arkRegister, igAppearanceList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfo::arkRegisterInternal,
        igInfo::getClassMeta,
        getClassMetaSafe,
        "igActorInfo",
        sizeof(igActorInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igActorInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_actor", "_actorList", "_animationDatabase", "_combinerList", "_appearanceList" };
    static igMetaField **enumStorage[] = { &k_actor, &k_actorList, &k_animationDatabase, &k_combinerList, &k_appearanceList };
    static int offsets[] = { 20, 24, 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igActor::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igActorList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igAnimationDatabase::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igAnimationCombinerList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igAppearanceList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
