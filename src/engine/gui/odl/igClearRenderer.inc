namespace Gap {
namespace Gui {

igMetaObject *igClearRenderer::_Meta;
igMetaField *igClearRenderer::k_buffersToClear;

igMetaObject *igClearRenderer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igClearRenderer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igClearRenderer::retrieveVTablePointer()
{
    igClearRenderer temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igClearRenderer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igClearRenderer::arkRegisterInternal()
{
    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igRenderer::arkRegisterInternal,
        igRenderer::getClassMeta,
        getClassMetaSafe,
        "igClearRenderer",
        sizeof(igClearRenderer),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igClearRenderer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_buffersToClear" };
    static igMetaField **enumStorage[] = { &k_buffersToClear };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
