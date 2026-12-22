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
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2ScissorExt::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2ScissorExt::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gfx::igPsx2VisualContext::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gfx::igScissorExt::arkRegisterInternal,
        Gap::Gfx::igScissorExt::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2ScissorExt",
        sizeof(igPsx2ScissorExt),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2ScissorExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_context", "_scissorEnable", "_scissorOrgX", "_scissorOrgY", "_scissorWidth", "_scissorHeight" };
    static igMetaField **enumStorage[] = { &k_context, &k_scissorEnable, &k_scissorOrgX, &k_scissorOrgY, &k_scissorWidth, &k_scissorHeight };
    static int offsets[] = { 20, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gfx::igPsx2VisualContext::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(640);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(448);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
