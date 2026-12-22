namespace Gap {
namespace Bec {

igMetaObject *beNDMWShinkaObject::_Meta;
igMetaField *beNDMWShinkaObject::k_id;
igMetaField *beNDMWShinkaObject::k_name;
igMetaField *beNDMWShinkaObject::k_level;
igMetaField *beNDMWShinkaObject::k_hpMax;
igMetaField *beNDMWShinkaObject::k_mpMax;
igMetaField *beNDMWShinkaObject::k_tsuyosa;
igMetaField *beNDMWShinkaObject::k_mamori;
igMetaField *beNDMWShinkaObject::k_kashikosa;
igMetaField *beNDMWShinkaObject::k_seishin;
igMetaField *beNDMWShinkaObject::k_subayasa;
igMetaField *beNDMWShinkaObject::k_blunt;
igMetaField *beNDMWShinkaObject::k_slash;
igMetaField *beNDMWShinkaObject::k_stab;
igMetaField *beNDMWShinkaObject::k_bash;
igMetaField *beNDMWShinkaObject::k_shot;
igMetaField *beNDMWShinkaObject::k_crush;
igMetaField *beNDMWShinkaObject::k_blast;
igMetaField *beNDMWShinkaObject::k_heal;
igMetaField *beNDMWShinkaObject::k_force;

beNDMWShinkaObject *beNDMWShinkaObject::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShinkaObject *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWShinkaObject::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShinkaObject::retrieveVTablePointer()
{
    beNDMWShinkaObject temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWShinkaObject::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShinkaObject::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShinkaObject",
        sizeof(beNDMWShinkaObject),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWShinkaObject::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_id", "_name", "_level", "_hpMax", "_mpMax", "_tsuyosa", "_mamori", "_kashikosa", "_seishin", "_subayasa", "_blunt", "_slash", "_stab", "_bash", "_shot", "_crush", "_blast", "_heal", "_force" };
    static igMetaField **enumStorage[] = { &k_id, &k_name, &k_level, &k_hpMax, &k_mpMax, &k_tsuyosa, &k_mamori, &k_kashikosa, &k_seishin, &k_subayasa, &k_blunt, &k_slash, &k_stab, &k_bash, &k_shot, &k_crush, &k_blast, &k_heal, &k_force };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 80 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 19);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

