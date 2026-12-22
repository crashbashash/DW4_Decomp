namespace Gap {
namespace Bec {

igMetaObject *beHitLandModelInfo::_Meta;
igMetaField *beHitLandModelInfo::k_switchgraph;
igMetaField *beHitLandModelInfo::k_checkSwitch;
igMetaField *beHitLandModelInfo::k_nameList;
igMetaField *beHitLandModelInfo::k_kind;

igMetaObject *beHitLandModelInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beHitLandModelInfo::retrieveVTablePointer()
{
    beHitLandModelInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beHitLandModelInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beHitLandModelInfo::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Sg::igSwitch::arkRegister, Gap::Core::igObjectList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beHitLandModelInfo",
        sizeof(beHitLandModelInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beHitLandModelInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_switchgraph", "_checkSwitch", "_nameList", "_kind" };
    static igMetaField **enumStorage[] = { &k_switchgraph, &k_checkSwitch, &k_nameList, &k_kind };
    static int offsets[] = { 32, 36, 28, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Sg::igSwitch::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Sg::igSwitch::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Core::igObjectList::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

igMetaEnum *g_beHitLandModelInfo_messageMetaEnum;
static const char *g_beHitLandModelInfo_messageNames[] = {
    "CHECKWALL", "CHECKWALLFULL", "CHECKLAND", "ONHIT",
    "OFFHIT",
};
static int g_beHitLandModelInfo_messageValues[] = {
    0, 1, 2, 3, 4,
};

igMetaEnum *beHitLandModel_GetMessageEnum(void) {
    if (g_beHitLandModelInfo_messageMetaEnum == 0) {
        g_beHitLandModelInfo_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beHitLandModelInfo_messageNames, g_beHitLandModelInfo_messageValues, 5);
    }
    return g_beHitLandModelInfo_messageMetaEnum;
}

