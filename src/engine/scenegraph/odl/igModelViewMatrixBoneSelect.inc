namespace Gap {
namespace Sg {

igModelViewMatrixBoneSelect *igModelViewMatrixBoneSelect::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igModelViewMatrixBoneSelect *)_Meta->createInstance(pool);
}

igMetaObject *igModelViewMatrixBoneSelect::_Meta;
igMetaField *igModelViewMatrixBoneSelect::k_matrixIndex;

igMetaObject *igModelViewMatrixBoneSelect::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igModelViewMatrixBoneSelect::retrieveVTablePointer()
{
    igModelViewMatrixBoneSelect temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igModelViewMatrixBoneSelect::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igModelViewMatrixBoneSelect::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "igModelViewMatrixBoneSelect",
        sizeof(igModelViewMatrixBoneSelect),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igModelViewMatrixBoneSelect::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_matrixIndex" };
    static igMetaField **enumStorage[] = { &k_matrixIndex };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
