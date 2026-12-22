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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNumberCtrlInfoRam::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNumberCtrlInfoRam::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGeometry::arkRegister, beNumVerDataList::arkRegister, beNumberCtrlInfoWork::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoRam::arkRegisterInternal,
        beBaseInfoRam::getClassMeta,
        getClassMetaSafe,
        "beNumberCtrlInfoRam",
        sizeof(beNumberCtrlInfoRam),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNumberCtrlInfoRam::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_geometry", "_offsetNext", "_maxValue", "_mode", "_numList", "_work" };
    static igMetaField **enumStorage[] = { &k_geometry, &k_offsetNext, &k_maxValue, &k_mode, &k_numList, &k_work };
    static int offsets[] = { 44, 48, 52, 56, 60, 64 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igGeometry::getClassTypeLazy();
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(0.09375f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = beNumVerDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = beNumberCtrlInfoWork::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

