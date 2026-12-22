namespace Gap {
namespace Bec {

igMetaObject *beNDMWSaveCtrlCtrlData::_Meta;
igMetaField *beNDMWSaveCtrlCtrlData::k_name;
igMetaField *beNDMWSaveCtrlCtrlData::k_order;
igMetaField *beNDMWSaveCtrlCtrlData::k_tgPlayer;
igMetaField *beNDMWSaveCtrlCtrlData::k_isSelect;
igMetaField *beNDMWSaveCtrlCtrlData::k_st0;
igMetaField *beNDMWSaveCtrlCtrlData::k_st1;
igMetaField *beNDMWSaveCtrlCtrlData::k_st2;
igMetaField *beNDMWSaveCtrlCtrlData::k_st3;
}
}

namespace Gap {
namespace Bec {

beNDMWSaveCtrlCtrlData *beNDMWSaveCtrlCtrlData::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWSaveCtrlCtrlData *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWSaveCtrlCtrlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWSaveCtrlCtrlData::retrieveVTablePointer()
{
    beNDMWSaveCtrlCtrlData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWSaveCtrlCtrlData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWSaveCtrlCtrlData::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWSaveCtrlCtrlData",
        sizeof(beNDMWSaveCtrlCtrlData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWSaveCtrlCtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_order", "_tgPlayer", "_isSelect", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_order, &k_tgPlayer, &k_isSelect, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("CTRL");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beNDMWSaveCtrl::Message_Meta;

igMetaEnum *beNDMWSaveCtrl::getMessageMetaEnum()
{
    static const char *names[] = { "GENERATE", "GENERATE_PS", "CLOSE_WIN", "GETCOMMON" };
    static int values[] = { GENERATE, GENERATE_PS, CLOSE_WIN, GETCOMMON };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 4);
    return Message_Meta;
}
}
}

