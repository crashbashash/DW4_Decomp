namespace Gap {
namespace Utils {

igMetaObject *igMatrixObject::_Meta;
igMetaField *igMatrixObject::k_m;

igMatrixObject *igMatrixObject::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igMatrixObject *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igMatrixObject::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMatrixObject::retrieveVTablePointer()
{
    igMatrixObject temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igMatrixObject::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMatrixObject::arkRegisterInternal()
{
    DataPumpLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMatrixObject",
        sizeof(igMatrixObject),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igMatrixObject::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool };
    static const char *names[] = { "_m" };
    static igMetaField **enumStorage[] = { &k_m };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

