namespace Gap {
namespace Bec {

igMetaObject *beActionStarterInfo::_Meta;
igMetaField *beActionStarterInfo::k_modelList;

igMetaObject *beActionStarterInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beActionStarterInfo::retrieveVTablePointer()
{
    beActionStarterInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beActionStarterInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beActionStarterInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beAsTargetModelDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beActionStarterInfo",
        sizeof(beActionStarterInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beActionStarterInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_modelList" };
    static igMetaField **enumStorage[] = { &k_modelList };
    static int offsets[] = { 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beAsTargetModelDataList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

