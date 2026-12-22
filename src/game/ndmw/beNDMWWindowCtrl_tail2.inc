namespace Gap {
namespace Bec {

igMetaObject *beNDMWWindowCtrl::_Meta;
igMetaField *beNDMWWindowCtrl::k_nowProcKazu;
}
}
igMetaEnum *g_beNDMWWindowCtrl_messageMetaEnum;

namespace Gap {
namespace Bec {

igMetaObject *beNDMWWindowCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWWindowCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beNDMWWindowCtrl::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWWindowCtrl::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Bec::beNDMWWindow::arkRegisterInternal,
        Gap::Bec::beNDMWWindow::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWWindowCtrl",
        sizeof(beNDMWWindowCtrl),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWWindowCtrl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_nowProcKazu" };
    static igMetaField **enumStorage[] = { &k_nowProcKazu };
    static int offsets[] = { 80 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

static const char *g_beNDMWWindowCtrl_messageNames[] = {
    "GENERATE",
    "REMOVE",
    "UPDATE",
    "GETSHOPDATA",
    "ONPREVIEW",
    "OFPREVIEW",
    "ISRUN",
};
static int g_beNDMWWindowCtrl_messageValues[] = {
    0,
    1,
    2,
    3,
    4,
    5,
    6,
};

igMetaEnum *StatusMessage_GetMetaEnum(void) {
    if (g_beNDMWWindowCtrl_messageMetaEnum == 0) {
        g_beNDMWWindowCtrl_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beNDMWWindowCtrl_messageNames, g_beNDMWWindowCtrl_messageValues, 7);
    }
    return g_beNDMWWindowCtrl_messageMetaEnum;
}

