namespace Gap {
namespace Bec {

igMetaObject *beMatCtrlSearch::_Meta;
igMetaField *beMatCtrlSearch::k_minX;
igMetaField *beMatCtrlSearch::k_maxX;
igMetaField *beMatCtrlSearch::k_matNO;
igMetaField *beMatCtrlSearch::k_parent;
igMetaField *beMatCtrlSearch::k_memberList;

igMetaObject *beMatCtrlSearch::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beMatCtrlSearch::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMatCtrlSearch::retrieveVTablePointer()
{
    beMatCtrlSearch temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMatCtrlSearch::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMatCtrlSearch::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMatCtrlSearchList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beMatCtrlSearch",
        sizeof(beMatCtrlSearch),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMatCtrlSearch::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_minX", "_maxX", "_matNO", "_parent", "_memberList" };
    static igMetaField **enumStorage[] = { &k_minX, &k_maxX, &k_matNO, &k_parent, &k_memberList };
    static int offsets[] = { 8, 12, 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = getClassTypeLazy();
        metaField->_refCounted = 0;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = beMatCtrlSearchList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

