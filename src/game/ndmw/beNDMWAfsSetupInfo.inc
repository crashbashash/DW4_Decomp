namespace Gap {
namespace Bec {

igMetaObject *beNDMWAfsSetupInfo::_Meta;
igMetaField *beNDMWAfsSetupInfo::k_insideFiles;
igMetaField *beNDMWAfsSetupInfo::k_dataList;

igMetaObject *beNDMWAfsSetupInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWAfsSetupInfo::retrieveVTablePointer()
{
    beNDMWAfsSetupInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNDMWAfsSetupInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWAfsSetupInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { Gap::igAdxAfsFileList::arkRegister, beNDMWAfsSetupDataList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfo::arkRegisterInternal,
        igInfo::getClassMeta,
        getClassMetaSafe,
        "beNDMWAfsSetupInfo",
        sizeof(beNDMWAfsSetupInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWAfsSetupInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_insideFiles", "_dataList" };
    static igMetaField **enumStorage[] = { &k_insideFiles, &k_dataList };
    static int offsets[] = { 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = Gap::igAdxAfsFileList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beNDMWAfsSetupDataList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

