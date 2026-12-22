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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2BlendEquationExt::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2BlendEquationExt::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gfx::igPsx2VisualContext::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gfx::igBlendEquationExt::arkRegisterInternal,
        Gap::Gfx::igBlendEquationExt::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2BlendEquationExt",
        sizeof(igPsx2BlendEquationExt),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2BlendEquationExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igCharMetaField::_instantiateFromPool };
    static const char *names[] = { "_context", "_blendA", "_blendB", "_blendC", "_blendD", "_blendConstant" };
    static igMetaField **enumStorage[] = { &k_context, &k_blendA, &k_blendB, &k_blendC, &k_blendD, &k_blendConstant };
    static int offsets[] = { 24, 28, 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gfx::igPsx2VisualContext::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igCharMetaField *metaField = (igCharMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(-128);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
