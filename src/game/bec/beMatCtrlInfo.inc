namespace Gap {
namespace Bec {

igMetaObject *beMatCtrlInfo::_Meta;
igMetaField *beMatCtrlInfo::k_switchgraph;
igMetaField *beMatCtrlInfo::k_dataList;
igMetaField *beMatCtrlInfo::k_search;

igMetaObject *beMatCtrlInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMatCtrlInfo::retrieveVTablePointer()
{
    beMatCtrlInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beMatCtrlInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMatCtrlInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igSwitch::arkRegister, beMatCtrlDataList::arkRegister, beMatCtrlSearchList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beMatCtrlInfo",
        sizeof(beMatCtrlInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMatCtrlInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_switchgraph", "_dataList", "_search" };
    static igMetaField **enumStorage[] = { &k_switchgraph, &k_dataList, &k_search };
    static int offsets[] = { 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igSwitch::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beMatCtrlDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beMatCtrlSearchList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

