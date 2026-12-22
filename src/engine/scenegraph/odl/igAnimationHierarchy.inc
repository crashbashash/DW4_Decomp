namespace Gap {
namespace Sg {

igMetaObject *igAnimationHierarchy::_Meta;
igMetaField *igAnimationHierarchy::k_boneTranslationArray;

igMetaObject *igAnimationHierarchy::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAnimationHierarchy::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igAnimationHierarchy::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationHierarchy::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igAnimationHierarchy",
        sizeof(igAnimationHierarchy),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igAnimationHierarchy::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMemoryRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_boneTranslationArray" };
    static igMetaField **enumStorage[] = { &k_boneTranslationArray };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_memType = igVec3fMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
