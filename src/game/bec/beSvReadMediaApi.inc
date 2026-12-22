namespace Gap {
namespace Bec {

igMetaObject *beSvReadMediaApi::_Meta;
igMetaField *beSvReadMediaApi::k_outputGamedata;
igMetaField *beSvReadMediaApi::k_gameData;
igMetaField *beSvReadMediaApi::k_oneSvDataSize;
igMetaField *beSvReadMediaApi::k_lodeData;
igMetaField *beSvReadMediaApi::k_loadWorkList;

beSvReadMediaApi *beSvReadMediaApi::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beSvReadMediaApi *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beSvReadMediaApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvReadMediaApi::retrieveVTablePointer()
{
    beSvReadMediaApi temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beSvReadMediaApi::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSvReadMediaApi::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beSvPlatBaseData::arkRegister, Gap::Bec::beSaveDataDeliver::arkRegister, Gap::Core::igObjectList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beSaveApi::arkRegisterInternal,
        Gap::Bec::beSaveApi::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSvReadMediaApi",
        sizeof(beSvReadMediaApi),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSvReadMediaApi::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_outputGamedata", "_gameData", "_oneSvDataSize", "_lodeData", "_loadWorkList" };
    static igMetaField **enumStorage[] = { &k_outputGamedata, &k_gameData, &k_oneSvDataSize, &k_lodeData, &k_loadWorkList };
    static int offsets[] = { 68, 64, 72, 76, 80 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beSvPlatBaseData::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::beSaveDataDeliver::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(16);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Bec::beSaveDataDeliver::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Core::igObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

