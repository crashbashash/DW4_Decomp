namespace Gap {
namespace Attrs {

igMetaObject *igAttrPool::_Meta;
igMetaField *igAttrPool::k_metaList;
igMetaField *igAttrPool::k_nonSharableMetaList;
igMetaField *igAttrPool::k_attributeList;

igAttrPool *igAttrPool::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igAttrPool *)_Meta->createInstance(pool);
}

igMetaObject *igAttrPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAttrPool::retrieveVTablePointer()
{
    igAttrPool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Attrs {

void igAttrPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAttrPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaObjectList::arkRegister, igAttrListList::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igAttrPool",
        sizeof(igAttrPool),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        igAttrPool::arkRegisterUser,
        regFunctions
    );
}

void igAttrPool::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_metaList", "_nonSharableMetaList", "_attributeList" };
    static igMetaField **enumStorage[] = { &k_metaList, &k_nonSharableMetaList, &k_attributeList };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igMetaObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igMetaObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igAttrListList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    igMetaObject::registerClassDestructor(_classDestructor);
}

void igAttrPool::arkRegisterUser()
{
    userRegister();
}

void igAttrPool::_classDestructor()
{
    userUnregister();
}
}
}
