namespace Gap {
namespace Sg {

igBoundingBoxesMaker *igBoundingBoxesMaker::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igBoundingBoxesMaker *)_Meta->createInstance(pool);
}

igMetaObject *igBoundingBoxesMaker::_Meta;
igMetaField *igBoundingBoxesMaker::k_time;
igMetaField *igBoundingBoxesMaker::k_useWholeAnimation;
igMetaField *igBoundingBoxesMaker::k_setBoundingBoxes;
igMetaField *igBoundingBoxesMaker::k_skinnedBox;
igMetaField *igBoundingBoxesMaker::k_bboxList;
igMetaField *igBoundingBoxesMaker::k_preserveActorBoxes;
igMetaField *igBoundingBoxesMaker::k_exclusionList;
igMetaField *igBoundingBoxesMaker::k_metaObjectList;

igMetaObject *igBoundingBoxesMaker::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBoundingBoxesMaker::retrieveVTablePointer()
{
    igBoundingBoxesMaker temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBoundingBoxesMaker::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBoundingBoxesMaker::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAABox::arkRegister, igObjectStringMap::arkRegister, igStringObj::arkRegister, igMetaObjectList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igBoundingBoxesMaker",
        sizeof(igBoundingBoxesMaker),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igBoundingBoxesMaker::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_time", "_useWholeAnimation", "_setBoundingBoxes", "_skinnedBox", "_bboxList", "_preserveActorBoxes", "_exclusionList", "_metaObjectList" };
    static igMetaField **enumStorage[] = { &k_time, &k_useWholeAnimation, &k_setBoundingBoxes, &k_skinnedBox, &k_bboxList, &k_preserveActorBoxes, &k_exclusionList, &k_metaObjectList };
    static int offsets[] = { 8, 16, 17, 20, 24, 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igAABox::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igObjectStringMap::getClassTypeLazy();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igStringObj::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igMetaObjectList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
