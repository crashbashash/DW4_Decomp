namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlInfoHitBody::_Meta;
igMetaField *beModelCtrlInfoHitBody::k_isFirst;
igMetaField *beModelCtrlInfoHitBody::k_calcTime;
igMetaField *beModelCtrlInfoHitBody::k_count;
igMetaField *beModelCtrlInfoHitBody::k_orgAABoxList;
igMetaField *beModelCtrlInfoHitBody::k_AABoxMinList;
igMetaField *beModelCtrlInfoHitBody::k_AABoxMaxList;
igMetaField *beModelCtrlInfoHitBody::k_AABoxList;

beModelCtrlInfoHitBody *beModelCtrlInfoHitBody::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beModelCtrlInfoHitBody *)_Meta->createInstance(pool);
}

igMetaObject *beModelCtrlInfoHitBody::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beModelCtrlInfoHitBody::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlInfoHitBody::retrieveVTablePointer()
{
    beModelCtrlInfoHitBody temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlInfoHitBody::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlInfoHitBody::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAABoxList::arkRegister, igVec3fList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlInfoHitBody",
        sizeof(beModelCtrlInfoHitBody),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beModelCtrlInfoHitBody::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_isFirst", "_calcTime", "_count", "_orgAABoxList", "_AABoxMinList", "_AABoxMaxList", "_AABoxList" };
    static igMetaField **enumStorage[] = { &k_isFirst, &k_calcTime, &k_count, &k_orgAABoxList, &k_AABoxMinList, &k_AABoxMaxList, &k_AABoxList };
    static int offsets[] = { 8, 16, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igAABoxList::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igVec3fList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igVec3fList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igAABoxList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

