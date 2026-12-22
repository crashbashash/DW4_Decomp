namespace Gap {
namespace Viewer {

igMetaObject *igViewModel::_Meta;
igMetaField *igViewModel::k_viewMatrix;
igMetaField *igViewModel::k_ratio;
igMetaField *igViewModel::k_hfov;
igMetaField *igViewModel::k_nearPlane;
igMetaField *igViewModel::k_farPlane;
igMetaField *igViewModel::k_position;
igMetaField *igViewModel::k_direction;
igMetaField *igViewModel::k_viewUpVector;
igMetaField *igViewModel::k_viewLeftVector;
igMetaField *igViewModel::k_sceneUpVector;
igMetaField *igViewModel::k_drawTime;
igMetaField *igViewModel::k_selectedCenter;
igMetaField *igViewModel::k_selectedLength;

igMetaObject *igViewModel::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igViewModel::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewModel::retrieveVTablePointer()
{
    igViewModel temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igViewModel::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igViewModel::arkRegisterInternal()
{
    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igModel::arkRegisterInternal,
        igModel::getClassMeta,
        getClassMetaSafe,
        "igViewModel",
        sizeof(igViewModel),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igViewModel::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_viewMatrix", "_ratio", "_hfov", "_nearPlane", "_farPlane", "_position", "_direction", "_viewUpVector", "_viewLeftVector", "_sceneUpVector", "_drawTime", "_selectedCenter", "_selectedLength" };
    static igMetaField **enumStorage[] = { &k_viewMatrix, &k_ratio, &k_hfov, &k_nearPlane, &k_farPlane, &k_position, &k_direction, &k_viewUpVector, &k_viewLeftVector, &k_sceneUpVector, &k_drawTime, &k_selectedCenter, &k_selectedLength };
    static int offsets[] = { 12, 76, 80, 84, 88, 92, 104, 116, 128, 140, 152, 160, 172 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 13);
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(1.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(45.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(1000.0f);
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 1.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->setDefault(igVec3f(0.0f, 1.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->setDefault(igVec3f(1.0f, 0.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->setDefault(igVec3f(0.0f, 1.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

