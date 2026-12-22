namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlInfoRideOn4::_Meta;
igMetaField *beModelCtrlInfoRideOn4::k_modelRamNo;
igMetaField *beModelCtrlInfoRideOn4::k_oldPlayerPos;
igMetaField *beModelCtrlInfoRideOn4::k_vector;
igMetaField *beModelCtrlInfoRideOn4::k_scalar;
igMetaField *beModelCtrlInfoRideOn4::k_limitter;
igMetaField *beModelCtrlInfoRideOn4::k_isFirst;

beModelCtrlInfoRideOn4 *beModelCtrlInfoRideOn4::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beModelCtrlInfoRideOn4 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beModelCtrlInfoRideOn4::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlInfoRideOn4::retrieveVTablePointer()
{
    beModelCtrlInfoRideOn4 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beModelCtrlInfoRideOn4::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beModelCtrlInfoRideOn4::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beModelCtrlInfoRideOn::arkRegisterInternal,
        Gap::Bec::beModelCtrlInfoRideOn::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beModelCtrlInfoRideOn4",
        sizeof(beModelCtrlInfoRideOn4),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

namespace Gap {
namespace Bec {

void beModelCtrlInfoRideOn4::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_oldPlayerPos", "_vector", "_scalar", "_limitter", "_isFirst" };
    static igMetaField **enumStorage[] = { &k_oldPlayerPos, &k_vector, &k_scalar, &k_limitter, &k_isFirst };
    static int offsets[] = { 84, 96, 108, 112, 116 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 5);
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_FindFieldByName(metaObject, "_modelRamNo");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igIntMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault(104);
        metaField->_externalEnumStorage = (int)&k_modelRamNo;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

