namespace Gap {
namespace Bec {

igMetaObject *beLightCtrlInfo::_Meta;
igMetaField *beLightCtrlInfo::k_lightSetList;

igMetaObject *beLightCtrlInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLightCtrlInfo::retrieveVTablePointer()
{
    beLightCtrlInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beLightCtrlInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beLightCtrlInfo::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::igLightSetList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beLightCtrlInfo",
        sizeof(beLightCtrlInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beLightCtrlInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_lightSetList" };
    static igMetaField **enumStorage[] = { &k_lightSetList };
    static int offsets[] = { 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::igLightSetList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

igMetaEnum *g_beLightCtrlInfo_msgActionMetaEnum;
static const char *g_beLightCtrlInfo_msgActionNames[] = {
    "SETCOLOR",
};
static int g_beLightCtrlInfo_msgActionValues[] = {
    0,
};

igMetaEnum *beLightCtrl_GetMsgActionEnum(void) {
    if (g_beLightCtrlInfo_msgActionMetaEnum == 0) {
        g_beLightCtrlInfo_msgActionMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("MsgAction", g_beLightCtrlInfo_msgActionNames, g_beLightCtrlInfo_msgActionValues, 1);
    }
    return g_beLightCtrlInfo_msgActionMetaEnum;
}

