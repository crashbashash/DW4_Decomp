namespace Gap {
namespace Bec {

igMetaObject *beCameraBoxData::_Meta;
igMetaField *beCameraBoxData::k_switch;
igMetaField *beCameraBoxData::k_geometryList;
igMetaField *beCameraBoxData::k_transformList;
igMetaField *beCameraBoxData::k_eyePosList;
igMetaField *beCameraBoxData::k_intPosList;

igMetaObject *beCameraBoxData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCameraBoxData::retrieveVTablePointer()
{
    beCameraBoxData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beCameraBoxData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCameraBoxData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igSwitch::arkRegister, igGeometryList::arkRegister, igTransformList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beCameraBoxData",
        sizeof(beCameraBoxData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beCameraBoxData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_switch", "_geometryList", "_transformList", "_eyePosList", "_intPosList" };
    static igMetaField **enumStorage[] = { &k_switch, &k_geometryList, &k_transformList, &k_eyePosList, &k_intPosList };
    static int offsets[] = { 8, 12, 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igSwitch::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igGeometryList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igTransformList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igTransformList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igTransformList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

