namespace Gap {
namespace Bec {

igMetaObject *beNDMWPanelWazaInfo::_Meta;

igMetaObject *beNDMWPanelWazaInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWPanelWazaInfo::retrieveVTablePointer()
{
    beNDMWPanelWazaInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWPanelWazaInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWPanelWazaInfo::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beNDMWPanelWazaInfo",
        sizeof(beNDMWPanelWazaInfo),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

