namespace Gap {
namespace Bec {

igMetaObject *beWaterPlainInfoRam::_Meta;
igMetaField *beWaterPlainInfoRam::k_dampeningCoefficient;
igMetaField *beWaterPlainInfoRam::k_A;
igMetaField *beWaterPlainInfoRam::k_B;
igMetaField *beWaterPlainInfoRam::k_waveSpeed;
igMetaField *beWaterPlainInfoRam::k_shallmin;
igMetaField *beWaterPlainInfoRam::k_shallmax;
igMetaField *beWaterPlainInfoRam::k_shalldamp;
igMetaField *beWaterPlainInfoRam::k_deepmin;
igMetaField *beWaterPlainInfoRam::k_deepmax;
igMetaField *beWaterPlainInfoRam::k_deepdamp;
igMetaField *beWaterPlainInfoRam::k_vertexArray;
igMetaField *beWaterPlainInfoRam::k_dampeningGrid;
igMetaField *beWaterPlainInfoRam::k_dplist2VertexNO;
igMetaField *beWaterPlainInfoRam::k_mapWidth;
igMetaField *beWaterPlainInfoRam::k_mapHeight;
igMetaField *beWaterPlainInfoRam::k_pos;
igMetaField *beWaterPlainInfoRam::k_areaMax;
igMetaField *beWaterPlainInfoRam::k_areaMin;
igMetaField *beWaterPlainInfoRam::k_xsize;
igMetaField *beWaterPlainInfoRam::k_zsize;
igMetaField *beWaterPlainInfoRam::k_cellSize;
igMetaField *beWaterPlainInfoRam::k_gridLists;
igMetaField *beWaterPlainInfoRam::k_maxY;
igMetaField *beWaterPlainInfoRam::k_minY;
igMetaField *beWaterPlainInfoRam::k_defaultY;
igMetaField *beWaterPlainInfoRam::k_updateTime;
igMetaField *beWaterPlainInfoRam::k_waterMove;

igMetaObject *beWaterPlainInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beWaterPlainInfoRam::retrieveVTablePointer()
{
    beWaterPlainInfoRam temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beWaterPlainInfoRam::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beWaterPlainInfoRam::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVertexArray::arkRegister, igFloatList::arkRegister, igIntList::arkRegister, igFloatListList::arkRegister, beWaterMove::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoRam::arkRegisterInternal,
        beBaseInfoRam::getClassMeta,
        getClassMetaSafe,
        "beWaterPlainInfoRam",
        sizeof(beWaterPlainInfoRam),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beWaterPlainInfoRam::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dampeningCoefficient", "_A", "_B", "_waveSpeed", "_shallmin", "_shallmax", "_shalldamp", "_deepmin", "_deepmax", "_deepdamp", "_vertexArray", "_dampeningGrid", "_dplist2VertexNO", "_mapWidth", "_mapHeight", "_pos", "_areaMax", "_areaMin", "_xsize", "_zsize", "_cellSize", "_gridLists", "_maxY", "_minY", "_defaultY", "_updateTime", "_waterMove" };
    static igMetaField **enumStorage[] = { &k_dampeningCoefficient, &k_A, &k_B, &k_waveSpeed, &k_shallmin, &k_shallmax, &k_shalldamp, &k_deepmin, &k_deepmax, &k_deepdamp, &k_vertexArray, &k_dampeningGrid, &k_dplist2VertexNO, &k_mapWidth, &k_mapHeight, &k_pos, &k_areaMax, &k_areaMin, &k_xsize, &k_zsize, &k_cellSize, &k_gridLists, &k_maxY, &k_minY, &k_defaultY, &k_updateTime, &k_waterMove };
    static int offsets[] = { 44, 48, 52, 56, 60, 64, 68, 72, 76, 80, 84, 88, 92, 96, 100, 104, 116, 128, 140, 144, 148, 152, 156, 160, 164, 168, 176 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 27);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = igVertexArray::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = igFloatList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 21);
        metaField->_metaObject = igFloatListList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 26);
        metaField->_metaObject = beWaterMove::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

