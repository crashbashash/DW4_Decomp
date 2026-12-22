namespace Gap {
namespace Bec {

igMetaObject *beMeterCtrlInfo::_Meta;
igMetaField *beMeterCtrlInfo::k_oneDataList;

igMetaObject *beMeterCtrlInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMeterCtrlInfo::retrieveVTablePointer()
{
    beMeterCtrlInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMeterCtrlInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMeterCtrlInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNamedObjectList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beMeterCtrlInfo",
        sizeof(beMeterCtrlInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMeterCtrlInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_oneDataList" };
    static igMetaField **enumStorage[] = { &k_oneDataList };
    static int offsets[] = { 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

