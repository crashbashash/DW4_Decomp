namespace Gap {
namespace Bec {

igMetaObject *beLOA::_Meta;
igMetaField *beLOA::k_range;
igMetaField *beLOA::k_maxAlpha;
igMetaField *beLOA::k_addAlpha;
igMetaField *beLOA::k_oldTime;
igMetaField *beLOA::k_status;
igMetaField *beLOA::k_color;
igMetaField *beLOA::k_overrideAttrList;
igMetaField *beLOA::k_blendStateAttr;
igMetaField *beLOA::k_blendFunctionAttr;
igMetaField *beLOA::k_colorAttr;

igMetaObject *beLOA::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLOA::retrieveVTablePointer()
{
    beLOA temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beLOA::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLOA::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttrList::arkRegister, igBlendStateAttr::arkRegister, igBlendFunctionAttr::arkRegister, igColorAttr::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "beLOA",
        sizeof(beLOA),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        regFunctions
    );
}

void beLOA::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_range", "_maxAlpha", "_addAlpha", "_oldTime", "_status", "_color", "_overrideAttrList", "_blendStateAttr", "_blendFunctionAttr", "_colorAttr" };
    static igMetaField **enumStorage[] = { &k_range, &k_maxAlpha, &k_addAlpha, &k_oldTime, &k_status, &k_color, &k_overrideAttrList, &k_blendStateAttr, &k_blendFunctionAttr, &k_colorAttr };
    static int offsets[] = { 32, 36, 40, 48, 56, 60, 76, 80, 84, 88 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 10);
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(igVec4f(1.0f, 1.0f, 1.0f, 1.0f));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igBlendStateAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igBlendFunctionAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igColorAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void beLOA::arkRegisterUser()
{
    userRegister();
}
}
}

