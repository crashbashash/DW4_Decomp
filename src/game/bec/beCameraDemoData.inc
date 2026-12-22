namespace Gap {
namespace Bec {

igMetaObject *beCameraDemoData::_Meta;
igMetaField *beCameraDemoData::k_cameraPath;
igMetaField *beCameraDemoData::k_endTime;
igMetaField *beCameraDemoData::k_totalSec;

igMetaObject *beCameraDemoData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCameraDemoData::retrieveVTablePointer()
{
    beCameraDemoData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beCameraDemoData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCameraDemoData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGraphPath::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beCameraDemoData",
        sizeof(beCameraDemoData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beCameraDemoData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_cameraPath", "_endTime", "_totalSec" };
    static igMetaField **enumStorage[] = { &k_cameraPath, &k_endTime, &k_totalSec };
    static int offsets[] = { 8, 16, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igGraphPath::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

