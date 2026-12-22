namespace Gap {
namespace Sg {

igMetaObject *igAnimationTrack::_Meta;
igMetaField *igAnimationTrack::k_source;
igMetaField *igAnimationTrack::k_constantQuaternion;
igMetaField *igAnimationTrack::k_constantTranslation;

igMetaObject *igAnimationTrack::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationTrack::retrieveVTablePointer()
{
    igAnimationTrack temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationTrack::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationTrack::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTransformSource::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igAnimationTrack",
        sizeof(igAnimationTrack),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igAnimationTrack::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_source", "_constantQuaternion", "_constantTranslation" };
    static igMetaField **enumStorage[] = { &k_source, &k_constantQuaternion, &k_constantTranslation };
    static int offsets[] = { 12, 16, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igTransformSource::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
