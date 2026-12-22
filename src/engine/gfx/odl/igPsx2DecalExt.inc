namespace Gap {
namespace Gfx {

igMetaObject *igPsx2DecalExt::_Meta;
igMetaField *igPsx2DecalExt::k_context;
igMetaField *igPsx2DecalExt::k_offsetUnits;

igMetaObject *igPsx2DecalExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2DecalExt::retrieveVTablePointer()
{
    igPsx2DecalExt temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2DecalExt::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2DecalExt::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igPsx2VisualContext::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDecalExt::arkRegisterInternal,
        igDecalExt::getClassMeta,
        getClassMetaSafe,
        "igPsx2DecalExt",
        sizeof(igPsx2DecalExt),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2DecalExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_context", "_offsetUnits" };
    static igMetaField **enumStorage[] = { &k_context, &k_offsetUnits };
    static int offsets[] = { 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igPsx2VisualContext::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
