namespace Gap {
namespace Sg {

igMetaObject *igAppearance::_Meta;
igMetaField *igAppearance::k_skin;
igMetaField *igAppearance::k_attachedSkins;
igMetaField *igAppearance::k_attachedGraphs;
igMetaField *igAppearance::k_segmentOverrideNameList;
igMetaField *igAppearance::k_segmentOverrideGraphList;

igMetaObject *igAppearance::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAppearance::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAppearance::retrieveVTablePointer()
{
    igAppearance temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAppearance::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAppearance::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igSkin::arkRegister, igSkinList::arkRegister, igModelViewMatrixBoneSelectList::arkRegister, igStringObjList::arkRegister, igNodeList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igAppearance",
        sizeof(igAppearance),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igAppearance::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_skin", "_attachedSkins", "_attachedGraphs", "_segmentOverrideNameList", "_segmentOverrideGraphList" };
    static igMetaField **enumStorage[] = { &k_skin, &k_attachedSkins, &k_attachedGraphs, &k_segmentOverrideNameList, &k_segmentOverrideGraphList };
    static int offsets[] = { 12, 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igSkin::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igSkinList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igModelViewMatrixBoneSelectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igStringObjList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igNodeList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
