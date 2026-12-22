namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlInfoRideOn2::_Meta;
igMetaField *beModelCtrlInfoRideOn2::k_modelRamNo;
igMetaField *beModelCtrlInfoRideOn2::k_vector;

beModelCtrlInfoRideOn2 *beModelCtrlInfoRideOn2::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beModelCtrlInfoRideOn2 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beModelCtrlInfoRideOn2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlInfoRideOn2::retrieveVTablePointer()
{
    beModelCtrlInfoRideOn2 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beModelCtrlInfoRideOn2::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beModelCtrlInfoRideOn2::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beModelCtrlInfoRideOn::arkRegisterInternal,
        Gap::Bec::beModelCtrlInfoRideOn::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beModelCtrlInfoRideOn2",
        sizeof(beModelCtrlInfoRideOn2),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlInfoRideOn2::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_vector" };
    static igMetaField **enumStorage[] = { &k_vector };
    static int offsets[] = { 84 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_FindFieldByName(metaObject, "_modelRamNo");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igIntMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault(102);
        metaField->_externalEnumStorage = (int)&k_modelRamNo;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

