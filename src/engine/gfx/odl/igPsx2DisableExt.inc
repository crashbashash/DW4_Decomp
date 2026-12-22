namespace Gap {
namespace Gfx {

igMetaObject *igPsx2DisableExt::_Meta;
igMetaField *igPsx2DisableExt::k_context;

igMetaObject *igPsx2DisableExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2DisableExt::retrieveVTablePointer()
{
    igPsx2DisableExt temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2DisableExt::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2DisableExt::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igPsx2VisualContext::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDisableExt::arkRegisterInternal,
        igDisableExt::getClassMeta,
        getClassMetaSafe,
        "igPsx2DisableExt",
        sizeof(igPsx2DisableExt),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2DisableExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_context" };
    static igMetaField **enumStorage[] = { &k_context };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igPsx2VisualContext::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
