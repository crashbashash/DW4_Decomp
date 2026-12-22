namespace Gap {
namespace Opt {

igMetaObject *igIterateField::_Meta;
igMetaField *igIterateField::k_iterated;
igMetaField *igIterateField::k_current;

igIterateField *igIterateField::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igIterateField *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igIterateField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIterateField::retrieveVTablePointer()
{
    igIterateField temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igIterateField::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igIterateField::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { igMetaObject_EnsureRegistered, 0 };

    BaseLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Opt::igIterator::arkRegisterInternal,
        Gap::Opt::igIterator::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igIterateField",
        sizeof(igIterateField),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igIterateField::arkRegisterInitialize()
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
