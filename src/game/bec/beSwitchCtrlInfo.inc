namespace Gap {
namespace Bec {

igMetaObject *beSwitchCtrlInfo::_Meta;
igMetaField *beSwitchCtrlInfo::k_switchNode;

igMetaObject *beSwitchCtrlInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSwitchCtrlInfo::retrieveVTablePointer()
{
    beSwitchCtrlInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beSwitchCtrlInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSwitchCtrlInfo::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Sg::igSwitch::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSwitchCtrlInfo",
        sizeof(beSwitchCtrlInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSwitchCtrlInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_switchNode" };
    static igMetaField **enumStorage[] = { &k_switchNode };
    static int offsets[] = { 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Sg::igSwitch::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

igMetaEnum *g_beSwitchCtrlInfo_msgActionMetaEnum;
static const char *g_beSwitchCtrlInfo_msgActionNames[] = {
    "ALLON", "ALLOF",
};
static int g_beSwitchCtrlInfo_msgActionValues[] = {
    0, 1,
};

igMetaEnum *beSwitchCtrl_GetMessageEnum(void) {
    if (g_beSwitchCtrlInfo_msgActionMetaEnum == 0) {
        g_beSwitchCtrlInfo_msgActionMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("MsgAction", g_beSwitchCtrlInfo_msgActionNames, g_beSwitchCtrlInfo_msgActionValues, 2);
    }
    return g_beSwitchCtrlInfo_msgActionMetaEnum;
}

