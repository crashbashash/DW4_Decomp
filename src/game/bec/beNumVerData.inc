namespace Gap {
namespace Bec {

igMetaObject *beNumVerData::_Meta;
igMetaField *beNumVerData::k_disp;
igMetaField *beNumVerData::k_verDataList;

igMetaObject *beNumVerData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNumVerData::retrieveVTablePointer()
{
    beNumVerData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNumVerData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNumVerData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNumVerInsideDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beNumVerData",
        sizeof(beNumVerData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNumVerData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_disp", "_verDataList" };
    static igMetaField **enumStorage[] = { &k_disp, &k_verDataList };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beNumVerInsideDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

