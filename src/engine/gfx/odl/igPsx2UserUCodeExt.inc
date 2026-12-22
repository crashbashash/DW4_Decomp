namespace Gap {
namespace Gfx {

igMetaObject *igPsx2UserUCodeExt::_Meta;
igMetaField *igPsx2UserUCodeExt::k_context;
igMetaField *igPsx2UserUCodeExt::k_currentDListHandle;
igMetaField *igPsx2UserUCodeExt::k_pDLists;
igMetaField *igPsx2UserUCodeExt::k_bCompiling;

igMetaObject *igPsx2UserUCodeExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2UserUCodeExt::retrieveVTablePointer()
{
    igPsx2UserUCodeExt temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2UserUCodeExt::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2UserUCodeExt::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gfx::igPsx2VisualContext::arkRegister, Gap::Core::igIntMetaField::arkRegister, Gap::Core::igRawRefMetaField::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gfx::igUserUCodeExt::arkRegisterInternal,
        Gap::Gfx::igUserUCodeExt::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2UserUCodeExt",
        sizeof(igPsx2UserUCodeExt),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2UserUCodeExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_context", "_currentDListHandle", "_pDLists", "_bCompiling" };
    static igMetaField **enumStorage[] = { &k_context, &k_currentDListHandle, &k_pDLists, &k_bCompiling };
    static int offsets[] = { 20, 24, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gfx::igPsx2VisualContext::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igIntMetaField::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Core::igRawRefMetaField::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
