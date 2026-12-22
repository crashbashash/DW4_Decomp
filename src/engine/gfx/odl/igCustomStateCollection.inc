namespace Gap {
namespace Gfx {

igMetaObject *igCustomStateCollection::_Meta;
igMetaField *igCustomStateCollection::k_name;
igMetaField *igCustomStateCollection::k_flags;

igCustomStateCollection *igCustomStateCollection::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igCustomStateCollection *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igCustomStateCollection::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCustomStateCollection::retrieveVTablePointer()
{
    igCustomStateCollection temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCustomStateCollection::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCustomStateCollection::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gfx::igCustomState::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCustomStateCollection",
        sizeof(igCustomStateCollection),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCustomStateCollection::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_name", "_flags" };
    static igMetaField **enumStorage[] = { &k_name, &k_flags };
    static int offsets[] = { 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault("");
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
