namespace Gap {
namespace Sg {

igSceneInfo *igSceneInfo::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igSceneInfo *)_Meta->createInstance(pool);
}

igMetaObject *igSceneInfo::_Meta;
igMetaField *igSceneInfo::k_sceneGraph;
igMetaField *igSceneInfo::k_textures;
igMetaField *igSceneInfo::k_cameras;
igMetaField *igSceneInfo::k_animationBegin;
igMetaField *igSceneInfo::k_animationEnd;
igMetaField *igSceneInfo::k_upVector;
igMetaField *igSceneInfo::k_sceneGraphList;

igMetaObject *igSceneInfo::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igSceneInfo::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igSceneInfo::retrieveVTablePointer()
{
    igSceneInfo temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igSceneInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igSceneInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNode::arkRegister, igTextureList::arkRegister, igGraphPathList::arkRegister, igNodeList::arkRegister, 0 };

    _libIGSg_Init();
    return igArkRegister(
        false,
        &_Meta,
        igInfo::arkRegisterInternal,
        igInfo::getClassMeta,
        getClassMetaSafe,
        "igSceneInfo",
        sizeof(igSceneInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igSceneInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_sceneGraph", "_textures", "_cameras", "_animationBegin", "_animationEnd", "_upVector", "_sceneGraphList" };
    static igMetaField **enumStorage[] = { &k_sceneGraph, &k_textures, &k_cameras, &k_animationBegin, &k_animationEnd, &k_upVector, &k_sceneGraphList };
    static int offsets[] = { 20, 24, 28, 32, 40, 48, 60 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNode::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igTextureList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_deepCopyMethod = igMetaField::kCopyByValue;
        metaField->_shallowCopyMethod = igMetaField::kCopyByValueShallow;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igGraphPathList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_deepCopyMethod = igMetaField::kCopyByValue;
        metaField->_shallowCopyMethod = igMetaField::kCopyByValueShallow;
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(igVec3f(0.0f, 1.0f, 0.0f));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igNodeList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
