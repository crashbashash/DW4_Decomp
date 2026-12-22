namespace Gap {
namespace Gui {

igMetaObject *igRenderer::_Meta;
igMetaField *igRenderer::k_visualContext;

igMetaObject *igRenderer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igRenderer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRenderer::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVisualContext::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igRenderer",
        sizeof(igRenderer),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igRenderer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_visualContext" };
    static igMetaField **enumStorage[] = { &k_visualContext };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igVisualContext::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
