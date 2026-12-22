namespace Gap {
namespace Bec {

igMetaObject *beSvSlotXbox::_Meta;
igMetaField *beSvSlotXbox::k_name;
igMetaField *beSvSlotXbox::k_totalBytes;
igMetaField *beSvSlotXbox::k_freeBytes;
igMetaField *beSvSlotXbox::k_useBytes;

igMetaObject *beSvSlotXbox::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvSlotXbox::retrieveVTablePointer()
{
    beSvSlotXbox temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvSlotXbox::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvSlotXbox::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSvSlotData::arkRegisterInternal,
        beSvSlotData::getClassMeta,
        getClassMetaSafe,
        "beSvSlotXbox",
        sizeof(beSvSlotXbox),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beSvSlotXbox::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_name", "_totalBytes", "_freeBytes", "_useBytes" };
    static igMetaField **enumStorage[] = { &k_name, &k_totalBytes, &k_freeBytes, &k_useBytes };
    static int offsets[] = { 24, 32, 40, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault("");
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

