namespace Gap {
namespace Core {

igMetaObject *igBitMask::_Meta;
igMetaField *igBitMask::k_bitCount;

igMetaObject *igBitMask::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igBitMask::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBitMask::retrieveVTablePointer()
{
    igBitMask temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBitMask::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBitMask::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igUnsignedIntList::arkRegisterInternal,
        igUnsignedIntList::getClassMeta,
        getClassMetaSafe,
        "igBitMask",
        sizeof(igBitMask),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igBitMask::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_bitCount" };
    static igMetaField **enumStorage[] = { &k_bitCount };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
