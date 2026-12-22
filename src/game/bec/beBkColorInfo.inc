namespace Gap {
namespace Bec {

igMetaObject *beBkColorInfo::_Meta;
igMetaField *beBkColorInfo::k_rgba;

igMetaObject *beBkColorInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beBkColorInfo::retrieveVTablePointer()
{
    beBkColorInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beBkColorInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beBkColorInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beBkColorInfo",
        sizeof(beBkColorInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beBkColorInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec4fMetaField::_instantiateFromPool };
    static const char *names[] = { "_rgba" };
    static igMetaField **enumStorage[] = { &k_rgba };
    static int offsets[] = { 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

