namespace Gap {
namespace Bec {

igMetaObject *beCriFxInfo::_Meta;
igMetaField *beCriFxInfo::k_target;
igMetaField *beCriFxInfo::k_reverb;
igMetaField *beCriFxInfo::k_delay;
igMetaField *beCriFxInfo::k_xbFxParam;

igMetaObject *beCriFxInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCriFxInfo::retrieveVTablePointer()
{
    beCriFxInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beCriFxInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCriFxInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beCriFxXbData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfo::arkRegisterInternal,
        igInfo::getClassMeta,
        getClassMetaSafe,
        "beCriFxInfo",
        sizeof(beCriFxInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beCriFxInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_target", "_reverb", "_delay", "_xbFxParam" };
    static igMetaField **enumStorage[] = { &k_target, &k_reverb, &k_delay, &k_xbFxParam };
    static int offsets[] = { 20, 24, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beCriFxXbData::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

