namespace Gap {
namespace Bec {

igMetaObject *beMovieInfoData::_Meta;
igMetaField *beMovieInfoData::k_parentLayer;
igMetaField *beMovieInfoData::k_callLuaName;
igMetaField *beMovieInfoData::k_sceneInfo;

igMetaObject *beMovieInfoData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMovieInfoData::retrieveVTablePointer()
{
    beMovieInfoData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMovieInfoData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMovieInfoData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igSceneInfo::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beMovieInfoData",
        sizeof(beMovieInfoData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMovieInfoData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_parentLayer", "_callLuaName", "_sceneInfo" };
    static igMetaField **enumStorage[] = { &k_parentLayer, &k_callLuaName, &k_sceneInfo };
    static int offsets[] = { 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igSceneInfo::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beMovie::Message_Meta;

igMetaEnum *beMovie::getMessageMetaEnum()
{
    static const char *names[] = { "STOP", "PLAY", "PAUSE", "ISPLAY" };
    static int values[] = { STOP, PLAY, PAUSE, ISPLAY };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 4);
    return Message_Meta;
}
}
}

