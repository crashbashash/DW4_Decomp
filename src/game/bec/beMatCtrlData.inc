namespace Gap {
namespace Bec {

igMetaObject *beMatCtrlData::_Meta;
igMetaField *beMatCtrlData::k_chkBox;

igMetaObject *beMatCtrlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMatCtrlData::retrieveVTablePointer()
{
    beMatCtrlData temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beMatCtrlData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beMatCtrlData::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Math::igAABox::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beMatCtrlData",
        sizeof(beMatCtrlData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMatCtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_chkBox" };
    static igMetaField **enumStorage[] = { &k_chkBox };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Math::igAABox::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

igMetaEnum *g_beMatCtrlData_messageMetaEnum;
static const char *g_beMatCtrlData_messageNames[] = {
    "SHOWMAT", "HIDEMAT", "SHOW_LUACALL", "HIDE_LUACALL",
    "PAUSE", "RESTART",
};
static int g_beMatCtrlData_messageValues[] = {
    0, 1, 2, 3, 4, 5,
};

igMetaEnum *beMatCtrl_GetMessageEnum(void) {
    if (g_beMatCtrlData_messageMetaEnum == 0) {
        g_beMatCtrlData_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beMatCtrlData_messageNames, g_beMatCtrlData_messageValues, 6);
    }
    return g_beMatCtrlData_messageMetaEnum;
}

