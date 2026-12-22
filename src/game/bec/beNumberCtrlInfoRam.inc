namespace Gap {
namespace Bec {

igMetaObject *beNumberCtrlInfoRam::_Meta;
igMetaField *beNumberCtrlInfoRam::k_geometry;
igMetaField *beNumberCtrlInfoRam::k_offsetNext;
igMetaField *beNumberCtrlInfoRam::k_maxValue;
igMetaField *beNumberCtrlInfoRam::k_mode;
igMetaField *beNumberCtrlInfoRam::k_numList;
igMetaField *beNumberCtrlInfoRam::k_work;

igMetaObject *beNumberCtrlInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNumberCtrlInfoRam::retrieveVTablePointer()
{
    beNumberCtrlInfoRam temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beNumberCtrlInfoRam::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNumberCtrlInfoRam::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Sg::igGeometry::arkRegister, Gap::Bec::beNumVerDataList::arkRegister, Gap::Bec::beNumberCtrlInfoWork::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoRam::arkRegisterInternal,
        Gap::Bec::beBaseInfoRam::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNumberCtrlInfoRam",
        sizeof(beNumberCtrlInfoRam),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNumberCtrlInfoRam::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_geometry", "_offsetNext", "_maxValue", "_mode", "_numList", "_work" };
    static igMetaField **enumStorage[] = { &k_geometry, &k_offsetNext, &k_maxValue, &k_mode, &k_numList, &k_work };
    static int offsets[] = { 44, 48, 52, 56, 60, 64 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Sg::igGeometry::getClassTypeLazy();
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(0.09375f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Bec::beNumVerDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Bec::beNumberCtrlInfoWork::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

