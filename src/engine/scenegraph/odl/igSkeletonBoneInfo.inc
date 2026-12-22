namespace Gap {
namespace Sg {

igMetaObject *igSkeletonBoneInfo::_Meta;
igMetaField *igSkeletonBoneInfo::k_parentIdx;
igMetaField *igSkeletonBoneInfo::k_bmIdx;
igMetaField *igSkeletonBoneInfo::k_flags;

igMetaObject *igSkeletonBoneInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igSkeletonBoneInfo::retrieveVTablePointer()
{
    igSkeletonBoneInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igSkeletonBoneInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igSkeletonBoneInfo::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igSkeletonBoneInfo",
        sizeof(igSkeletonBoneInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igSkeletonBoneInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_parentIdx", "_bmIdx", "_flags" };
    static igMetaField **enumStorage[] = { &k_parentIdx, &k_bmIdx, &k_flags };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
