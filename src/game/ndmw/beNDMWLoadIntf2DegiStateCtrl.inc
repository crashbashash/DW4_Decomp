namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2DegiStateCtrl::_Meta;
igMetaField *beNDMWLoadIntf2DegiStateCtrl::k_name;
igMetaField *beNDMWLoadIntf2DegiStateCtrl::k_statDataList;

beNDMWLoadIntf2DegiStateCtrl *beNDMWLoadIntf2DegiStateCtrl::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2DegiStateCtrl *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWLoadIntf2DegiStateCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWLoadIntf2DegiStateCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2DegiStateCtrl::retrieveVTablePointer()
{
    beNDMWLoadIntf2DegiStateCtrl temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWLoadIntf2DegiStateCtrl::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWLoadIntf2DegiStateCtrl::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beNDMWLoadIntf2DegiStateList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWLoadIntf2DegiStateCtrl",
        sizeof(beNDMWLoadIntf2DegiStateCtrl),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadIntf2DegiStateCtrl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_statDataList" };
    static igMetaField **enumStorage[] = { &k_statDataList };
    static int offsets[] = { 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_FindFieldByName(metaObject, "_name");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igStringMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault("DEGISTATECTRL");
        metaField->_externalEnumStorage = (int)&k_name;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beNDMWLoadIntf2DegiStateList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

