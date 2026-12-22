namespace Gap {
namespace Bec {

igMetaObject *beNDMWWindowList::_Meta;
}
}
igMetaEnum *g_beNDMWWindowList_subWndMetaEnum;

namespace Gap {
namespace Bec {

igMetaObject *beNDMWWindowList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWWindowList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWWindowList::retrieveVTablePointer()
{
    beNDMWWindowList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWWindowList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWWindowList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beNDMWWindow::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWWindowList",
        sizeof(beNDMWWindowList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

static const char *g_beNDMWWindowList_subWndNames[] = {
    "STATUS",
    "XDATA",
    "LABO",
    "BANK",
    "CNOS",
    "DISK",
    "WPU",
    "APU",
    "CHIP",
    "JUNK",
    "CARD",
};
static int g_beNDMWWindowList_subWndValues[] = {
    0,
    1,
    2,
    3,
    4,
    5,
    6,
    7,
    8,
    9,
    0xa,
};

igMetaEnum *SubWnd_GetMetaEnum(void) {
    if (g_beNDMWWindowList_subWndMetaEnum == 0) {
        g_beNDMWWindowList_subWndMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("SubWnd", g_beNDMWWindowList_subWndNames, g_beNDMWWindowList_subWndValues, 11);
    }
    return g_beNDMWWindowList_subWndMetaEnum;
}

