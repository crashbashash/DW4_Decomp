namespace Gap {
namespace Bec {

igMetaObject *beFontInfo::_Meta;
igMetaField *beFontInfo::k_unicodeList;

igMetaObject *beFontInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beFontInfo::retrieveVTablePointer()
{
    beFontInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beFontInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beFontInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beUnicodeObjList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beFontInfo",
        sizeof(beFontInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beFontInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_unicodeList" };
    static igMetaField **enumStorage[] = { &k_unicodeList };
    static int offsets[] = { 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beUnicodeObjList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

