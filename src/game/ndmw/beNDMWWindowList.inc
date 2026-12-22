namespace Gap {
namespace Bec {

igMetaObject *beNDMWWindowList::_Meta;
}
}

namespace Gap {
namespace Bec {

igMetaObject *beNDMWWindowList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWWindowList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWWindowList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWWindow::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beNDMWWindowList",
        sizeof(beNDMWWindowList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beNDMWStatus::SubWnd_Meta;

igMetaEnum *beNDMWStatus::getSubWndMetaEnum()
{
    static const char *names[] = { "STATUS", "XDATA", "LABO", "BANK", "CNOS", "DISK", "WPU", "APU", "CHIP", "JUNK", "CARD" };
    static int values[] = { STATUS, XDATA, LABO, BANK, CNOS, DISK, WPU, APU, CHIP, JUNK, CARD };

    if (SubWnd_Meta == 0)
        SubWnd_Meta = igMetaEnum::createMetaEnum("SubWnd", names, values, 11);
    return SubWnd_Meta;
}
}
}

