namespace Gap {
namespace Gfx {

igMetaObject *igPsx2PointSpriteExt::_Meta;
igMetaField *igPsx2PointSpriteExt::k_context;

igMetaObject *igPsx2PointSpriteExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2PointSpriteExt::retrieveVTablePointer()
{
    igPsx2PointSpriteExt temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2PointSpriteExt::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2PointSpriteExt::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igPsx2VisualContext::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igPointSpriteExt::arkRegisterInternal,
        igPointSpriteExt::getClassMeta,
        getClassMetaSafe,
        "igPsx2PointSpriteExt",
        sizeof(igPsx2PointSpriteExt),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2PointSpriteExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_context" };
    static igMetaField **enumStorage[] = { &k_context };
    static int offsets[] = { 392 };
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
