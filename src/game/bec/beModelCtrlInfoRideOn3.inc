namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlInfoRideOn3::_Meta;
igMetaField *beModelCtrlInfoRideOn3::k_modelRamNo;
igMetaField *beModelCtrlInfoRideOn3::k_worldPosition;
igMetaField *beModelCtrlInfoRideOn3::k_minSpeed;
igMetaField *beModelCtrlInfoRideOn3::k_maxSpeed;
igMetaField *beModelCtrlInfoRideOn3::k_minKyori;
igMetaField *beModelCtrlInfoRideOn3::k_maxKyori;

beModelCtrlInfoRideOn3 *beModelCtrlInfoRideOn3::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beModelCtrlInfoRideOn3 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beModelCtrlInfoRideOn3::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlInfoRideOn3::retrieveVTablePointer()
{
    beModelCtrlInfoRideOn3 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beModelCtrlInfoRideOn3::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beModelCtrlInfoRideOn3::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beModelCtrlInfoRideOn::arkRegisterInternal,
        Gap::Bec::beModelCtrlInfoRideOn::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beModelCtrlInfoRideOn3",
        sizeof(beModelCtrlInfoRideOn3),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlInfoRideOn3::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_worldPosition", "_minSpeed", "_maxSpeed", "_minKyori", "_maxKyori" };
    static igMetaField **enumStorage[] = { &k_worldPosition, &k_minSpeed, &k_maxSpeed, &k_minKyori, &k_maxKyori };
    static int offsets[] = { 84, 96, 100, 104, 108 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 5);
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_FindFieldByName(metaObject, "_modelRamNo");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igIntMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault(103);
        metaField->_externalEnumStorage = (int)&k_modelRamNo;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

