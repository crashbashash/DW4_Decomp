namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadSavePlWork::_Meta;
igMetaField *beNDMWLoadSavePlWork::k_isEntry;
igMetaField *beNDMWLoadSavePlWork::k_isRdy;
igMetaField *beNDMWLoadSavePlWork::k_isClose;
igMetaField *beNDMWLoadSavePlWork::k_isCtrl;
igMetaField *beNDMWLoadSavePlWork::k_isCutConnect;
igMetaField *beNDMWLoadSavePlWork::k_utilReturn;
igMetaField *beNDMWLoadSavePlWork::k_utilNext;
igMetaField *beNDMWLoadSavePlWork::k_isHaveSaveData;
igMetaField *beNDMWLoadSavePlWork::k_haveSaveData;
igMetaField *beNDMWLoadSavePlWork::k_sysStat0;
igMetaField *beNDMWLoadSavePlWork::k_sysStat1;
igMetaField *beNDMWLoadSavePlWork::k_sysStat2;
igMetaField *beNDMWLoadSavePlWork::k_sysStat3;
igMetaField *beNDMWLoadSavePlWork::k_sysCount0;

beNDMWLoadSavePlWork *beNDMWLoadSavePlWork::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWLoadSavePlWork *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWLoadSavePlWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadSavePlWork::retrieveVTablePointer()
{
    beNDMWLoadSavePlWork temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWLoadSavePlWork::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWLoadSavePlWork::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beNDMWLoadSlotPlayer::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWLoadSavePlWork",
        sizeof(beNDMWLoadSavePlWork),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadSavePlWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isEntry", "_isRdy", "_isClose", "_isCtrl", "_isCutConnect", "_utilReturn", "_utilNext", "_isHaveSaveData", "_haveSaveData", "_sysStat0", "_sysStat1", "_sysStat2", "_sysStat3", "_sysCount0" };
    static igMetaField **enumStorage[] = { &k_isEntry, &k_isRdy, &k_isClose, &k_isCtrl, &k_isCutConnect, &k_utilReturn, &k_utilNext, &k_isHaveSaveData, &k_haveSaveData, &k_sysStat0, &k_sysStat1, &k_sysStat2, &k_sysStat3, &k_sysCount0 };
    static int offsets[] = { 12, 13, 14, 15, 16, 20, 24, 28, 32, 36, 40, 44, 48, 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 14);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Bec::beNDMWLoadSlotPlayer::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

