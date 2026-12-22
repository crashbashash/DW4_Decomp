namespace Gap {
namespace Bec {

igMetaObject *bePoint01Info::_Meta;
igMetaField *bePoint01Info::k_switch;
igMetaField *bePoint01Info::k_dataList;

igMetaObject *bePoint01Info::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *bePoint01Info::retrieveVTablePointer()
{
    bePoint01Info temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void bePoint01Info::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *bePoint01Info::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Sg::igSwitch::arkRegister, Gap::Bec::beGroupKeepList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "bePoint01Info",
        sizeof(bePoint01Info),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void bePoint01Info::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_switch", "_dataList" };
    static igMetaField **enumStorage[] = { &k_switch, &k_dataList };
    static int offsets[] = { 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Sg::igSwitch::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::beGroupKeepList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

igMetaEnum *g_bePoint01Info_msgActionMetaEnum;
static const char *g_bePoint01Info_msgActionNames[] = {
    "SHOWPOLYGON", "HIDEPOLYGON", "GETMATRIX", "GETMATRIXDIRECT",
    "GETPOINTNAME", "SETGENERATEPOS", "GETGENERATEPOS",
};
static int g_bePoint01Info_msgActionValues[] = {
    0, 1, 2, 3, 4, 5, 6,
};

igMetaEnum *bePoint01_GetMsgActionEnum(void) {
    if (g_bePoint01Info_msgActionMetaEnum == 0) {
        g_bePoint01Info_msgActionMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("MsgAction", g_bePoint01Info_msgActionNames, g_bePoint01Info_msgActionValues, 7);
    }
    return g_bePoint01Info_msgActionMetaEnum;
}

