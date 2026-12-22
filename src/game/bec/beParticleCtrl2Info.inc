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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beParticleCtrl2Info::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beParticleCtrl2Info::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igSwitch::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beParticleCtrl2Info",
        sizeof(beParticleCtrl2Info),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beParticleCtrl2Info::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_mainSwitch", "_subSwitch", "_endTimeFloat", "_endTimeLong" };
    static igMetaField **enumStorage[] = { &k_mainSwitch, &k_subSwitch, &k_endTimeFloat, &k_endTimeLong };
    static int offsets[] = { 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igSwitch::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igSwitch::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beParticleCtrl2::Message_Meta;

igMetaEnum *beParticleCtrl2::getMessageMetaEnum()
{
    static const char *names[] = { "GENERATE", "ISRUN", "SQ_ERAS", "GETSEQNAMELIST", "ONCTRL", "OFCTRL", "ONFREEZE", "OFFREEZE" };
    static int values[] = { GENERATE, ISRUN, SQ_ERAS, GETSEQNAMELIST, ONCTRL, OFCTRL, ONFREEZE, OFFREEZE };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 8);
    return Message_Meta;
}
}
}

