namespace Gap {
namespace Gfx {

igMetaObject *igPsx2BlendEquationExt::_Meta;
igMetaField *igPsx2BlendEquationExt::k_context;
igMetaField *igPsx2BlendEquationExt::k_blendA;
igMetaField *igPsx2BlendEquationExt::k_blendB;
igMetaField *igPsx2BlendEquationExt::k_blendC;
igMetaField *igPsx2BlendEquationExt::k_blendD;
igMetaField *igPsx2BlendEquationExt::k_blendConstant;

igMetaObject *igPsx2BlendEquationExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2BlendEquationExt::retrieveVTablePointer()
{
    igPsx2BlendEquationExt temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2BlendEquationExt::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2BlendEquationExt::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igPsx2VisualContext::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igBlendEquationExt::arkRegisterInternal,
        igBlendEquationExt::getClassMeta,
        getClassMetaSafe,
        "igPsx2BlendEquationExt",
        sizeof(igPsx2BlendEquationExt),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2BlendEquationExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igCharMetaField::_instantiateFromPool };
    static const char *names[] = { "_context", "_blendA", "_blendB", "_blendC", "_blendD", "_blendConstant" };
    static igMetaField **enumStorage[] = { &k_context, &k_blendA, &k_blendB, &k_blendC, &k_blendD, &k_blendConstant };
    static int offsets[] = { 24, 28, 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igPsx2VisualContext::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igCharMetaField *metaField = (igCharMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(-128);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
