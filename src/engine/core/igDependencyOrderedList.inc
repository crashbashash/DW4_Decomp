namespace Gap {
namespace Core {

igMetaObject *igDependencyOrderedList::_Meta;
igMetaField *igDependencyOrderedList::k_objectList;
igMetaField *igDependencyOrderedList::k_dependencies;
igMetaField *igDependencyOrderedList::k_order;
igMetaField *igDependencyOrderedList::k_checkPoints;
igMetaField *igDependencyOrderedList::k_hasCircularDependencies;

igMetaObject *igDependencyOrderedList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDependencyOrderedList::retrieveVTablePointer()
{
    igDependencyOrderedList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDependencyOrderedList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDependencyOrderedList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igObjectList::arkRegister, igDependencyList::arkRegister, igPointerList::arkRegister, igStringRefList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igDependencyOrderedList",
        sizeof(igDependencyOrderedList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igDependencyOrderedList::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_objectList", "_dependencies", "_order", "_checkPoints", "_hasCircularDependencies" };
    static igMetaField **enumStorage[] = { &k_objectList, &k_dependencies, &k_order, &k_checkPoints, &k_hasCircularDependencies };
    static int offsets[] = { 8, 12, 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igDependencyList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igPointerList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igStringRefList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

