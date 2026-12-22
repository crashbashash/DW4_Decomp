namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusInfoRam::_Meta;
igMetaField *beNDMWStatusInfoRam::k_work;

igMetaObject *beNDMWStatusInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusInfoRam::retrieveVTablePointer()
{
    beNDMWStatusInfoRam temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNDMWStatusInfoRam::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusInfoRam::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWStatusInfoWork::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoRam::arkRegisterInternal,
        beBaseInfoRam::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusInfoRam",
        sizeof(beNDMWStatusInfoRam),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWStatusInfoRam::arkRegisterInitialize()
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
        metaField->_metaObject = beNDMWStatusInfoWork::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

