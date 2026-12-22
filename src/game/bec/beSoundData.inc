namespace Gap {
namespace Bec {

igMetaObject *beSoundData::_Meta;
igMetaField *beSoundData::k_type;
igMetaField *beSoundData::k_fnameIdx;
igMetaField *beSoundData::k_memoryIdx;
igMetaField *beSoundData::k_channel;
igMetaField *beSoundData::k_volume;
igMetaField *beSoundData::k_priority;

igMetaObject *beSoundData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSoundData::retrieveVTablePointer()
{
    beSoundData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beSoundData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSoundData::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beSoundData",
        sizeof(beSoundData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beSoundData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igShortMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool };
    static const char *names[] = { "_type", "_fnameIdx", "_memoryIdx", "_channel", "_volume", "_priority" };
    static igMetaField **enumStorage[] = { &k_type, &k_fnameIdx, &k_memoryIdx, &k_channel, &k_volume, &k_priority };
    static int offsets[] = { 16, 18, 20, 24, 26, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igShortMetaField *metaField = (igShortMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    {
        igShortMetaField *metaField = (igShortMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(-1);
    }
    {
        igShortMetaField *metaField = (igShortMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beSound::Message_Meta;

igMetaEnum *beSound::getMessageMetaEnum()
{
    static const char *names[] = { "MODENONE", "STOP", "PLAY", "PLAYatPAUSE", "PAUSEOFF", "VOLUMECTL", "BGMSTOP", "ENVSTOP", "SESTOP", "GETWORDLIST", "VOLUMECTL2", "FXCTL", "ISREADY", "ISBGMREADY", "ISENVREADY", "ISALLREADY", "GETCURRENTBGM", "SNDFVOLUME", "OFFREEZE", "ONFREEZE", "MAKEBINLIST", "ISDONETRANS", "FREESFPDATA" };
    static int values[] = { MODENONE, STOP, PLAY, PLAYatPAUSE, PAUSEOFF, VOLUMECTL, BGMSTOP, ENVSTOP, SESTOP, GETWORDLIST, VOLUMECTL2, FXCTL, ISREADY, ISBGMREADY, ISENVREADY, ISALLREADY, GETCURRENTBGM, SNDFVOLUME, OFFREEZE, ONFREEZE, MAKEBINLIST, ISDONETRANS, FREESFPDATA };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 23);
    return Message_Meta;
}
}
}

