namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlInfoDataAIH::_Meta;
igMetaField *beModelCtrlInfoDataAIH::k_name;
igMetaField *beModelCtrlInfoDataAIH::k_isXHoming;
igMetaField *beModelCtrlInfoDataAIH::k_isYHoming;
igMetaField *beModelCtrlInfoDataAIH::k_firstFrame;
igMetaField *beModelCtrlInfoDataAIH::k_secondFrame;
igMetaField *beModelCtrlInfoDataAIH::k_areaSquare;
igMetaField *beModelCtrlInfoDataAIH::k_limitRotX;
igMetaField *beModelCtrlInfoDataAIH::k_limitRotY;
igMetaField *beModelCtrlInfoDataAIH::k_limitCount;

igMetaObject *beModelCtrlInfoDataAIH::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlInfoDataAIH::retrieveVTablePointer()
{
    beModelCtrlInfoDataAIH temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beModelCtrlInfoDataAIH::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beModelCtrlInfoDataAIH::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beModelCtrlInfoDataAIH",
        sizeof(beModelCtrlInfoDataAIH),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlInfoDataAIH::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isXHoming", "_isYHoming", "_firstFrame", "_secondFrame", "_areaSquare", "_limitRotX", "_limitRotY", "_limitCount" };
    static igMetaField **enumStorage[] = { &k_isXHoming, &k_isYHoming, &k_firstFrame, &k_secondFrame, &k_areaSquare, &k_limitRotX, &k_limitRotY, &k_limitCount };
    static int offsets[] = { 16, 17, 20, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 8);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_FindFieldByName(metaObject, "_name");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igStringMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault("AIH");
        metaField->_externalEnumStorage = (int)&k_name;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

