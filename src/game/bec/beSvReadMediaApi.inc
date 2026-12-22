namespace Gap {
namespace Bec {

igMetaObject *beSvReadMediaApi::_Meta;
igMetaField *beSvReadMediaApi::k_outputGamedata;
igMetaField *beSvReadMediaApi::k_gameData;
igMetaField *beSvReadMediaApi::k_oneSvDataSize;
igMetaField *beSvReadMediaApi::k_lodeData;
igMetaField *beSvReadMediaApi::k_loadWorkList;

beSvReadMediaApi *beSvReadMediaApi::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSvReadMediaApi *)_Meta->createInstance(pool);
}

igMetaObject *beSvReadMediaApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvReadMediaApi::retrieveVTablePointer()
{
    beSvReadMediaApi temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beSvReadMediaApi::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvReadMediaApi::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSvPlatBaseData::arkRegister, beSaveDataDeliver::arkRegister, igObjectList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSaveApi::arkRegisterInternal,
        beSaveApi::getClassMeta,
        getClassMetaSafe,
        "beSvReadMediaApi",
        sizeof(beSvReadMediaApi),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSvReadMediaApi::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_outputGamedata", "_gameData", "_oneSvDataSize", "_lodeData", "_loadWorkList" };
    static igMetaField **enumStorage[] = { &k_outputGamedata, &k_gameData, &k_oneSvDataSize, &k_lodeData, &k_loadWorkList };
    static int offsets[] = { 68, 64, 72, 76, 80 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beSvPlatBaseData::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beSaveDataDeliver::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(16);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beSaveDataDeliver::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

