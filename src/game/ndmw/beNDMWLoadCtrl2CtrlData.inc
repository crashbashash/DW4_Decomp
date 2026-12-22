namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadCtrl2CtrlData::_Meta;
igMetaField *beNDMWLoadCtrl2CtrlData::k_name;
igMetaField *beNDMWLoadCtrl2CtrlData::k_isTitle;
igMetaField *beNDMWLoadCtrl2CtrlData::k_st0;
igMetaField *beNDMWLoadCtrl2CtrlData::k_st1;
igMetaField *beNDMWLoadCtrl2CtrlData::k_st2;
igMetaField *beNDMWLoadCtrl2CtrlData::k_st3;
}
}

namespace Gap {
namespace Bec {

beNDMWLoadCtrl2CtrlData *beNDMWLoadCtrl2CtrlData::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLoadCtrl2CtrlData *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWLoadCtrl2CtrlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadCtrl2CtrlData::retrieveVTablePointer()
{
    beNDMWLoadCtrl2CtrlData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadCtrl2CtrlData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadCtrl2CtrlData::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadCtrl2CtrlData",
        sizeof(beNDMWLoadCtrl2CtrlData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWLoadCtrl2CtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isTitle", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_isTitle, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 20, 24, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("CTRL");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beNDMWLoadCtrl2::Message_Meta;

igMetaEnum *beNDMWLoadCtrl2::getMessageMetaEnum()
{
    static const char *names[] = { "GENERATE", "GENERATE_TITLE", "CLOSE_WIN", "GETCOMMON" };
    static int values[] = { GENERATE, GENERATE_TITLE, CLOSE_WIN, GETCOMMON };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 4);
    return Message_Meta;
}
}
}

