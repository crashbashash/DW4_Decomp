namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlNode2::_Meta;
igMetaField *beModelCtrlNode2::k_time;
igMetaField *beModelCtrlNode2::k_timeScale;
igMetaField *beModelCtrlNode2::k_timeBias;
igMetaField *beModelCtrlNode2::k_overrideAttrList;

beModelCtrlNode2 *beModelCtrlNode2::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beModelCtrlNode2 *)_Meta->createInstance(pool);
}

igMetaObject *beModelCtrlNode2::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beModelCtrlNode2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlNode2::retrieveVTablePointer()
{
    beModelCtrlNode2 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlNode2::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlNode2::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttrList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igTransform::arkRegisterInternal,
        igTransform::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlNode2",
        sizeof(beModelCtrlNode2),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        regFunctions
    );
}

void beModelCtrlNode2::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_time", "_timeScale", "_timeBias", "_overrideAttrList" };
    static igMetaField **enumStorage[] = { &k_time, &k_timeScale, &k_timeBias, &k_overrideAttrList };
    static int offsets[] = { 112, 120, 128, 136 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(1.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void beModelCtrlNode2::arkRegisterUser()
{
    userRegister();
}
}
}

