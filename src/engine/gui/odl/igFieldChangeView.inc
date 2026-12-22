namespace Gap {
namespace Gui {

igMetaObject *igFieldChangeView::_Meta;
igMetaField *igFieldChangeView::k_synchronizer;
igMetaField *igFieldChangeView::k_field;

igFieldChangeView *igFieldChangeView::_instantiateFromPool(igMemoryPool *pool) {
    arkRegister();
    return (igFieldChangeView *)_Meta->createInstance(pool);
}

igMetaObject *igFieldChangeView::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFieldChangeView::retrieveVTablePointer()
{
    igFieldChangeView temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFieldChangeView::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFieldChangeView::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igFieldSynchronizer::arkRegister, igMetaField::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igView::arkRegisterInternal,
        igView::getClassMeta,
        getClassMetaSafe,
        "igFieldChangeView",
        sizeof(igFieldChangeView),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igFieldChangeView::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_synchronizer", "_field" };
    static igMetaField **enumStorage[] = { &k_synchronizer, &k_field };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igFieldSynchronizer::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igMetaField::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
