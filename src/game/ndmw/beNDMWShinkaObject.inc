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

beNDMWShinkaObject *beNDMWShinkaObject::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShinkaObject *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShinkaObject::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShinkaObject::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beNDMWShinkaObject",
        sizeof(beNDMWShinkaObject),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWShinkaObject::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_id", "_name", "_level", "_hpMax", "_mpMax", "_tsuyosa", "_mamori", "_kashikosa", "_seishin", "_subayasa", "_blunt", "_slash", "_stab", "_bash", "_shot", "_crush", "_blast", "_heal", "_force" };
    static igMetaField **enumStorage[] = { &k_id, &k_name, &k_level, &k_hpMax, &k_mpMax, &k_tsuyosa, &k_mamori, &k_kashikosa, &k_seishin, &k_subayasa, &k_blunt, &k_slash, &k_stab, &k_bash, &k_shot, &k_crush, &k_blast, &k_heal, &k_force };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 80 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 19);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

