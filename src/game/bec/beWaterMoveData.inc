namespace Gap {
namespace Bec {

igMetaObject *beWaterMoveData::_Meta;
igMetaField *beWaterMoveData::k_time;
igMetaField *beWaterMoveData::k_power;
igMetaField *beWaterMoveData::k_posList;

igMetaObject *beWaterMoveData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beWaterMoveData::retrieveVTablePointer()
{
    beWaterMoveData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beWaterMoveData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beWaterMoveData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVec3fList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beWaterMoveData",
        sizeof(beWaterMoveData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beWaterMoveData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_time", "_power", "_posList" };
    static igMetaField **enumStorage[] = { &k_time, &k_power, &k_posList };
    static int offsets[] = { 8, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igVec3fList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

