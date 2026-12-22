namespace Gap {
namespace Bec {

igMetaObject *beNDMWMcSlot::_Meta;
igMetaField *beNDMWMcSlot::k_isConnect;
igMetaField *beNDMWMcSlot::k_isFile;
igMetaField *beNDMWMcSlot::k_totalSize;
igMetaField *beNDMWMcSlot::k_freeSize;
igMetaField *beNDMWMcSlot::k_isFormat;

igMetaObject *beNDMWMcSlot::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beNDMWMcSlot::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMcSlot::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beNDMWMcSlot",
        sizeof(beNDMWMcSlot),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWMcSlot::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_isConnect", "_isFile", "_totalSize", "_freeSize", "_isFormat" };
    static igMetaField **enumStorage[] = { &k_isConnect, &k_isFile, &k_totalSize, &k_freeSize, &k_isFormat };
    static int offsets[] = { 8, 9, 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

