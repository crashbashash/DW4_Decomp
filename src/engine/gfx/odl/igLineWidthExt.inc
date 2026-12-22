namespace Gap {
namespace Gfx {

igMetaObject *igLineWidthExt::_Meta;
igMetaField *igLineWidthExt::k_fWidth;

igMetaObject *igLineWidthExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igLineWidthExt::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLineWidthExt::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igContextExt::arkRegisterInternal,
        igContextExt::getClassMeta,
        getClassMetaSafe,
        "igLineWidthExt",
        sizeof(igLineWidthExt),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igLineWidthExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_fWidth" };
    static igMetaField **enumStorage[] = { &k_fWidth };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1.0f);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
