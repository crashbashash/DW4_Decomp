namespace Gap {
namespace Gui {

igMetaObject *igFieldSynchronizer::_Meta;
igMetaField *igFieldSynchronizer::k_views;

igFieldSynchronizer *igFieldSynchronizer::_instantiateFromPool(igMemoryPool *pool) {
    arkRegister();
    return (igFieldSynchronizer *)_Meta->createInstance(pool);
}

igMetaObject *igFieldSynchronizer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igFieldSynchronizer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFieldSynchronizer::retrieveVTablePointer()
{
    igFieldSynchronizer temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFieldSynchronizer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFieldSynchronizer::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igFieldChangeViewList::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igFieldSynchronizer",
        sizeof(igFieldSynchronizer),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igFieldSynchronizer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_views" };
    static igMetaField **enumStorage[] = { &k_views };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igFieldChangeViewList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
