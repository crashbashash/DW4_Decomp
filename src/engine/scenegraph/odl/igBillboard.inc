namespace Gap {
namespace Sg {

igMetaObject *igBillboard::_Meta;
igMetaField *igBillboard::k_mode;
igMetaField *igBillboard::k_axis;
igMetaField *igBillboard::k_origin;
igMetaField *igBillboard::k_mvm;

igMetaObject *igBillboard::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBillboard::retrieveVTablePointer()
{
    igBillboard temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBillboard::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBillboard::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igModelViewMatrixAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "igBillboard",
        sizeof(igBillboard),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igBillboard::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_mode", "_axis", "_origin", "_mvm" };
    static igMetaField **enumStorage[] = { &k_mode, &k_axis, &k_origin, &k_mvm };
    static int offsets[] = { 32, 36, 48, 60 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 1.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igModelViewMatrixAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
