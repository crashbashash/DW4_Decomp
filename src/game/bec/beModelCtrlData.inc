namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlData::_Meta;
igMetaField *beModelCtrlData::k_comList;

igMetaObject *beModelCtrlData::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beModelCtrlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlData::retrieveVTablePointer()
{
    beModelCtrlData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNamedObjectList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlData",
        sizeof(beModelCtrlData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beModelCtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_comList" };
    static igMetaField **enumStorage[] = { &k_comList };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beModelCtrl::MsgAction_Meta;

igMetaEnum *beModelCtrl::getMsgActionMetaEnum()
{
    static const char *names[] = { "GENERATE", "GENERATE_NDSP", "REMOVE", "GETINFONAME", "GETINFONAME_RUN", "SETMATRIX", "CHKBULLET", "SETLABEL", "SETEFFECT", "SETSOUND", "GETMATRIX", "GETMATRIX_ALL", "GETMATRIX_ACTIVE", "GETTRCDATA", "GETHP", "SETHP", "GETRECNO", "ACTION1", "ONCTRL", "OFCTRL", "ONFREEZE", "OFFREEZE", "SETLODHIGH", "RESETLODHIGH", "MOVETRANS", "SETCONVEYOR", "SETQUICKSAND", "SETSLIPPEDFLOOR", "ISRUN", "ISSEQNAME", "ONHITBULLETBOX", "OFHITBULLETBOX", "GETSEQNAMELIST" };
    static int values[] = { GENERATE, GENERATE_NDSP, REMOVE, GETINFONAME, GETINFONAME_RUN, SETMATRIX, CHKBULLET, SETLABEL, SETEFFECT, SETSOUND, GETMATRIX, GETMATRIX_ALL, GETMATRIX_ACTIVE, GETTRCDATA, GETHP, SETHP, GETRECNO, ACTION1, ONCTRL, OFCTRL, ONFREEZE, OFFREEZE, SETLODHIGH, RESETLODHIGH, MOVETRANS, SETCONVEYOR, SETQUICKSAND, SETSLIPPEDFLOOR, ISRUN, ISSEQNAME, ONHITBULLETBOX, OFHITBULLETBOX, GETSEQNAMELIST };

    if (MsgAction_Meta == 0)
        MsgAction_Meta = igMetaEnum::createMetaEnum("MsgAction", names, values, 33);
    return MsgAction_Meta;
}
}
}

