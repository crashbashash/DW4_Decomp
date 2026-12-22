namespace Gap {
namespace Bec {

igMetaObject *beSvWriteMediaApi::_Meta;
igMetaField *beSvWriteMediaApi::k_nowGamedata;
igMetaField *beSvWriteMediaApi::k_saveWork;

beSvWriteMediaApi *beSvWriteMediaApi::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSvWriteMediaApi *)_Meta->createInstance(pool);
}

igMetaObject *beSvWriteMediaApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvWriteMediaApi::retrieveVTablePointer()
{
    beSvWriteMediaApi temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvWriteMediaApi::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvWriteMediaApi::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSvPlatBaseData::arkRegister, beSaveMemoryObj::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSaveApi::arkRegisterInternal,
        beSaveApi::getClassMeta,
        getClassMetaSafe,
        "beSvWriteMediaApi",
        sizeof(beSvWriteMediaApi),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSvWriteMediaApi::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_nowGamedata", "_saveWork" };
    static igMetaField **enumStorage[] = { &k_nowGamedata, &k_saveWork };
    static int offsets[] = { 64, 68 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beSvPlatBaseData::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beSaveMemoryObj::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

