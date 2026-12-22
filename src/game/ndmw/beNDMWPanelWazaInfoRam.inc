namespace Gap {
namespace Bec {

igMetaObject *beNDMWPanelWazaInfoRam::_Meta;
igMetaField *beNDMWPanelWazaInfoRam::k_work;

igMetaObject *beNDMWPanelWazaInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWPanelWazaInfoRam::retrieveVTablePointer()
{
    beNDMWPanelWazaInfoRam temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNDMWPanelWazaInfoRam::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWPanelWazaInfoRam::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWPanelWazaInfoWork::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoRam::arkRegisterInternal,
        beBaseInfoRam::getClassMeta,
        getClassMetaSafe,
        "beNDMWPanelWazaInfoRam",
        sizeof(beNDMWPanelWazaInfoRam),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWPanelWazaInfoRam::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_work" };
    static igMetaField **enumStorage[] = { &k_work };
    static int offsets[] = { 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beNDMWPanelWazaInfoWork::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

