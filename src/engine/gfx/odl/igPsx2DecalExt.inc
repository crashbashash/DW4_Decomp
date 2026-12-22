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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2DecalExt::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2DecalExt::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gfx::igPsx2VisualContext::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gfx::igDecalExt::arkRegisterInternal,
        Gap::Gfx::igDecalExt::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2DecalExt",
        sizeof(igPsx2DecalExt),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2DecalExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_context", "_offsetUnits" };
    static igMetaField **enumStorage[] = { &k_context, &k_offsetUnits };
    static int offsets[] = { 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gfx::igPsx2VisualContext::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
