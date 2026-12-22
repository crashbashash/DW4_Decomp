namespace Gap {
namespace Bec {

igMetaObject *beNDMWLogoCtrlData::_Meta;
igMetaField *beNDMWLogoCtrlData::k_name;
igMetaField *beNDMWLogoCtrlData::k_st0;
igMetaField *beNDMWLogoCtrlData::k_st1;
igMetaField *beNDMWLogoCtrlData::k_st2;
igMetaField *beNDMWLogoCtrlData::k_st3;
}
}

namespace Gap {
namespace Bec {

beNDMWLogoCtrlData *beNDMWLogoCtrlData::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLogoCtrlData *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWLogoCtrlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLogoCtrlData::retrieveVTablePointer()
{
    beNDMWLogoCtrlData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLogoCtrlData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLogoCtrlData::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWLogoCtrlData",
        sizeof(beNDMWLogoCtrlData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWLogoCtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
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

igMetaEnum *beNDMWLogo::Message_Meta;

igMetaEnum *beNDMWLogo::getMessageMetaEnum()
{
    static const char *names[] = { "RUN" };
    static int values[] = { RUN };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 1);
    return Message_Meta;
}
}
}

