namespace Gap {
namespace Sg {

igMetaObject *igSkeleton::_Meta;
igMetaField *igSkeleton::k_boneInfoList;
igMetaField *igSkeleton::k_invJointArray;
igMetaField *igSkeleton::k_jointCount;

igMetaObject *igSkeleton::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igSkeleton::retrieveVTablePointer()
{
    igSkeleton temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igSkeleton::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igSkeleton::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igSkeletonBoneInfoList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igAnimationHierarchy::arkRegisterInternal,
        igAnimationHierarchy::getClassMeta,
        getClassMetaSafe,
        "igSkeleton",
        sizeof(igSkeleton),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igSkeleton::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_boneInfoList", "_invJointArray", "_jointCount" };
    static igMetaField **enumStorage[] = { &k_boneInfoList, &k_invJointArray, &k_jointCount };
    static int offsets[] = { 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igSkeletonBoneInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_memType = igMatrix44fMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
