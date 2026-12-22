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

beNDMWDegiData *beNDMWDegiData::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWDegiData *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWDegiData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWDegiData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igInsightCore::arkRegister, 0 };

    _libNdmw_Init();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beNDMWDegiData",
        sizeof(beNDMWDegiData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWDegiData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igUnsignedShortArrayMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_insight", "_isUse", "_id", "_dmkind", "_dmName", "_dmNameUni", "_lv", "_hp", "_maxHp", "_mp", "_maxMp", "_dataSize", "_data" };
    static igMetaField **enumStorage[] = { &k_insight, &k_isUse, &k_id, &k_dmkind, &k_dmName, &k_dmNameUni, &k_lv, &k_hp, &k_maxHp, &k_mp, &k_maxMp, &k_dataSize, &k_data };
    static int offsets[] = { 32, 40, 44, 48, 52, 8, 56, 60, 64, 68, 72, 36, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 13);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igInsightCore::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igUnsignedShortArrayMetaField *metaField = (igUnsignedShortArrayMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_num = 10;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_memType = igCharMetaField::getMetaField();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

/* A digimon's save record is an 8 KB block. An object read from a file does not get one here. */
inline void beNDMWDegiData::userInstantiate(bool fromPersistentObject)
{
    igObject::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
    if (fromPersistentObject == false) {
        _dataSize = 0x2000;
        _data = (char *)Gap::Core::igMemory::igMallocFromPool(0x2000, userPool(this));
    }
}

inline void beNDMWDegiData::userRelease()
{
    if (_data != 0) {
        Gap::Core::igMemory::igFreeToPool(_data, userPool(this));
    }
    _data = 0;
    getMeta()->getInstanceCount(true);
    igObject::userRelease();
}
}
}
