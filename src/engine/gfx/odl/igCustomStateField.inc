namespace Gap {
namespace Gfx {

igMetaObject *igCustomStateField::_Meta;
igMetaField *igCustomStateField::k_stateCollectionHandle;
igMetaField *igCustomStateField::k_stateField;

igCustomStateField *igCustomStateField::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igCustomStateField *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igCustomStateField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCustomStateField::retrieveVTablePointer()
{
    igCustomStateField temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCustomStateField::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCustomStateField::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igMetaField::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCustomStateField",
        sizeof(igCustomStateField),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCustomStateField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_stateCollectionHandle", "_stateField" };
    static igMetaField **enumStorage[] = { &k_stateCollectionHandle, &k_stateField };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igMetaField::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
