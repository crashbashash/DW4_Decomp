namespace Gap {
namespace Gfx {

igMetaObject *igPsx2ScissorExt::_Meta;
igMetaField *igPsx2ScissorExt::k_context;
igMetaField *igPsx2ScissorExt::k_scissorEnable;
igMetaField *igPsx2ScissorExt::k_scissorOrgX;
igMetaField *igPsx2ScissorExt::k_scissorOrgY;
igMetaField *igPsx2ScissorExt::k_scissorWidth;
igMetaField *igPsx2ScissorExt::k_scissorHeight;

igMetaObject *igPsx2ScissorExt::getClassTypeLazy() {
    if (_Meta == 0) {
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    }
    return _Meta;
}

igMetaObject *igPsx2ScissorExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2ScissorExt::retrieveVTablePointer()
{
    igPsx2ScissorExt temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2ScissorExt::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2ScissorExt::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igPsx2VisualContext::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igScissorExt::arkRegisterInternal,
        igScissorExt::getClassMeta,
        getClassMetaSafe,
        "igPsx2ScissorExt",
        sizeof(igPsx2ScissorExt),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2ScissorExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_context", "_scissorEnable", "_scissorOrgX", "_scissorOrgY", "_scissorWidth", "_scissorHeight" };
    static igMetaField **enumStorage[] = { &k_context, &k_scissorEnable, &k_scissorOrgX, &k_scissorOrgY, &k_scissorWidth, &k_scissorHeight };
    static int offsets[] = { 20, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igPsx2VisualContext::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(640);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(448);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
