namespace Gap {
namespace Gfx {

igMetaObject *igDecalExt::_Meta;
igMetaField *igDecalExt::k_decalOffset;

igMetaObject *igDecalExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igDecalExt::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDecalExt::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igContextExt::arkRegisterInternal,
        igContextExt::getClassMeta,
        getClassMetaSafe,
        "igDecalExt",
        sizeof(igDecalExt),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igDecalExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_decalOffset" };
    static igMetaField **enumStorage[] = { &k_decalOffset };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2DecalExt::getClassMetaSafe;
}
}
}
