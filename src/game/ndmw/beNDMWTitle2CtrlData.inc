namespace Gap {
namespace Bec {

igMetaObject *beNDMWTitle2CtrlData::_Meta;
igMetaField *beNDMWTitle2CtrlData::k_name;
igMetaField *beNDMWTitle2CtrlData::k_isRun;
igMetaField *beNDMWTitle2CtrlData::k_logoCount;
igMetaField *beNDMWTitle2CtrlData::k_gameMenuCnt;
igMetaField *beNDMWTitle2CtrlData::k_gameMenuNext;
igMetaField *beNDMWTitle2CtrlData::k_st0;
igMetaField *beNDMWTitle2CtrlData::k_st1;
igMetaField *beNDMWTitle2CtrlData::k_st2;
igMetaField *beNDMWTitle2CtrlData::k_st3;
}
}

namespace Gap {
namespace Bec {

beNDMWTitle2CtrlData *beNDMWTitle2CtrlData::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWTitle2CtrlData *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWTitle2CtrlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWTitle2CtrlData::retrieveVTablePointer()
{
    beNDMWTitle2CtrlData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWTitle2CtrlData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWTitle2CtrlData::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWTitle2CtrlData",
        sizeof(beNDMWTitle2CtrlData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWTitle2CtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isRun", "_logoCount", "_gameMenuCnt", "_gameMenuNext", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_isRun, &k_logoCount, &k_gameMenuCnt, &k_gameMenuNext, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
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

igMetaEnum *beNDMWTitle2::Message_Meta;

igMetaEnum *beNDMWTitle2::getMessageMetaEnum()
{
    static const char *names[] = { "RUN", "GAMESTART" };
    static int values[] = { RUN, GAMESTART };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 2);
    return Message_Meta;
}
}
}

