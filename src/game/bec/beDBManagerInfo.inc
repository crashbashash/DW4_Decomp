namespace Gap {
namespace Bec {

igMetaObject *beDBManagerInfo::_Meta;
igMetaField *beDBManagerInfo::k_dataBase;

igMetaObject *beDBManagerInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDBManagerInfo::retrieveVTablePointer()
{
    beDBManagerInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beDBManagerInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beDBManagerInfo::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beDataBase::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beDBManagerInfo",
        sizeof(beDBManagerInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beDBManagerInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dataBase" };
    static igMetaField **enumStorage[] = { &k_dataBase };
    static int offsets[] = { 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beDataBase::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

igMetaEnum *g_beDBManagerInfo_msgActionMetaEnum;
static const char *g_beDBManagerInfo_msgActionNames[] = {
    "GETDATABASE",
};
static int g_beDBManagerInfo_msgActionValues[] = {
    0,
};

igMetaEnum *beDBManager_GetMsgActionEnum(void) {
    if (g_beDBManagerInfo_msgActionMetaEnum == 0) {
        g_beDBManagerInfo_msgActionMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("MsgAction", g_beDBManagerInfo_msgActionNames, g_beDBManagerInfo_msgActionValues, 1);
    }
    return g_beDBManagerInfo_msgActionMetaEnum;
}

