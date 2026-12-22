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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beMovieInfoData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beMovieInfoData::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Sg::igSceneInfo::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beMovieInfoData",
        sizeof(beMovieInfoData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMovieInfoData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_parentLayer", "_callLuaName", "_sceneInfo" };
    static igMetaField **enumStorage[] = { &k_parentLayer, &k_callLuaName, &k_sceneInfo };
    static int offsets[] = { 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Sg::igSceneInfo::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

igMetaEnum *g_beMovieInfoData_messageMetaEnum;
static const char *g_beMovieInfoData_messageNames[] = {
    "STOP", "PLAY", "PAUSE", "ISPLAY",
};
static int g_beMovieInfoData_messageValues[] = {
    0, 1, 2, 3,
};

igMetaEnum *beMovie_GetMessageEnum(void) {
    if (g_beMovieInfoData_messageMetaEnum == 0) {
        g_beMovieInfoData_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beMovieInfoData_messageNames, g_beMovieInfoData_messageValues, 4);
    }
    return g_beMovieInfoData_messageMetaEnum;
}

