namespace Gap {
namespace Bec {

igMetaObject *beParticleCtrl2Info::_Meta;
igMetaField *beParticleCtrl2Info::k_mainSwitch;
igMetaField *beParticleCtrl2Info::k_subSwitch;
igMetaField *beParticleCtrl2Info::k_endTimeFloat;
igMetaField *beParticleCtrl2Info::k_endTimeLong;

igMetaObject *beParticleCtrl2Info::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beParticleCtrl2Info::retrieveVTablePointer()
{
    beParticleCtrl2Info temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beParticleCtrl2Info::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beParticleCtrl2Info::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Sg::igSwitch::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beParticleCtrl2Info",
        sizeof(beParticleCtrl2Info),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beParticleCtrl2Info::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_mainSwitch", "_subSwitch", "_endTimeFloat", "_endTimeLong" };
    static igMetaField **enumStorage[] = { &k_mainSwitch, &k_subSwitch, &k_endTimeFloat, &k_endTimeLong };
    static int offsets[] = { 28, 32, 36, 40 };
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
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

igMetaEnum *g_beParticleCtrl2Info_messageMetaEnum;
static const char *g_beParticleCtrl2Info_messageNames[] = {
    "GENERATE", "ISRUN", "SQ_ERAS", "GETSEQNAMELIST",
    "ONCTRL", "OFCTRL", "ONFREEZE", "OFFREEZE",
};
static int g_beParticleCtrl2Info_messageValues[] = {
    0, 1, 2, 3, 4, 5, 6, 7,
};

igMetaEnum *beParticleCtrl2_GetMessageEnum(void) {
    if (g_beParticleCtrl2Info_messageMetaEnum == 0) {
        g_beParticleCtrl2Info_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beParticleCtrl2Info_messageNames, g_beParticleCtrl2Info_messageValues, 8);
    }
    return g_beParticleCtrl2Info_messageMetaEnum;
}

