namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2MakeChr::_Meta;
igMetaField *beNDMWLoadIntf2MakeChr::k_name;
igMetaField *beNDMWLoadIntf2MakeChr::k_chaSelDegi;
igMetaField *beNDMWLoadIntf2MakeChr::k_degiName;
igMetaField *beNDMWLoadIntf2MakeChr::k_nameCur;
igMetaField *beNDMWLoadIntf2MakeChr::k_mojiSelPoint;

beNDMWLoadIntf2MakeChr *beNDMWLoadIntf2MakeChr::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2MakeChr *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWLoadIntf2MakeChr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2MakeChr::retrieveVTablePointer()
{
    beNDMWLoadIntf2MakeChr temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWLoadIntf2MakeChr::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWLoadIntf2MakeChr::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWLoadIntf2MakeChr",
        sizeof(beNDMWLoadIntf2MakeChr),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWLoadIntf2MakeChr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igCharArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_chaSelDegi", "_degiName", "_nameCur", "_mojiSelPoint" };
    static igMetaField **enumStorage[] = { &k_chaSelDegi, &k_degiName, &k_nameCur, &k_mojiSelPoint };
    static int offsets[] = { 48, 16, 52, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 4);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_FindFieldByName(metaObject, "_name");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igStringMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault("MAKECHR");
        metaField->_externalEnumStorage = (int)&k_name;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    {
        igCharArrayMetaField *metaField = (igCharArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_num = 32;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

