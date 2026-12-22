namespace Gap {
namespace Opt {

igMetaObject *igIterateDerived::_Meta;
igMetaField *igIterateDerived::k_iterated;
igMetaField *igIterateDerived::k_current;

igIterateDerived *igIterateDerived::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igIterateDerived *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igIterateDerived::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIterateDerived::retrieveVTablePointer()
{
    igIterateDerived temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igIterateDerived::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igIterateDerived::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { igMetaObject_EnsureRegistered, 0 };

    BaseLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Opt::igIterator::arkRegisterInternal,
        Gap::Opt::igIterator::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igIterateDerived",
        sizeof(igIterateDerived),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igIterateDerived::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_iterated", "_current" };
    static igMetaField **enumStorage[] = { &k_iterated, &k_current };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)igMetaObject_GetOrCreateMetaObject();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
