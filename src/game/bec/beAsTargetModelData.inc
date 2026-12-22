namespace Gap {
namespace Bec {

igMetaObject *beAsTargetModelData::_Meta;
igMetaField *beAsTargetModelData::k_dataList;

igMetaObject *beAsTargetModelData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beAsTargetModelData::retrieveVTablePointer()
{
    beAsTargetModelData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beAsTargetModelData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beAsTargetModelData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beActionStarterDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beAsTargetModelData",
        sizeof(beAsTargetModelData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beAsTargetModelData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dataList" };
    static igMetaField **enumStorage[] = { &k_dataList };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beActionStarterDataList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

