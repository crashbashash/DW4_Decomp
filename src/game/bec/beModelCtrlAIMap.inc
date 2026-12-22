namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlAIMap::_Meta;
igMetaField *beModelCtrlAIMap::k_x1Square;
igMetaField *beModelCtrlAIMap::k_x2Square;
igMetaField *beModelCtrlAIMap::k_x3Square;
igMetaField *beModelCtrlAIMap::k_rotLimiter;
igMetaField *beModelCtrlAIMap::k_zoneA;
igMetaField *beModelCtrlAIMap::k_zoneB;
igMetaField *beModelCtrlAIMap::k_zoneC;
igMetaField *beModelCtrlAIMap::k_zoneD;
igMetaField *beModelCtrlAIMap::k_targetType;
igMetaField *beModelCtrlAIMap::k_targetMode;

igMetaObject *beModelCtrlAIMap::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlAIMap::retrieveVTablePointer()
{
    beModelCtrlAIMap temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beModelCtrlAIMap::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beModelCtrlAIMap::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beModelCtrlAIDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beModelCtrlAIMap",
        sizeof(beModelCtrlAIMap),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beModelCtrlAIMap::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_x1Square", "_x2Square", "_x3Square", "_rotLimiter", "_zoneA", "_zoneB", "_zoneC", "_zoneD", "_targetType", "_targetMode" };
    static igMetaField **enumStorage[] = { &k_x1Square, &k_x2Square, &k_x3Square, &k_rotLimiter, &k_zoneA, &k_zoneB, &k_zoneC, &k_zoneD, &k_targetType, &k_targetMode };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 10);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Bec::beModelCtrlAIDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Bec::beModelCtrlAIDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Bec::beModelCtrlAIDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Bec::beModelCtrlAIDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

