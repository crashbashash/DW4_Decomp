namespace Gap {
namespace Bec {

igMetaObject *beSvFileMakeApi::_Meta;
igMetaField *beSvFileMakeApi::k_earlyGamedata;
igMetaField *beSvFileMakeApi::k_saveWork;

beSvFileMakeApi *beSvFileMakeApi::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSvFileMakeApi *)_Meta->createInstance(pool);
}

igMetaObject *beSvFileMakeApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvFileMakeApi::retrieveVTablePointer()
{
    beSvFileMakeApi temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvFileMakeApi::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvFileMakeApi::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSvPlatBaseData::arkRegister, beSaveMemoryObj::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSaveApi::arkRegisterInternal,
        beSaveApi::getClassMeta,
        getClassMetaSafe,
        "beSvFileMakeApi",
        sizeof(beSvFileMakeApi),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSvFileMakeApi::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_earlyGamedata", "_saveWork" };
    static igMetaField **enumStorage[] = { &k_earlyGamedata, &k_saveWork };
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

