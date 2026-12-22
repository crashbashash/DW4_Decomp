namespace Gap {
namespace Bec {

igMetaObject *beNDMWDegiData::_Meta;
igMetaField *beNDMWDegiData::k_insight;
igMetaField *beNDMWDegiData::k_isUse;
igMetaField *beNDMWDegiData::k_id;
igMetaField *beNDMWDegiData::k_dmkind;
igMetaField *beNDMWDegiData::k_dmName;
igMetaField *beNDMWDegiData::k_dmNameUni;
igMetaField *beNDMWDegiData::k_lv;
igMetaField *beNDMWDegiData::k_hp;
igMetaField *beNDMWDegiData::k_maxHp;
igMetaField *beNDMWDegiData::k_mp;
igMetaField *beNDMWDegiData::k_maxMp;
igMetaField *beNDMWDegiData::k_dataSize;
igMetaField *beNDMWDegiData::k_data;

beNDMWDegiData *beNDMWDegiData::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWDegiData *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWDegiData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWDegiData::retrieveVTablePointer()
{
    beNDMWDegiData temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWDegiData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWDegiData::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Insight::igInsightCore::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWDegiData",
        sizeof(beNDMWDegiData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWDegiData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedShortArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igMemoryRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_insight", "_isUse", "_id", "_dmkind", "_dmName", "_dmNameUni", "_lv", "_hp", "_maxHp", "_mp", "_maxMp", "_dataSize", "_data" };
    static igMetaField **enumStorage[] = { &k_insight, &k_isUse, &k_id, &k_dmkind, &k_dmName, &k_dmNameUni, &k_lv, &k_hp, &k_maxHp, &k_mp, &k_maxMp, &k_dataSize, &k_data };
    static int offsets[] = { 32, 40, 44, 48, 52, 8, 56, 60, 64, 68, 72, 36, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 13);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Insight::igInsightCore::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igUnsignedShortArrayMetaField *metaField = (igUnsignedShortArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_num = 10;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->_memType = (int)Gap::Core::igCharMetaField::getMetaField();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

