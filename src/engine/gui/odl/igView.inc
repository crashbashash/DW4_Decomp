namespace Gap {
namespace Gui {

igMetaObject *igView::_Meta;
igMetaField *igView::k_model;

igMetaObject *igView::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igView::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igView::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igModel::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igView",
        sizeof(igView),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igView::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_model" };
    static igMetaField **enumStorage[] = { &k_model };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igModel::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
