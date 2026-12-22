namespace Gap {
namespace Viewer {

igMetaObject *igViewMode::_Meta;
igMetaField *igViewMode::k_inverseMatrix;

igMetaObject *igViewMode::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igViewMode::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewMode::retrieveVTablePointer()
{
    igViewMode temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igViewMode::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igViewMode::arkRegisterInternal()
{
    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igView::arkRegisterInternal,
        igView::getClassMeta,
        getClassMetaSafe,
        "igViewMode",
        sizeof(igViewMode),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igViewMode::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMatrix44fMetaField::_instantiateFromPool };
    static const char *names[] = { "_inverseMatrix" };
    static igMetaField **enumStorage[] = { &k_inverseMatrix };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

