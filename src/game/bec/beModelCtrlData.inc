namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlData::_Meta;
igMetaField *beModelCtrlData::k_comList;

igMetaObject *beModelCtrlData::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beModelCtrlData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beModelCtrlData::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igNamedObjectList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beModelCtrlData",
        sizeof(beModelCtrlData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beModelCtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_comList" };
    static igMetaField **enumStorage[] = { &k_comList };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

igMetaEnum *g_beModelCtrlData_msgActionMetaEnum;
static const char *g_beModelCtrlData_msgActionNames[] = {
    "GENERATE", "GENERATE_NDSP", "REMOVE", "GETINFONAME",
    "GETINFONAME_RUN", "SETMATRIX", "CHKBULLET", "SETLABEL",
    "SETEFFECT", "SETSOUND", "GETMATRIX", "GETMATRIX_ALL",
    "GETMATRIX_ACTIVE", "GETTRCDATA", "GETHP", "SETHP",
    "GETRECNO", "ACTION1", "ONCTRL", "OFCTRL",
    "ONFREEZE", "OFFREEZE", "SETLODHIGH", "RESETLODHIGH",
    "MOVETRANS", "SETCONVEYOR", "SETQUICKSAND", "SETSLIPPEDFLOOR",
    "ISRUN", "ISSEQNAME", "ONHITBULLETBOX", "OFHITBULLETBOX",
    "GETSEQNAMELIST",
};
static int g_beModelCtrlData_msgActionValues[] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
    0x20,
};

igMetaEnum *beModelCtrl_GetMessageEnum(void) {
    if (g_beModelCtrlData_msgActionMetaEnum == 0) {
        g_beModelCtrlData_msgActionMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("MsgAction", g_beModelCtrlData_msgActionNames, g_beModelCtrlData_msgActionValues, 0x21);
    }
    return g_beModelCtrlData_msgActionMetaEnum;
}

