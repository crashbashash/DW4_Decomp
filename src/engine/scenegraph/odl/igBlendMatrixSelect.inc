namespace Gap {
namespace Sg {

igMetaObject *igBlendMatrixSelect::_Meta;
igMetaField *igBlendMatrixSelect::k_blendMatrixIndices;
igMetaField *igBlendMatrixSelect::k_skeletonTransform;
igMetaField *igBlendMatrixSelect::k_skeletonInverseTransform;

igMetaObject *igBlendMatrixSelect::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBlendMatrixSelect::retrieveVTablePointer()
{
    igBlendMatrixSelect temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBlendMatrixSelect::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBlendMatrixSelect::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igIntList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igAttrSet::arkRegisterInternal,
        igAttrSet::getClassMeta,
        getClassMetaSafe,
        "igBlendMatrixSelect",
        sizeof(igBlendMatrixSelect),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igBlendMatrixSelect::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool };
    static const char *names[] = { "_blendMatrixIndices", "_skeletonTransform", "_skeletonInverseTransform" };
    static igMetaField **enumStorage[] = { &k_blendMatrixIndices, &k_skeletonTransform, &k_skeletonInverseTransform };
    static int offsets[] = { 40, 44, 108 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
